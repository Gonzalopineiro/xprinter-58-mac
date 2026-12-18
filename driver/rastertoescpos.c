// CUPS filter: 1-bit CUPS raster (from macOS cgpdftoraster) -> ESC/POS "GS v 0" bitmaps,
// for 58 mm thermal receipt printers (Xprinter XP-58IIH and clones, 384 dots wide).
// Args (CUPS): job user title copies options [file]
#include <cups/raster.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BYTES 48   // 384 dots = 48 mm at 203 dpi
#define BAND 128       // rows per GS v 0 command; small enough for cheap printers' buffers

static int blank(const unsigned char *p, int n) {
    for (int i = 0; i < n; i++) if (p[i]) return 0;
    return 1;
}

int main(int argc, char *argv[]) {
    // Open the file by path only when CUPS gives one: the CUPS sandbox blocks /dev/stdin.
    int fd = 0;
    if (argc > 6 && (fd = open(argv[6], O_RDONLY)) < 0) { perror("ERROR: open"); return 1; }
    cups_raster_t *r = cupsRasterOpen(fd, CUPS_RASTER_READ);
    cups_page_header2_t h;
    int pages = 0;

    fwrite("\x1b@", 1, 2, stdout);                       // ESC @: reset
    while (cupsRasterReadHeader2(r, &h)) {
        if (h.cupsBitsPerPixel != 1) {
            fprintf(stderr, "ERROR: need 1-bit raster, got %u bits\n", h.cupsBitsPerPixel);
            return 1;
        }
        int w = (h.cupsWidth + 7) / 8;
        if (w > MAX_BYTES) w = MAX_BYTES;                // never send more than the head width
        unsigned char *page = calloc(h.cupsHeight, w);
        unsigned char *line = malloc(h.cupsBytesPerLine);
        int last = -1;                                   // last row with ink
        for (unsigned y = 0; y < h.cupsHeight; y++) {
            cupsRasterReadPixels(r, line, h.cupsBytesPerLine);
            memcpy(page + (size_t)y * w, line, w);
            if (!blank(line, w)) last = y;
        }
        // Trim the blank tail so a receipt only uses the paper it needs.
        for (int y = 0; y <= last; y += BAND) {
            int rows = (last + 1 - y < BAND) ? last + 1 - y : BAND;
            unsigned char hdr[8] = {0x1d, 'v', '0', 0, w & 0xff, w >> 8, rows & 0xff, rows >> 8};
            fwrite(hdr, 1, 8, stdout);
            fwrite(page + (size_t)y * w, 1, (size_t)rows * w, stdout);
        }
        fwrite("\x1b" "d\x04", 1, 3, stdout);            // ESC d 4: feed 4 lines to clear the tear bar
        free(page);
        free(line);
        pages++;
    }
    cupsRasterClose(r);
    fflush(stdout);
    return pages ? 0 : 1;
}

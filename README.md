# Xprinter XP-58 thermal printer on macOS

Driver to print receipts on an **Xprinter XP-58IIH** (58 mm thermal printer) from a modern Mac, from any app. It should also work with other 58 mm ESC/POS printers (POS-58 and similar clones).

[Español más abajo](#español)

## Install

1. Install Apple's Command Line Tools if you don't have them: `xcode-select --install`
2. Plug the printer in by USB and turn it on.
3. Run:

```bash
git clone https://github.com/Gonzalopineiro/xprinter-58-mac.git
cd xprinter-58-mac
sh install.sh
```

The printer shows up as **Xprinter XP-58** in every app's print dialog. No driver from Xprinter is needed.

If the installer doesn't find your printer (clones use different USB names), list your devices with `lpinfo -v` and pass the `usb://...` address: `sh install.sh 'usb://...'`

To remove it: `sh uninstall.sh`

## Good to know

- **Paper sizes:** 58 mm roll, up to 100, 200 or 297 mm long. The driver cuts off the blank space at the end, so a short receipt only uses the paper it needs. "Up to 297 mm" works for almost everything.
- **Print width is 48 mm** (384 dots at 203 dpi). macOS scales each page to that width, so an A4 PDF comes out tiny. For receipts, make the document that narrow to begin with.
- **Black and white only.** Grays are turned into dots.
- **From the Terminal:** `echo 'Hola' | lp -d Xprinter_XP58`
- Tested with an XP-58IIH on macOS 26 with Apple Silicon. If you try another model or an Intel Mac, please open an issue saying how it went.

## How it works

These printers speak ESC/POS, the standard language of receipt printers, so no firmware or vendor driver is needed. macOS draws each page with its built-in rasterizer, and one small C program ([`driver/rastertoescpos.c`](driver/rastertoescpos.c)) sends it to the printer as ESC/POS bitmaps (`GS v 0`), in bands of 128 rows.

```
any app → macOS rasterizer → rastertoescpos → USB
```

## License

MIT. See [LICENSE](LICENSE). Not affiliated with Xprinter.

---

## Español

Driver para imprimir tickets con una **Xprinter XP-58IIH** (impresora térmica de 58 mm) desde una Mac actual y desde cualquier app. También debería andar con otras impresoras ESC/POS de 58 mm (POS-58 y clones parecidos).

### Instalación

1. Instalá las herramientas de línea de comandos de Apple si no las tenés: `xcode-select --install`
2. Conectá la impresora por USB y prendela.
3. Corré:

```bash
git clone https://github.com/Gonzalopineiro/xprinter-58-mac.git
cd xprinter-58-mac
sh install.sh
```

La impresora aparece como **Xprinter XP-58** en el menú de impresión de cualquier app. No hace falta ningún driver de Xprinter.

Si el instalador no encuentra tu impresora (los clones usan nombres USB distintos), listá tus dispositivos con `lpinfo -v` y pasale la dirección `usb://...`: `sh install.sh 'usb://...'`

Para desinstalarlo: `sh uninstall.sh`

### Para tener en cuenta

- **Tamaños de papel:** rollo de 58 mm, de hasta 100, 200 o 297 mm de largo. El driver recorta el espacio en blanco del final, así que un ticket corto usa solo el papel que necesita. "Hasta 297 mm" sirve para casi todo.
- **El ancho de impresión es 48 mm** (384 puntos a 203 dpi). macOS achica cada página a ese ancho, así que un PDF en A4 sale con letra muy chica. Para tickets, armá el documento ya en ese ancho.
- **Solo blanco y negro.** Los grises se imprimen como puntitos.
- **Desde la Terminal:** `echo 'Hola' | lp -d Xprinter_XP58`
- Probado con una XP-58IIH en macOS 26 con Apple Silicon. Si lo probás con otro modelo o con una Mac Intel, abrí un issue contando cómo te fue.

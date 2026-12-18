#!/bin/sh
# Install a driver for 58 mm ESC/POS thermal printers (Xprinter XP-58IIH and clones) on macOS.
set -e
cd "$(dirname "$0")"
D=/Library/Printers/XP58
QUEUE=Xprinter_XP58
die() { printf '\nERROR: %s\n' "$1" >&2; exit 1; }

xcode-select -p >/dev/null 2>&1 || die "Missing Command Line Tools. Run: xcode-select --install  (then run this again)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
cc -O2 -w -o "$T/rastertoescpos" driver/rastertoescpos.c -lcups

# Clones report different USB names ("USB Printer Port", "XP-58", "POS58"...): pass the URI to pick one.
URI="$1"
[ -n "$URI" ] || URI=$(lpinfo -v 2>/dev/null | awk '/^direct usb:\/\// && /USB%20Printer%20Port|XP-?58|POS-?58|Xprinter/ {print $2; exit}')
[ -n "$URI" ] || die "Printer not found on USB. Plug it in, turn it on, or pass its URI (see: lpinfo -v)."
echo "Printer: $URI"

sudo mkdir -p $D
sudo install -m 755 "$T/rastertoescpos" $D/
sudo install -m 644 driver/XP58.ppd $D/
sudo chown -R root:wheel $D
sudo lpadmin -x $QUEUE 2>/dev/null || true
sudo lpadmin -p $QUEUE -E -v "$URI" -P $D/XP58.ppd -D "Xprinter XP-58" -o PageSize=Receipt297
echo "Done. Test: echo 'Hola' | lp -d $QUEUE"

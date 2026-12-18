#!/bin/sh
sudo lpadmin -x Xprinter_XP58 2>/dev/null
sudo rm -rf /Library/Printers/XP58
echo "Removed."

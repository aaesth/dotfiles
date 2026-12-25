#!/bin/sh
# widgets: audio visualizer (cava) + themed lock screen (i3lock-color)
# Run with: sudo sh ~/.local/src/rice/install-widgets.sh
set -e
xbps-install -Sy cava i3lock-color
echo
echo "==> done."

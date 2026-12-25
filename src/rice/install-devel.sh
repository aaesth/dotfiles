#!/bin/sh
# headers dwm needs to build (were removed, probably by an orphan cleanup); mark manual so that can't happen again
set -e
xbps-install -Sy libXft-devel freetype-devel fontconfig-devel
xbps-pkgdb -m manual libXft-devel freetype-devel fontconfig-devel libX11-devel libXinerama-devel libXrender-devel
echo "==> done."

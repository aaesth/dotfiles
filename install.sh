#!/bin/sh
# Installs these dotfiles into $HOME. Anything it would replace is moved to ~/.dotfiles-backup-<date>/ first.
# Packages first (Void): sudo sh src/rice/install-root.sh && sudo sh src/rice/install-devel.sh && sudo sh src/rice/install-widgets.sh
set -e
cd "$(dirname "$0")"
bak="$HOME/.dotfiles-backup-$(date +%Y%m%d-%H%M%S)"

put() {  # put <src> <path relative to $HOME>
    dst="$HOME/$2"
    if [ -e "$dst" ] || [ -L "$dst" ]; then
        mkdir -p "$bak/$(dirname "$2")"; mv "$dst" "$bak/$2"
    fi
    mkdir -p "$(dirname "$dst")"; cp -a "$1" "$dst"
}

for d in config/*; do put "$d" ".config/${d##*/}"; done
for f in bin/*;    do put "$f" ".local/bin/${f##*/}"; done
for d in src/*;    do put "$d" ".local/src/${d##*/}"; done
put share/rice .local/share/rice
put home/xinitrc .xinitrc
put home/Xresources .Xresources
mkdir -p "$HOME/Pictures/walls"
for f in walls/*; do [ -e "$HOME/Pictures/$f" ] || cp "$f" "$HOME/Pictures/walls/"; done
sed -i "s|@HOME@|$HOME|" "$HOME/.config/qt5ct/qt5ct.conf" "$HOME/.config/qt6ct/qt6ct.conf"

(cd "$HOME/.local/src/dwm" && make && make install)
cc -O2 -Wall -o "$HOME/.local/bin/freeze" "$HOME/.local/src/freeze/freeze.c" -lX11

[ -d "$bak" ] && echo "old files are in $bak"
echo "done. Add home/bashrc-startx to ~/.bashrc, then pick a wallpaper: theme ~/Pictures/walls/dark-03-lywv8p.jpg"

#!/bin/sh
# Void Linux packages for this setup. Run with: sudo sh src/rice/install-root.sh
set -e

xbps-install -Sy \
  xorg-minimal xinit xsetroot xprop xorg-server-xephyr \
  dmenu alacritty picom dunst maim slop xclip xwallpaper \
  eww pywal redshift \
  font-iosevka font-inter nerd-fonts-symbols-ttf \
  Thunar thunar-archive-plugin thunar-volman tumbler ffmpegthumbnailer xarchiver \
  polkit-gnome gnome-keyring xdg-desktop-portal-gtk \
  qt6ct qt5ct papirus-icon-theme \
  playerctl pamixer \
  nsxiv zathura zathura-pdf-mupdf mpv

# gvfs (trash/mounts in Thunar) needs a newer libnfs -> only works after a full `xbps-install -Su`.
xbps-install -y gvfs || echo "!! gvfs skipped (run 'sudo xbps-install -Su' later, then 'sudo xbps-install gvfs')"

# Flat mouse accel
mkdir -p /etc/X11/xorg.conf.d
cat > /etc/X11/xorg.conf.d/40-mouse-flat.conf <<'EOF'
Section "InputClass"
    Identifier "flat pointer accel"
    MatchIsPointer "yes"
    Driver "libinput"
    Option "AccelProfile" "flat"
    Option "AccelSpeed" "0"
EndSection
EOF

fc-cache -f >/dev/null
echo
echo "==> done."

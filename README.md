# dotfiles 2~~6~~ 27 (dwm)
NONE of this is written by me, this was all made by claude opus 5.5
i was planning on seeing if claude can make a window manager but i couldnt be bothered to do that so i made it rice dwm
and now im daily driving this, i love being fed ai slop

also the rest of this readme is also made by claude

void linux<br>
older dotfiles are in the legacy branches (hyprland is in legacy-3)

wm: dwm (patched)<br>
bar: dwm bar + eww widgets<br>
term: alacritty<br>
browser: librewolf<br>
launcher: dmenu<br>
notifications: dunst<br>
compositor: picom<br>

square corners, no blur, and every color comes from the wallpaper.

<img src="screenshots/aether.png">

<img src="screenshots/librewolf.png">

<img src="screenshots/terminals.png">

## install
back up first, it's made for my machine

```sh
git clone https://github.com/aaesth/dotfiles
cd dotfiles
sudo sh src/rice/install-root.sh     # void packages
sudo sh src/rice/install-devel.sh    # headers for building dwm
sudo sh src/rice/install-widgets.sh  # cava + i3lock-color
./install.sh                         # moves replaced files to ~/.dotfiles-backup-*
```

add `home/bashrc-startx` to `~/.bashrc`, log in on tty1 and run `theme <wallpaper>`.
things you'll want to change: `bin/monitors` (my resolutions), `bin/autostart`.

## what's where
| path | what |
|---|---|
| `src/dwm` | dwm with dwindle tiling, gaps, scratchpads, clickable bar, live color reload |
| `bin/theme`, `bin/rice-gen` | wallpaper -> colors for dwm, alacritty, dunst, eww, gtk, qt, zathura, librewolf, discord, spotify |
| `config/eww` | quick settings, media, system monitor, calendar, power menu, aether sidebar |
| `bin/aether` | sidebar backend: file drop, pins, server info, pterodactyl console |
| `share/rice/ricefox` | librewolf extension that recolors the browser live |
| `walls` | wallpapers, copied to `~/Pictures/walls` |
| `src/freeze` | freezes the screen for region screenshots |

## keys
| key | action |
|---|---|
| super+t / a / e / c | terminal / launcher / thunar / close |
| super+s / d | spotify / discord overlay |
| super+w / n / p / i | aether / quick settings / media / system monitor |
| super+escape | power menu |
| super+shift+w | wallpaper picker |
| super+left drag / right drag | move / resize, stays tiled |
| print / ctrl+print / alt+print | full / region / window screenshot |
| super+shift+q | quit |

## aether
the sidebar expects ssh aliases `pve`, `web` and `ptero` in `~/.ssh/config`. the ips in `bin/aether`,
`config/eww/aether.yuck` and `src/rice/aether-setup.sh` are placeholders, change them to yours.

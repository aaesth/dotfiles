#!/bin/sh
# lets spicetify (as your user) patch the system Flatpak Spotify. Run: sudo sh ~/.local/src/rice/spicetify-perms.sh
SP=/var/lib/flatpak/app/com.spotify.Client/x86_64/stable/active/files/extra/share/spotify
chmod a+wr "$SP" && chmod a+wr -R "$SP/Apps" && echo "ok: spicetify can now patch Spotify"

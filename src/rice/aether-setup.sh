#!/bin/sh
# One-time Aether setup — run as yourself (NOT with sudo):  sh ~/.local/src/rice/aether-setup.sh
# Asks for the sudo password on each server once.
set -e
if [ -s ~/.config/aether/wings.token ]; then
    echo "==> wings token already set up"
else
echo "==> pterodactyl: reading the Wings API token so the sidebar can list/start/stop game servers"
ssh -t ptero 'sudo sh -c "grep -E \"^token(_id)?:\" /etc/pterodactyl/config.yml" > ~/.aether-wings && chmod 600 ~/.aether-wings'
mkdir -p ~/.config/aether
ssh ptero 'cat ~/.aether-wings; rm -f ~/.aether-wings' | awk '
    /^token_id:/ { gsub(/["\047]/,"",$2); id=$2 }
    /^token:/    { gsub(/["\047]/,"",$2); tok=$2 }
    END { if (tok) print tok; else exit 1 }' > ~/.config/aether/wings.token
chmod 600 ~/.config/aether/wings.token
code=$(curl -s -o /dev/null -w '%{http_code}' -H "Authorization: Bearer $(cat ~/.config/aether/wings.token)" http://192.168.1.30:8080/api/servers)
echo "wings API answered HTTP $code (200 = good)"
fi
# lets the sidebar restart these services (and nothing else) without a password
sudoers() {  # host user services...
    host=$1; user=$2; shift 2
    cmds=""
    for s in "$@"; do cmds="${cmds:+$cmds, }/usr/bin/systemctl restart $s"; done
    echo
    echo "==> $host: allowing '$user' to restart: $* (asks for the sudo password)"
    ssh -t "$host" "printf '%s ALL=(root) NOPASSWD: %s\n' '$user' '$cmds' > /tmp/aether.sudoers &&
        sudo visudo -cf /tmp/aether.sudoers &&
        sudo install -m 440 -o root -g root /tmp/aether.sudoers /etc/sudoers.d/aether && rm -f /tmp/aether.sudoers &&
        echo installed"
}
sudoers web aesth caddy
sudoers ptero aesth wings nginx mariadb

echo
echo "==> done. Open the sidebar with Super+W."

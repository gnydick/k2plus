#!/bin/sh
# k2plus-filament-sync -- on-printer installer/updater/uninstaller.
# Runs ON the Creality K2 Plus (BusyBox ash). The payload files must sit beside
# this script (they do inside the release tarball).
#
#   sh install.sh            install or UPDATE (re-run any time to update)
#   sh install.sh uninstall  remove the mod
#
# Idempotent. Mutates the printer (overlay + Klipper config). A ONE-TIME Klipper
# restart from the PRINTER SCREEN is needed after install to load the macro.
set -e

HERE="$(cd "$(dirname "$0")" 2>/dev/null && pwd)"
VERSION="$(cat "$HERE/VERSION" 2>/dev/null || echo dev)"
EXTRAS_DIR=/usr/share/klipper/klippy/extras
DATA_DIR=/mnt/UDISK/printer_data
HELPER_DST="$DATA_DIR/register_material.py"
CFG_DIR="$DATA_DIR/config"
PRINTER_CFG="$CFG_DIR/printer.cfg"
INCLUDE_LINE='[include register_material.cfg]'
# Moonraker REST component (optional -- installed only if Moonraker is present)
MOON_COMPONENTS=/usr/share/moonraker/components
MOON_CONF=/usr/share/moonraker/moonraker.conf
MOON_SECTION='[material_api]'
CMD="${1:-install}"

say() { echo "[k2-fsync] $*"; }

uninstall() {
    say "uninstalling v$VERSION ..."
    if [ -f "$PRINTER_CFG" ] && grep -qF "$INCLUDE_LINE" "$PRINTER_CFG"; then
        cp "$PRINTER_CFG" "$PRINTER_CFG.bak.fsync-uninstall"
        grep -vF "$INCLUDE_LINE" "$PRINTER_CFG.bak.fsync-uninstall" > "$PRINTER_CFG"
        say "removed include from printer.cfg (backup: $PRINTER_CFG.bak.fsync-uninstall)"
    fi
    rm -f "$HELPER_DST" "$CFG_DIR/register_material.cfg" \
          "$EXTRAS_DIR/gcode_shell_command.py" \
          "$DATA_DIR/rapidoc-min.js"
    say "removed helper, macro cfg, the Klipper extra, and the docs-UI lib."
    # Moonraker REST component
    moon_changed=0
    if [ -f "$MOON_COMPONENTS/material_api.py" ]; then
        rm -f "$MOON_COMPONENTS/material_api.py" "$MOON_COMPONENTS/material_api.pyc"
        moon_changed=1
    fi
    if [ -f "$MOON_CONF" ] && grep -qF "$MOON_SECTION" "$MOON_CONF"; then
        cp "$MOON_CONF" "$MOON_CONF.bak.fsync-uninstall"
        grep -vF "$MOON_SECTION" "$MOON_CONF.bak.fsync-uninstall" > "$MOON_CONF"
        moon_changed=1
    fi
    if [ "$moon_changed" = "1" ]; then
        /etc/init.d/moonraker restart >/dev/null 2>&1 && say "Moonraker restarted (REST endpoint removed)"
    fi
    say "done. Firmware-restart from the PRINTER SCREEN to fully unload."
    exit 0
}

[ "$CMD" = "uninstall" ] && uninstall

# ---- install / update -------------------------------------------------------
[ -d "$CFG_DIR" ] || { say "ERROR: $CFG_DIR not found -- is this a K2 Plus?"; exit 1; }
for f in register_material.py gcode_shell_command.py register_material.cfg; do
    [ -f "$HERE/$f" ] || { say "ERROR: missing payload $HERE/$f"; exit 1; }
done

say "installing v$VERSION ..."
cp "$HERE/register_material.py" "$HELPER_DST"
chmod 0755 "$HELPER_DST"
say "helper -> $HELPER_DST"
cp "$HERE/gcode_shell_command.py" "$EXTRAS_DIR/gcode_shell_command.py"
say "extra  -> $EXTRAS_DIR/gcode_shell_command.py"
cp "$HERE/register_material.cfg" "$CFG_DIR/register_material.cfg"
say "config -> $CFG_DIR/register_material.cfg"

if grep -qF "$INCLUDE_LINE" "$PRINTER_CFG"; then
    say "include already present in printer.cfg"
else
    cp "$PRINTER_CFG" "$PRINTER_CFG.bak.preregister"
    printf '%s\n%s\n' "$INCLUDE_LINE" "$(cat "$PRINTER_CFG")" > "$PRINTER_CFG"
    say "include added to printer.cfg (backup: $PRINTER_CFG.bak.preregister)"
fi

# ---- Moonraker REST component (optional) ------------------------------------
# Adds GET/POST/DELETE /server/material. Only if Moonraker + this payload exist.
# Moonraker is restarted ONLY when the component or its config actually changed,
# so routine updates don't bounce it.
if [ -f "$HERE/material_api.py" ] && [ -d "$MOON_COMPONENTS" ]; then
    moon_changed=0
    new_sum="$(md5sum "$HERE/material_api.py" | awk '{print $1}')"
    old_sum="$(md5sum "$MOON_COMPONENTS/material_api.py" 2>/dev/null | awk '{print $1}')"
    [ "$new_sum" != "$old_sum" ] && moon_changed=1
    cp "$HERE/material_api.py" "$MOON_COMPONENTS/material_api.py"
    say "component -> $MOON_COMPONENTS/material_api.py"
    # vendored RapiDoc -> offline docs UI at /server/material/docs. The component
    # registers its static handler only if the file exists at Moonraker START, so
    # a NEWLY-appearing lib also requires the restart.
    if [ -f "$HERE/rapidoc-min.js" ]; then
        [ -f "$DATA_DIR/rapidoc-min.js" ] || moon_changed=1
        cp "$HERE/rapidoc-min.js" "$DATA_DIR/rapidoc-min.js"
        say "docs UI  -> $DATA_DIR/rapidoc-min.js (offline Swagger at :7125/server/material/docs)"
    fi
    if ! grep -qF "$MOON_SECTION" "$MOON_CONF"; then
        cp "$MOON_CONF" "$MOON_CONF.bak.preregister"
        printf '\n%s\n' "$MOON_SECTION" >> "$MOON_CONF"
        say "enabled $MOON_SECTION in moonraker.conf (backup: $MOON_CONF.bak.preregister)"
        moon_changed=1
    fi
    if [ "$moon_changed" = "1" ]; then
        /etc/init.d/moonraker restart >/dev/null 2>&1 \
            && say "Moonraker restarted -- REST endpoint /server/material is live"
    fi
fi

echo ""
say "v$VERSION installed."
say ">>> ONE-TIME: firmware-restart from the PRINTER SCREEN to load the macro."
say "    Do NOT use Moonraker /printer/restart -- it crashes the Creality UI."
say "    (REGISTER_MATERIAL itself never restarts Klipper -- updates are safe.)"

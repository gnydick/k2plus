#!/bin/sh
# install.sh -- printer-side installer for the cloud-free local filament-sync
# (M1). Idempotent. Runs ON the K2 Plus (busybox ash). Expects the three source
# files staged in $STAGE (default /tmp/local_sync_stage):
#     register_material.py  gcode_shell_command.py  register_material.cfg
#
# APPROVAL-GATED: this MUTATES the printer (overlay + Klipper config + restart).
# Do not run without explicit per-step approval.
set -e

STAGE="${STAGE:-/tmp/local_sync_stage}"
EXTRAS_DIR=/usr/share/klipper/klippy/extras
HELPER_DST=/mnt/UDISK/printer_data/register_material.py
CFG_DIR=/mnt/UDISK/printer_data/config
PRINTER_CFG="$CFG_DIR/printer.cfg"
INCLUDE_LINE='[include register_material.cfg]'

echo "[install] staging from $STAGE"
for f in register_material.py gcode_shell_command.py register_material.cfg; do
    [ -f "$STAGE/$f" ] || { echo "[install] MISSING $STAGE/$f"; exit 1; }
done

# 1) ingest helper
cp "$STAGE/register_material.py" "$HELPER_DST"
chmod 0755 "$HELPER_DST"
echo "[install] helper  -> $HELPER_DST"

# 2) klipper extra (overlay-persistent)
cp "$STAGE/gcode_shell_command.py" "$EXTRAS_DIR/gcode_shell_command.py"
echo "[install] extra   -> $EXTRAS_DIR/gcode_shell_command.py"

# 3) macro/config
cp "$STAGE/register_material.cfg" "$CFG_DIR/register_material.cfg"
echo "[install] config  -> $CFG_DIR/register_material.cfg"

# 4) include in printer.cfg (idempotent; insert at top so it loads early)
if grep -qF "$INCLUDE_LINE" "$PRINTER_CFG"; then
    echo "[install] include already present"
else
    cp "$PRINTER_CFG" "$PRINTER_CFG.bak.preregister"
    printf '%s\n%s\n' "$INCLUDE_LINE" "$(cat "$PRINTER_CFG")" > "$PRINTER_CFG"
    echo "[install] include added (backup: $PRINTER_CFG.bak.preregister)"
fi

echo "[install] done. To load the new extra/macro, do a ONE-TIME Klipper restart"
echo "          from the PRINTER SCREEN (Settings -> firmware restart) at a safe moment."
echo "          Do NOT use Moonraker /printer/restart -- it yanks Klipper out from under"
echo "          the Creality UI and can crash the touchscreen. REGISTER_MATERIAL itself"
echo "          never restarts Klipper, so ongoing syncs are non-disruptive."

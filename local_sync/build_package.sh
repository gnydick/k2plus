#!/bin/sh
# Build the distributable release tarball from the source files in printer/.
# Single source of truth = printer/*. Run from anywhere:  sh build_package.sh
set -e

ROOT="$(cd "$(dirname "$0")" && pwd)"
VER="$(cat "$ROOT/VERSION" 2>/dev/null || echo dev)"
NAME="k2plus-filament-sync-$VER"
OUT="$ROOT/dist"
STAGE="$OUT/$NAME"

rm -rf "$STAGE"
mkdir -p "$STAGE"

# payload the on-printer installer needs, side by side
cp "$ROOT/printer/install.sh" \
   "$ROOT/printer/register_material.py" \
   "$ROOT/printer/gcode_shell_command.py" \
   "$ROOT/printer/register_material.cfg" \
   "$STAGE/"
cp "$ROOT/moonraker/material_api.py" "$STAGE/material_api.py"
# vendored RapiDoc -> fully-offline Swagger docs UI on the printer
cp "$ROOT/moonraker/vendor/rapidoc-min.js" "$STAGE/rapidoc-min.js"
cp "$ROOT/moonraker/vendor/rapidoc-min.js.LICENSE.txt" "$STAGE/rapidoc-min.js.LICENSE.txt"
cp "$ROOT/INSTALL.md" "$STAGE/README.md"
# the push/pull field contract -- reference for slicer-side integrators
cp "$ROOT/../material-sync-field-contract.md" "$STAGE/CONTRACT.md"
cp "$ROOT/printer/deploy.py" "$STAGE/deploy.py"
cp "$ROOT/printer/unregister_material.py" "$STAGE/unregister_material.py"
cp "$ROOT/VERSION" "$STAGE/VERSION"

tar -C "$OUT" -czf "$OUT/$NAME.tar.gz" "$NAME"
rm -rf "$STAGE"

echo "built: $OUT/$NAME.tar.gz"
if command -v sha256sum >/dev/null 2>&1; then
    ( cd "$OUT" && sha256sum "$NAME.tar.gz" )
fi
echo "contents:"
tar -tzf "$OUT/$NAME.tar.gz" | sed 's/^/  /'

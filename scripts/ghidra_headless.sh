#!/usr/bin/env bash
# Headless Ghidra wrapper (bash). Forwards all args to Ghidra's analyzeHeadless
# launcher, which runs fine under git-bash / MSYS2 with a JDK on PATH.
#
# Pass paths as DRIVE + forward slashes (e.g. I:/eclipse-workspace/K2Plus/...):
# the JVM accepts forward slashes on Windows, and MSYS won't mangle a path that
# doesn't start with '/'.
#
# Usage:
#   scripts/ghidra_headless.sh <projectDir> <projectName> \
#       -import <bin> -scriptPath <scriptsDir> -postScript <Script.java> [args...]
#   scripts/ghidra_headless.sh <projectDir> <projectName> \
#       -process -scriptPath <scriptsDir> -postScript <Script.java> [args...]
set -euo pipefail
: "${GHIDRA_INSTALL_DIR:=/c/Users/Gabe E. Nydick/Downloads/ghidra_11.4.2_PUBLIC_20250826/ghidra_11.4.2_PUBLIC}"
exec "$GHIDRA_INSTALL_DIR/support/analyzeHeadless" "$@"

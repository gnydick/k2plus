@echo off
REM Headless Ghidra wrapper. Injects GHIDRA_INSTALL_DIR and forwards all args
REM to analyzeHeadless. Usage:
REM   ghidra_headless.bat <projectDir> <projectName> -import <bin> ^
REM        -scriptPath <scriptsDir> -postScript <Script.java> [args...] -deleteProject
set "GHIDRA_INSTALL_DIR=C:\Users\Gabe E. Nydick\Downloads\ghidra_11.4.2_PUBLIC_20250826\ghidra_11.4.2_PUBLIC"
call "%GHIDRA_INSTALL_DIR%\support\analyzeHeadless.bat" %*

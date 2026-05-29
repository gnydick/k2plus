@echo off
REM One-shot driver for the PrtouchApax._handle_resault / _build_config decompile.
REM Redirect is INTERNAL so no '>' has to survive a cross-shell call.
REM PyMethodDef Ghidra addresses (confirmed from module-init FUN_0001ed38):
REM   1559f4 = PrtouchApax._handle_resault   1559e4 = PrtouchApax._build_config
set "ROOT=I:\eclipse-workspace\K2Plus"
call "%ROOT%\scripts\ghidra_headless.bat" "%ROOT%\ghidra_proj" prtouch_v3_full ^
  -import "%ROOT%\binaries\prtouch_v3_wrapper.cpython-39.so" ^
  -scriptPath "%ROOT%\ghidra_scripts" ^
  -postScript DecompileMethodDefs.java "%ROOT%\evidence\2026-05-28_handle_resault" 1559f4 1559e4 ^
  > "%ROOT%\evidence\2026-05-28_handle_resault.log" 2>&1

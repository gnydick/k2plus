/* FUN_0002c920 @ 0002c920 (depth 1) */

void FUN_0002c920(undefined4 param_1,undefined4 param_2)

{
  undefined4 *puVar1;
  undefined4 local_c;
  
  puVar1 = &DAT_00155010;
  local_c = param_2;
  if (DAT_001558ac != (code *)0x0) {
    if (DAT_001558b4 == (undefined4 *)0x8) {
      (*DAT_001558ac)();
      return;
    }
    if (DAT_001558b4 == (undefined4 *)0x80) {
      (*DAT_001558ac)(param_1,&local_c,1);
      return;
    }
    puVar1 = DAT_001558b4;
    if (DAT_001558b4 == (undefined4 *)0x82) {
      (*DAT_001558ac)(param_1,&local_c,1,0);
      return;
    }
  }
  FUN_0002c810(param_1,param_2,param_1,puVar1,param_1);
  return;
}


/* FUN_0801bdca @ 0801bdca (depth 2) */

void FUN_0801bdca(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_10 = param_3;
  uStack_c = param_4;
  if (param_1 == 0) {
    FUN_08018598();
    uVar3 = 0;
  }
  else {
    if (param_1 == 1) {
      local_10 = FUN_0801840a();
      uVar2 = 0;
      do {
        puVar1 = (undefined1 *)((int)&local_10 + uVar2);
        iVar4 = 3 - uVar2;
        uVar2 = uVar2 + 1;
        *(undefined1 *)((int)&uStack_c + iVar4) = *puVar1;
      } while (uVar2 < 4);
      FUN_0801b8f6(0xe,0,&uStack_c,4);
      return;
    }
    uVar3 = 1;
  }
  FUN_0801b8f6(0xe,uVar3,0);
  return;
}


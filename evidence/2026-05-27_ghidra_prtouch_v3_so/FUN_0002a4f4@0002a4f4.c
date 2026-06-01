/* FUN_0002a4f4 @ 0002a4f4 */

undefined4 FUN_0002a4f4(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar1 = param_2 + -0x15f1cc;
  if (iVar1 != 0) {
    iVar1 = 1;
  }
  if (param_2 == 0) {
    iVar1 = 0;
  }
  if (*(int *)(param_1 + 0x3c) != 0) {
    iVar1 = 0;
  }
  if (iVar1 == 0) {
    if (*(int *)(param_1 + 0x3c) == -1) {
      FUN_0002a4a8(param_2);
      uVar2 = 0;
    }
    else {
      iVar1 = _PyThreadState_UncheckedGet();
      if ((*(int *)(param_1 + 0x10) != 0) && (*(int *)(param_1 + 0x18) != 0)) {
        iVar3 = *(int *)(*(int *)(param_1 + 0x18) + 0xc);
        FUN_00027a9c(*(undefined4 *)(iVar1 + 0xc));
        *(undefined4 *)(iVar3 + 0xc) = *(undefined4 *)(iVar1 + 0xc);
      }
      *(undefined4 *)(param_1 + 0x1c) = *(undefined4 *)(iVar1 + 0x50);
      *(int *)(iVar1 + 0x50) = param_1 + 0x10;
      *(undefined1 *)(param_1 + 0x40) = 1;
      uVar2 = (**(code **)(param_1 + 8))(param_1,iVar1,param_2);
      *(undefined1 *)(param_1 + 0x40) = 0;
      *(undefined4 *)(iVar1 + 0x50) = *(undefined4 *)(param_1 + 0x1c);
      *(undefined4 *)(param_1 + 0x1c) = 0;
      FUN_0002a4d0(*(undefined4 *)(param_1 + 0x18));
    }
  }
  else {
    uVar2 = 0;
    FUN_00029eb8();
  }
  return uVar2;
}


/* FUN_00027dcc @ 00027dcc */

undefined4 FUN_00027dcc(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar2 = DAT_0015da88;
  iVar1 = DAT_0015da80;
  if (param_1 != 0) {
    if (DAT_0015da88 == 0) {
      return 0;
    }
    iVar3 = FUN_00026344(DAT_0015da88,DAT_0015da80,param_1);
    if ((iVar3 < iVar1) && (*(int *)(iVar2 + iVar3 * 8 + 4) == param_1)) {
      uVar4 = *(undefined4 *)(iVar2 + iVar3 * 8);
      FUN_00027a8c/*=Py_INCREF*/(uVar4);
      return uVar4;
    }
  }
  return 0;
}


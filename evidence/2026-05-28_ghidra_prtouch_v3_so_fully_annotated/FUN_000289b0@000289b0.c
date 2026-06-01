/* FUN_000289b0 @ 000289b0 */

void FUN_000289b0(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  
  puVar4 = DAT_0015da88;
  iVar1 = DAT_0015da80;
  if (param_1 == 0) {
    return;
  }
  if (DAT_0015da88 == (undefined4 *)0x0) {
    puVar4 = (undefined4 *)PyMem_Malloc(0x200);
    if (puVar4 == (undefined4 *)0x0) {
      return;
    }
    DAT_0015da84 = 0x40;
    DAT_0015da80 = 1;
    DAT_0015da88 = puVar4;
    *puVar4 = param_2;
    puVar4[1] = param_1;
  }
  else {
    iVar5 = FUN_00026344(DAT_0015da88,DAT_0015da80,param_1);
    if ((iVar5 < iVar1) && (puVar4[iVar5 * 2 + 1] == param_1)) {
      uVar6 = puVar4[iVar5 * 2];
      puVar4[iVar5 * 2] = param_2;
      FUN_00026bb0/*=Py_DECREF*/(uVar6);
      return;
    }
    iVar7 = DAT_0015da80;
    iVar2 = DAT_0015da84;
    puVar3 = DAT_0015da88;
    if (iVar1 == DAT_0015da84) {
      puVar4 = (undefined4 *)PyMem_Realloc(puVar4,(iVar1 + 0x40) * 8);
      iVar7 = DAT_0015da80;
      iVar2 = iVar1 + 0x40;
      puVar3 = puVar4;
      if (puVar4 == (undefined4 *)0x0) {
        return;
      }
    }
    for (; DAT_0015da88 = puVar3, DAT_0015da84 = iVar2, iVar5 < iVar7; iVar7 = iVar7 + -1) {
      uVar6 = (puVar4 + iVar7 * 2 + -2)[1];
      puVar4[iVar7 * 2] = puVar4[iVar7 * 2 + -2];
      (puVar4 + iVar7 * 2)[1] = uVar6;
      iVar2 = DAT_0015da84;
      puVar3 = DAT_0015da88;
    }
    DAT_0015da80 = DAT_0015da80 + 1;
    puVar4[iVar5 * 2 + 1] = param_1;
    puVar4[iVar5 * 2] = param_2;
  }
  FUN_00027a8c/*=Py_INCREF*/(param_2);
  return;
}


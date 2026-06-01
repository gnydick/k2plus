/* FUN_00028534 @ 00028534 */

int FUN_00028534(undefined4 param_1,int param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  
  iVar1 = _PyThreadState_UncheckedGet();
  iVar2 = PyFrame_New(iVar1,param_1,param_4,0);
  iVar3 = iVar2;
  if (iVar2 != 0) {
    puVar4 = (undefined4 *)(iVar2 + DAT_0015da90);
    for (iVar3 = 0; iVar3 < param_3; iVar3 = iVar3 + 1) {
      FUN_00027a8c/*=Py_INCREF*/(*(undefined4 *)(param_2 + iVar3 * 4));
      *puVar4 = *(undefined4 *)(param_2 + iVar3 * 4);
      puVar4 = puVar4 + 1;
    }
    iVar3 = PyEval_EvalFrameEx(iVar2,0);
    *(int *)(iVar1 + 0x10) = *(int *)(iVar1 + 0x10) + 1;
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
    *(int *)(iVar1 + 0x10) = *(int *)(iVar1 + 0x10) + -1;
  }
  return iVar3;
}


/* FUN_00028ae4 @ 00028ae4 */

void FUN_00028ae4(undefined4 param_1,int param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = _PyThreadState_UncheckedGet();
  iVar3 = param_3;
  if ((param_2 != 0) && (param_2 = FUN_0002744c(uVar1,param_2), param_2 != 0)) {
    iVar3 = -param_2;
  }
  iVar2 = FUN_00027dcc(iVar3);
  if (iVar2 == 0) {
    iVar2 = FUN_00027598(param_1,param_2,param_3,param_4);
    if (iVar2 == 0) {
      iVar3 = 0;
      goto LAB_00028b88;
    }
    FUN_000289b0(iVar3,iVar2);
  }
  iVar3 = PyFrame_New(uVar1,iVar2,DAT_0015da8c,0);
  if (iVar3 != 0) {
    *(int *)(iVar3 + 0x38) = param_3;
    PyTraceBack_Here();
  }
LAB_00028b88:
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  return;
}


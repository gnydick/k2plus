/* FUN_0002e684 @ 0002e684 */

undefined4 FUN_0002e684(int param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  iVar3 = *(int *)(param_1 + 0x10);
  iVar4 = *(int *)(param_1 + 8);
  uVar5 = *(undefined4 *)(param_1 + 0xc);
  iVar1 = Py_EnterRecursiveCall(" while calling a Python object");
  if (iVar1 != 0) {
    return 0;
  }
  if ((*(int *)(iVar4 + 0x10) == 0) && (*(int *)(iVar4 + 0x1c) == 0x43)) {
    if (iVar3 == 0) {
      iVar1 = *(int *)(iVar4 + 8);
      if (iVar1 != param_3) goto LAB_0002e6f0;
    }
    else {
      if ((param_3 != 0) || (iVar1 = *(int *)(iVar4 + 8), iVar1 != *(int *)(iVar3 + 8)))
      goto LAB_0002e6f0;
      param_2 = iVar3 + 0xc;
    }
    uVar5 = FUN_00028534(iVar4,param_2,iVar1,uVar5);
  }
  else {
LAB_0002e6f0:
    uVar2 = 0;
    if (iVar3 != 0) {
      uVar2 = *(undefined4 *)(iVar3 + 8);
      iVar3 = iVar3 + 0xc;
    }
    uVar5 = PyEval_EvalCodeEx(iVar4,uVar5,0,param_2,param_3,0,0,iVar3,uVar2,
                              *(undefined4 *)(param_1 + 0x14),*(undefined4 *)(param_1 + 0x18));
    FUN_00027104/*=Py_XDECREF*/(0);
  }
  Py_LeaveRecursiveCall();
  return uVar5;
}


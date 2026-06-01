/* FUN_0002c810 @ 0002c810 */

int FUN_0002c810(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  if (DAT_001558ac == (code *)0x0) {
    if (DAT_001558b0 == 0) {
      iVar3 = FUN_0002c78c();
      if (iVar3 < 0) {
        return 0;
      }
      if (DAT_001558ac != (code *)0x0) goto LAB_0002c830;
    }
  }
  else {
LAB_0002c830:
    if ((DAT_001558b4 & 1) != 0) {
      iVar2 = PyTuple_New(1);
      iVar3 = iVar2;
      if (iVar2 != 0) {
        FUN_00027a8c/*=Py_INCREF*/(param_2);
        uVar1 = DAT_001558b4;
        *(undefined4 *)(iVar2 + 0xc) = param_2;
        if ((uVar1 & 2) == 0) {
          iVar3 = (*DAT_001558ac)(param_1,iVar2);
        }
        else {
          iVar3 = (*DAT_001558ac)(param_1,iVar2,0);
        }
      }
      goto LAB_0002c884;
    }
  }
  iVar2 = PyTuple_New(2);
  iVar3 = iVar2;
  if (iVar2 != 0) {
    FUN_00027a8c/*=Py_INCREF*/(param_1);
    *(undefined4 *)(iVar2 + 0xc) = param_1;
    FUN_00027a8c/*=Py_INCREF*/(param_2);
    *(undefined4 *)(iVar2 + 0x10) = param_2;
    iVar3 = FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_001558b0,iVar2,0);
  }
LAB_0002c884:
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  return iVar3;
}


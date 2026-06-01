/* FUN_0002982c @ 0002982c */

undefined4 FUN_0002982c(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((param_2 != 0) &&
     (iVar1 = FUN_00029378(*(undefined4 *)(*(int *)(param_2 + 4) + 0x54),0x10000000), iVar1 != 0)) {
    uVar2 = *(undefined4 *)(param_1 + 0x30);
    FUN_00027a8c/*=Py_INCREF*/(param_2);
    *(int *)(param_1 + 0x30) = param_2;
    FUN_00027104/*=Py_XDECREF*/(uVar2);
    return 0;
  }
  PyErr_SetString(PyExc_TypeError,"__qualname__ must be set to a string object");
  return 0xffffffff;
}


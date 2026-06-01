/* FUN_0010d28c @ 0010d28c */

undefined4 FUN_0010d28c(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_1 != param_2) {
    uVar2 = *(undefined4 *)(param_1 + 4);
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar2,&PyLong_Type,param_3,&PyLong_Type,param_1,&PyLong_Type,param_3);
    if (iVar1 == 0) {
      iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar2,&PyFloat_Type);
      if (iVar1 == 0) {
        uVar2 = PyObject_RichCompare(param_1,param_2,3);
        return uVar2;
      }
      if (*(double *)(param_1 + 8) != 0.0) goto LAB_0010d2f8;
    }
    else if (*(int *)(param_1 + 8) != 0) {
LAB_0010d2f8:
      iVar1 = 0x2a0;
      goto LAB_0010d2a4;
    }
  }
  iVar1 = 0x284;
LAB_0010d2a4:
  uVar2 = *(undefined4 *)((int)&__DT_PLTGOT + iVar1);
  FUN_00027a8c/*=Py_INCREF*/(uVar2);
  return uVar2;
}


/* FUN_00029ee4 @ 00029ee4 */

undefined4 FUN_00029ee4(int param_1,int param_2,undefined4 param_3)

{
  uint extraout_r2;
  int extraout_r2_00;
  int iVar1;
  undefined4 uVar2;
  bool bVar3;
  
  if (param_1 != param_2) {
    uVar2 = *(undefined4 *)(param_1 + 4);
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar2,&PyLong_Type,param_3,&PyLong_Type,param_1,&PyLong_Type);
    if (iVar1 == 0) {
      iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar2,&PyFloat_Type);
      if (iVar1 == 0) {
        uVar2 = PyObject_RichCompare(param_1,param_2,2);
        return uVar2;
      }
      if (*(double *)(param_1 + 8) != (double)(longlong)extraout_r2_00) goto LAB_00029f58;
    }
    else {
      if (extraout_r2 == 0) {
        bVar3 = *(int *)(param_1 + 8) == 0;
      }
      else {
        if (*(int *)(param_1 + 8) != 1) goto LAB_00029f58;
        bVar3 = extraout_r2 == *(ushort *)(param_1 + 0xc);
      }
      if (!bVar3) {
LAB_00029f58:
        iVar1 = 0x284;
        goto LAB_00029efc;
      }
    }
  }
  iVar1 = 0x2a0;
LAB_00029efc:
  uVar2 = *(undefined4 *)((int)&__DT_PLTGOT + iVar1);
  FUN_00027a8c/*=Py_INCREF*/(uVar2);
  return uVar2;
}


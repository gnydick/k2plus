/* FUN_0002d850 @ 0002d850 */

undefined4 FUN_0002d850(int param_1,uint param_2,undefined4 param_3,int param_4,uint param_5)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  undefined4 *puVar5;
  
  if (param_4 == 0) {
    iVar3 = *(int *)(param_1 + 4);
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(iVar3,&PyList_Type,param_3,&PyList_Type,param_1,&PyList_Type,param_3);
    if (iVar1 == 0) {
      puVar5 = *(undefined4 **)(iVar3 + 0x34);
      if ((puVar5 != (undefined4 *)0x0) && (puVar5[5] != 0)) {
        if (((param_5 & param_2 >> 0x1f) != 0) && ((code *)*puVar5 != (code *)0x0)) {
          iVar1 = (*(code *)*puVar5)(param_1);
          if (iVar1 < 0) {
            iVar1 = PyErr_ExceptionMatches(PyExc_OverflowError);
            if (iVar1 == 0) {
              return 0xffffffff;
            }
            PyErr_Clear();
          }
          else {
            param_2 = param_2 + iVar1;
          }
        }
                    /* WARNING: Could not recover jumptable at 0x0002d958. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        uVar2 = (*(code *)puVar5[5])(param_1,param_2,param_3);
        return uVar2;
      }
      goto LAB_00026bf0;
    }
  }
  uVar4 = param_2;
  if ((param_5 & param_2 >> 0x1f) != 0) {
    uVar4 = param_2 + *(int *)(param_1 + 8);
  }
  iVar1 = FUN_00025e98(uVar4);
  if (iVar1 != 0) {
    uVar2 = *(undefined4 *)(*(int *)(param_1 + 0xc) + uVar4 * 4);
    FUN_00027a8c/*=Py_INCREF*/(param_3);
    *(undefined4 *)(*(int *)(param_1 + 0xc) + uVar4 * 4) = param_3;
    FUN_00026bb0/*=Py_DECREF*/(uVar2);
    return 1;
  }
LAB_00026bf0:
  iVar1 = PyLong_FromSsize_t(param_2);
  if (iVar1 == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    uVar2 = PyObject_SetItem(param_1,iVar1,param_3);
    FUN_00026bb0/*=Py_DECREF*/(iVar1);
  }
  return uVar2;
}


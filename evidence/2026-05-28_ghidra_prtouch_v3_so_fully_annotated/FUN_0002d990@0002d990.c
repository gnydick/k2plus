/* FUN_0002d990 @ 0002d990 */

int FUN_0002d990/*=__Pyx_GetItemInt*/(int param_1,uint param_2,undefined4 param_3)

{
  int iVar1;
  uint extraout_r2;
  uint extraout_r2_00;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  
  iVar4 = *(int *)(param_1 + 4);
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(iVar4,&PyList_Type,param_3,&PyList_Type,param_1,&PyList_Type);
  if (iVar1 == 0) {
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(iVar4,&PyTuple_Type);
    if (iVar1 == 0) {
      puVar5 = *(undefined4 **)(iVar4 + 0x34);
      if ((puVar5 != (undefined4 *)0x0) && (puVar5[3] != 0)) {
        if (((extraout_r2_00 & param_2 >> 0x1f) != 0) && ((code *)*puVar5 != (code *)0x0)) {
          iVar1 = (*(code *)*puVar5)(param_1);
          if (iVar1 < 0) {
            iVar1 = PyErr_ExceptionMatches(PyExc_OverflowError);
            if (iVar1 == 0) {
              return 0;
            }
            PyErr_Clear();
          }
          else {
            param_2 = param_2 + iVar1;
          }
        }
                    /* WARNING: Could not recover jumptable at 0x0002daf4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        iVar1 = (*(code *)puVar5[3])(param_1,param_2);
        return iVar1;
      }
    }
    else {
      uVar2 = extraout_r2_00 ^ 1;
      if (-1 < (int)param_2) {
        uVar2 = uVar2 | 1;
      }
      uVar3 = param_2;
      if ((uVar2 & 1) == 0) {
        uVar3 = param_2 + *(int *)(param_1 + 8);
      }
      iVar1 = FUN_00025e98(uVar3);
      if (iVar1 != 0) {
        iVar1 = *(int *)(param_1 + uVar3 * 4 + 0xc);
        goto LAB_0002da70;
      }
    }
  }
  else {
    uVar2 = extraout_r2 ^ 1;
    if (-1 < (int)param_2) {
      uVar2 = uVar2 | 1;
    }
    uVar3 = param_2;
    if ((uVar2 & 1) == 0) {
      uVar3 = param_2 + *(int *)(param_1 + 8);
    }
    iVar1 = FUN_00025e98(uVar3);
    if (iVar1 != 0) {
      iVar1 = *(int *)(*(int *)(param_1 + 0xc) + uVar3 * 4);
LAB_0002da70:
      FUN_00027a8c/*=Py_INCREF*/(iVar1);
      return iVar1;
    }
  }
  iVar4 = PyLong_FromSsize_t(param_2);
  iVar1 = iVar4;
  if (iVar4 != 0) {
    iVar1 = PyObject_GetItem(param_1);
    FUN_00026bb0/*=Py_DECREF*/(iVar4);
  }
  return iVar1;
}


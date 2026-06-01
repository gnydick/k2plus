/* FUN_0002db10 @ 0002db10 */

int FUN_0002db10(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = *(int *)(param_1 + 0x34);
  FUN_00027104/*=Py_XDECREF*/(0);
  iVar1 = FUN_0002d990/*=__Pyx_GetItemInt*/(param_2,1,0);
  if (iVar1 == 0) {
    uVar3 = 0x3fec;
    iVar2 = 0;
  }
  else {
    iVar2 = *(int *)(iVar2 + 8);
    if (iVar2 == 0) {
      uVar3 = 0x3fee;
      FUN_00026728("pres_bst_time");
      iVar2 = 0;
      goto LAB_0002db60;
    }
    iVar2 = PyNumber_Subtract(iVar1,iVar2);
    if (iVar2 == 0) {
      uVar3 = 0x3fef;
      goto LAB_0002db60;
    }
    FUN_00026bb0/*=Py_DECREF*/(iVar1);
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyLong_Type);
    if (iVar1 == 0) {
      iVar1 = PyNumber_Absolute(iVar2);
    }
    else {
      if (-1 < *(int *)(iVar2 + 8)) {
        FUN_00027a8c/*=Py_INCREF*/();
        iVar1 = iVar2;
        goto LAB_0002dbe4;
      }
      iVar1 = FUN_00027a50(iVar2);
    }
    if (iVar1 != 0) {
LAB_0002dbe4:
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      return iVar1;
    }
    uVar3 = 0x3ff2;
    iVar1 = 0;
  }
LAB_0002db60:
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchStep.get_bst_zoft.lambda2",uVar3,0x163,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


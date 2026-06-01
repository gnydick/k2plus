/* FUN_0002ac30 @ 0002ac30 */

int FUN_0002ac30(undefined4 param_1)

{
  int iVar1;
  
  FUN_00027104/*=Py_XDECREF*/(0);
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dad0/*=suspended_det_status*/);
  if (iVar1 == 0) {
    FUN_00027104/*=Py_XDECREF*/();
    FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.get_suspended_det_status",0xdacd,
                 0x5d7,"klippy/extras/prtouch_v3_wrapper.py");
  }
  return iVar1;
}


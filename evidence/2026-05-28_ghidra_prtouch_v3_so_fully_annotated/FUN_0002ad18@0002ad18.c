/* FUN_0002ad18 @ 0002ad18 */

int FUN_0002ad18(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = *(int *)(param_1 + 0x34);
  FUN_00027104/*=Py_XDECREF*/(0);
  iVar1 = *(int *)(iVar1 + 8);
  if (iVar1 == 0) {
    uVar2 = 0x73c3;
    FUN_00026728(&DAT_00141cf8);
  }
  else {
    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015dad8/*=g29_adjz*/);
    if (iVar1 != 0) {
      return iVar1;
    }
    uVar2 = 0x73c4;
  }
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.__init__.lambda4",uVar2,0x36d,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


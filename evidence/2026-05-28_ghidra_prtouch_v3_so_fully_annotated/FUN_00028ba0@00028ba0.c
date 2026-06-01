/* FUN_00028ba0 @ 00028ba0 */

int FUN_00028ba0(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = *(int *)(param_1 + 0x34);
  FUN_00027104/*=Py_XDECREF*/(0);
  iVar1 = *(int *)(iVar1 + 8);
  if (iVar1 == 0) {
    uVar2 = 0x73f8;
    FUN_00026728(&DAT_00141cf8);
  }
  else {
    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015da94/*=pos_zoft*/);
    if (iVar1 != 0) {
      return iVar1;
    }
    uVar2 = 0x73f9;
  }
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.__init__.lambda5",uVar2,0x36e,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


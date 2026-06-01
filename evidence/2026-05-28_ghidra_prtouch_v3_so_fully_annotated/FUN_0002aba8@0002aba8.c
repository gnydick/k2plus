/* FUN_0002aba8 @ 0002aba8 */

int FUN_0002aba8(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = *(int *)(param_1 + 0x34);
  FUN_00027104/*=Py_XDECREF*/(0);
  iVar1 = *(int *)(iVar1 + 0x10);
  if (iVar1 == 0) {
    uVar2 = 0xf821;
    FUN_00026728(&DAT_00141cf8);
  }
  else {
    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015dacc/*=def_hmvz_quick*/);
    if (iVar1 != 0) {
      return iVar1;
    }
    uVar2 = 0xf822;
  }
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.cal_bst_probe_z"
               ,uVar2,0x6e0,"klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


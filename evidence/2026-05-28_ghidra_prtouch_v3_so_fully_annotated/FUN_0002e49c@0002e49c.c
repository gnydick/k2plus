/* FUN_0002e49c @ 0002e49c */

int FUN_0002e49c(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = *(int *)(param_1 + 0x34);
  FUN_00027104/*=Py_XDECREF*/(0);
  iVar2 = *(int *)(iVar2 + 0x10);
  if (iVar2 == 0) {
    uVar3 = 0xf8e5;
    FUN_00026728(&DAT_00141cf8);
    iVar2 = 0;
    iVar1 = 0;
  }
  else {
    iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015dc6c/*=pro_idxs*/);
    if (iVar2 == 0) {
      uVar3 = 0xf8e6;
      iVar1 = 0;
    }
    else {
      iVar1 = FUN_0002e468(iVar2,param_2);
      if (iVar1 == 0) {
        uVar3 = 0xf8e8;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        iVar2 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar1,2,0);
        if (iVar2 != 0) {
          FUN_00026bb0/*=Py_DECREF*/(iVar1);
          return iVar2;
        }
        uVar3 = 0xf8eb;
        iVar2 = 0;
      }
    }
  }
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.probe_abnormal_retry.lambda10"
               ,uVar3,0x6f5,"klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


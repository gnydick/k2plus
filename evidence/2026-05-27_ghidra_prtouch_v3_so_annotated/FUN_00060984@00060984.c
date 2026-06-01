/* FUN_00060984 @ 00060984 */

undefined4 FUN_00060984(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int local_20;
  int local_1c;
  
  iVar4 = *(int *)(param_2 + 8);
  local_20 = 0;
  local_1c = 0;
  iVar2 = param_2;
  if (param_3 == 0) {
    if (iVar4 == 2) {
      local_20 = *(int *)(param_2 + 0xc);
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_00060adc;
    }
LAB_00060af4:
    FUN_00026680("probe_abnormal_retry",1,2,2,*(undefined4 *)(param_2 + 8),iVar2);
    uVar3 = 0xf877;
    goto LAB_00060aa4;
  }
  if (iVar4 == 1) {
LAB_00060a28:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar4 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_00060a28;
    }
    if (iVar4 != 0) goto LAB_00060af4;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar4 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d248/*=pos_x*/,*(undefined4 *)(DAT_0015d248/*=pos_x*/ + 0xc));
    if (local_20 == 0) goto LAB_00060af4;
    iVar1 = iVar1 + -1;
LAB_00060a5c:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d244/*=pos_y*/,*(undefined4 *)(DAT_0015d244/*=pos_y*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("probe_abnormal_retry",1,2,2,1);
      uVar3 = 0xf866;
      goto LAB_00060aa4;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar4 == 1) goto LAB_00060a5c;
  if ((iVar1 < 1) ||
     (iVar2 = FUN_0002b674(param_3,&DAT_00155e5c,&local_20,iVar4,"probe_abnormal_retry"), -1 < iVar2
     )) {
LAB_00060adc:
    uVar3 = FUN_0005e430(param_1,local_20,local_1c);
    return uVar3;
  }
  uVar3 = 0xf86a;
LAB_00060aa4:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.probe_abnormal_retry"
               ,uVar3,0x6e2,"klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


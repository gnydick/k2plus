/* FUN_001025e4 @ 001025e4 */

undefined4 FUN_001025e4(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int local_20;
  int local_1c;
  
  iVar3 = *(int *)(param_2 + 8);
  local_20 = 0;
  local_1c = 0;
  if (param_3 == 0) {
    if (iVar3 == 2) {
      local_20 = *(int *)(param_2 + 0xc);
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_0010273c;
    }
LAB_0010274c:
    FUN_00026680("cmd_BED_MESH_CALIBRATE",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0xf7ae;
    goto LAB_00102704;
  }
  if (iVar3 == 1) {
LAB_00102688:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_00102688;
    }
    if (iVar3 != 0) goto LAB_0010274c;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
    if (local_20 == 0) goto LAB_0010274c;
    iVar1 = iVar1 + -1;
LAB_001026bc:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d3ac/*=gcmd*/,*(undefined4 *)(DAT_0015d3ac/*=gcmd*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("cmd_BED_MESH_CALIBRATE",1,2,2,1);
      uVar2 = 0xf79d;
      goto LAB_00102704;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto LAB_001026bc;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,&DAT_0015603c,&local_20,iVar3,"cmd_BED_MESH_CALIBRATE"),
     -1 < iVar3)) {
LAB_0010273c:
    uVar2 = FUN_000ddc1c(local_20,local_1c);
    return uVar2;
  }
  uVar2 = 0xf7a1;
LAB_00102704:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE",uVar2,0x6bf,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


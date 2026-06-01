/* FUN_000dd838 @ 000dd838 */

undefined4 FUN_000dd838(undefined4 param_1,int param_2,int param_3)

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
      goto LAB_000dd98c;
    }
LAB_000dd99c:
    FUN_00026680("probe_outlier_check",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0x936f;
    goto LAB_000dd954;
  }
  if (iVar3 == 1) {
LAB_000dd8d8:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_000dd8d8;
    }
    if (iVar3 != 0) goto LAB_000dd99c;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
    if (local_20 == 0) goto LAB_000dd99c;
    iVar1 = iVar1 + -1;
LAB_000dd90c:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d0e4/*=src_matx*/,*(undefined4 *)(DAT_0015d0e4/*=src_matx*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("probe_outlier_check",1,2,2,1);
      uVar2 = 0x935e;
      goto LAB_000dd954;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto LAB_000dd90c;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,&DAT_00156000,&local_20,iVar3,"probe_outlier_check"), -1 < iVar3)
     ) {
LAB_000dd98c:
    uVar2 = FUN_000c26f0(local_20,local_1c);
    return uVar2;
  }
  uVar2 = 0x9362;
LAB_000dd954:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.probe_outlier_check",uVar2,0x3f2,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


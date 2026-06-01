/* FUN_000376a8 @ 000376a8 */

undefined4 FUN_000376a8(undefined4 param_1,int param_2,int param_3)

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
      goto LAB_00037800;
    }
LAB_00037810:
    FUN_00026680("disturb_ctl",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0xaed2;
    goto LAB_000377c8;
  }
  if (iVar3 == 1) {
LAB_0003774c:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_0003774c;
    }
    if (iVar3 != 0) goto LAB_00037810;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
    if (local_20 == 0) goto LAB_00037810;
    iVar1 = iVar1 + -1;
LAB_00037780:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d614/*=is_set*/,*(undefined4 *)(DAT_0015d614/*=is_set*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("disturb_ctl",1,2,2,1);
      uVar2 = 0xaec1;
      goto LAB_000377c8;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto LAB_00037780;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,&DAT_00155d64,&local_20,iVar3,"disturb_ctl"), -1 < iVar3)) {
LAB_00037800:
    uVar2 = FUN_00036bcc(local_20,local_1c);
    return uVar2;
  }
  uVar2 = 0xaec5;
LAB_000377c8:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.disturb_ctl",uVar2,0x48b,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


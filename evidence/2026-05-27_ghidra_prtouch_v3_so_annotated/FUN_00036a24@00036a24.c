/* FUN_00036a24 @ 00036a24 */

undefined4 FUN_00036a24(undefined4 param_1,int param_2,int param_3)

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
      goto LAB_00036b74;
    }
LAB_00036b84:
    FUN_00026680("get_status",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0xb2d0;
    goto LAB_00036b44;
  }
  if (iVar3 == 1) {
LAB_00036ac8:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_00036ac8;
    }
    if (iVar3 != 0) goto LAB_00036b84;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
    if (local_20 == 0) goto LAB_00036b84;
    iVar1 = iVar1 + -1;
LAB_00036afc:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d62c/*=eventtime*/,*(undefined4 *)(DAT_0015d62c/*=eventtime*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("get_status",1,2,2,1);
      uVar2 = 0xb2bf;
      goto LAB_00036b44;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto LAB_00036afc;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,&DAT_00155d58,&local_20,iVar3,"get_status"), -1 < iVar3)) {
LAB_00036b74:
    uVar2 = FUN_00036838(local_20);
    return uVar2;
  }
  uVar2 = 0xb2c3;
LAB_00036b44:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.get_status",uVar2,0x4b0,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


/* FUN_00072fa0 @ 00072fa0 */

undefined4 FUN_00072fa0(undefined4 param_1,int param_2,int param_3)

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
      goto LAB_000730f8;
    }
LAB_00073108:
    FUN_00026680("cmd_NOZZLE_CLEAR",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0xe391;
    goto LAB_000730c0;
  }
  if (iVar3 == 1) {
LAB_00073044:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_00073044;
    }
    if (iVar3 != 0) goto LAB_00073108;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
    if (local_20 == 0) goto LAB_00073108;
    iVar1 = iVar1 + -1;
LAB_00073078:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d3ac/*=gcmd*/,*(undefined4 *)(DAT_0015d3ac/*=gcmd*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("cmd_NOZZLE_CLEAR",1,2,2,1);
      uVar2 = 0xe380;
      goto LAB_000730c0;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto LAB_00073078;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,&DAT_00155e68,&local_20,iVar3,"cmd_NOZZLE_CLEAR"), -1 < iVar3)) {
LAB_000730f8:
    uVar2 = FUN_00065888(local_20,local_1c);
    return uVar2;
  }
  uVar2 = 0xe384;
LAB_000730c0:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR",uVar2,0x621,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


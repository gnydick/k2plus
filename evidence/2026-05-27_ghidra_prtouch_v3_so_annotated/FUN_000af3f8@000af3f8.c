/* FUN_000af3f8 @ 000af3f8 */

undefined4 FUN_000af3f8(undefined4 param_1,int param_2,int param_3)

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
      goto LAB_000af54c;
    }
LAB_000af55c:
    FUN_00026680("cmd_READ_PRES",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0x2c63;
    goto LAB_000af514;
  }
  if (iVar3 == 1) {
LAB_000af498:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_000af498;
    }
    if (iVar3 != 0) goto LAB_000af55c;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
    if (local_20 == 0) goto LAB_000af55c;
    iVar1 = iVar1 + -1;
LAB_000af4cc:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d3ac/*=gcmd*/,*(undefined4 *)(DAT_0015d3ac/*=gcmd*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("cmd_READ_PRES",1,2,2,1);
      uVar2 = 0x2c52;
      goto LAB_000af514;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto LAB_000af4cc;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,&DAT_00155f80,&local_20,iVar3,"cmd_READ_PRES"), -1 < iVar3)) {
LAB_000af54c:
    uVar2 = FUN_000abcf8(local_20,local_1c);
    return uVar2;
  }
  uVar2 = 0x2c56;
LAB_000af514:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchPres.cmd_READ_PRES",uVar2,0xcf,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


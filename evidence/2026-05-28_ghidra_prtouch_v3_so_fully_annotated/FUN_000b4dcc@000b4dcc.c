/* FUN_000b4dcc @ 000b4dcc */

undefined4 FUN_000b4dcc(undefined4 param_1,int param_2,int param_3)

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
      goto LAB_000b4f1c;
    }
LAB_000b4f2c:
    FUN_00026680("cmd_TEST_PRES_AMPLITUDE",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0x3182;
    goto LAB_000b4eec;
  }
  if (iVar3 == 1) {
LAB_000b4e70:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_000b4e70;
    }
    if (iVar3 != 0) goto LAB_000b4f2c;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
    if (local_20 == 0) goto LAB_000b4f2c;
    iVar1 = iVar1 + -1;
LAB_000b4ea4:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d3ac/*=gcmd*/,*(undefined4 *)(DAT_0015d3ac/*=gcmd*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("cmd_TEST_PRES_AMPLITUDE",1,2,2,1);
      uVar2 = 0x3171;
      goto LAB_000b4eec;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto LAB_000b4ea4;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,&DAT_00155f8c,&local_20,iVar3,"cmd_TEST_PRES_AMPLITUDE"),
     -1 < iVar3)) {
LAB_000b4f1c:
    uVar2 = FUN_000af5a4(local_20);
    return uVar2;
  }
  uVar2 = 0x3175;
LAB_000b4eec:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchPres.cmd_TEST_PRES_AMPLITUDE",uVar2,0xe4,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


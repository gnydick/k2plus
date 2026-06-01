/* FUN_000b69f8 @ 000b69f8 */

undefined4 FUN_000b69f8(undefined4 param_1,int param_2,int param_3)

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
      goto LAB_000b6b48;
    }
LAB_000b6b58:
    FUN_00026680("cmd_TEST_PRES",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0x38c0;
    goto LAB_000b6b18;
  }
  if (iVar3 == 1) {
LAB_000b6a9c:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_000b6a9c;
    }
    if (iVar3 != 0) goto LAB_000b6b58;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
    if (local_20 == 0) goto LAB_000b6b58;
    iVar1 = iVar1 + -1;
LAB_000b6ad0:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d3ac/*=gcmd*/,*(undefined4 *)(DAT_0015d3ac/*=gcmd*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("cmd_TEST_PRES",1,2,2,1);
      uVar2 = 0x38af;
      goto LAB_000b6b18;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto LAB_000b6ad0;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,&DAT_00155f98,&local_20,iVar3,"cmd_TEST_PRES"), -1 < iVar3)) {
LAB_000b6b48:
    uVar2 = FUN_000b4f74(local_20);
    return uVar2;
  }
  uVar2 = 0x38b3;
LAB_000b6b18:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchPres.cmd_TEST_PRES",uVar2,0x124,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


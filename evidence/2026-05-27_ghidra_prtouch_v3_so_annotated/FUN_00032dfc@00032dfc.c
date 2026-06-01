/* FUN_00032dfc @ 00032dfc */

undefined4 FUN_00032dfc(undefined4 param_1,int param_2,int param_3)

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
      goto LAB_00032f4c;
    }
LAB_00032f5c:
    FUN_00026680("cmd_TEST_SWAP",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0xd877;
    goto LAB_00032f1c;
  }
  if (iVar3 == 1) {
LAB_00032ea0:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_00032ea0;
    }
    if (iVar3 != 0) goto LAB_00032f5c;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
    if (local_20 == 0) goto LAB_00032f5c;
    iVar1 = iVar1 + -1;
LAB_00032ed4:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d3ac/*=gcmd*/,*(undefined4 *)(DAT_0015d3ac/*=gcmd*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("cmd_TEST_SWAP",1,2,2,1);
      uVar2 = 0xd866;
      goto LAB_00032f1c;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto LAB_00032ed4;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,&DAT_00155d2c,&local_20,iVar3,"cmd_TEST_SWAP"), -1 < iVar3)) {
LAB_00032f4c:
    uVar2 = FUN_00031f50(local_20);
    return uVar2;
  }
  uVar2 = 0xd86a;
LAB_00032f1c:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_TEST_SWAP",uVar2,0x5c3,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


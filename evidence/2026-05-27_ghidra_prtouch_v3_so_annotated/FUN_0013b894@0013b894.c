/* FUN_0013b894 @ 0013b894 */

undefined4 FUN_0013b894(undefined4 param_1,int param_2,int param_3)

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
      goto LAB_0013b9e8;
    }
LAB_0013b9f8:
    FUN_00026680("cmd_AUTO_APAX",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0x5913;
    goto LAB_0013b9b0;
  }
  if (iVar3 == 1) {
LAB_0013b934:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_0013b934;
    }
    if (iVar3 != 0) goto LAB_0013b9f8;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
    if (local_20 == 0) goto LAB_0013b9f8;
    iVar1 = iVar1 + -1;
LAB_0013b968:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d3ac/*=gcmd*/,*(undefined4 *)(DAT_0015d3ac/*=gcmd*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("cmd_AUTO_APAX",1,2,2,1);
      uVar2 = 0x5902;
      goto LAB_0013b9b0;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto LAB_0013b968;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,&DAT_00156078,&local_20,iVar3,"cmd_AUTO_APAX"), -1 < iVar3)) {
LAB_0013b9e8:
    uVar2 = FUN_0011a248(local_20,local_1c);
    return uVar2;
  }
  uVar2 = 0x5906;
LAB_0013b9b0:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax.cmd_AUTO_APAX",uVar2,0x1fe,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


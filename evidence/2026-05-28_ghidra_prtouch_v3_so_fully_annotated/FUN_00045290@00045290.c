/* FUN_00045290 @ 00045290 */

undefined4 FUN_00045290(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int local_20;
  int local_1c;
  
  iVar4 = *(int *)(param_2 + 8);
  local_20 = 0;
  local_1c = 0;
  iVar2 = param_2;
  if (param_3 == 0) {
    if (iVar4 == 2) {
      local_20 = *(int *)(param_2 + 0xc);
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_000453e4;
    }
LAB_000453fc:
    FUN_00026680("lambda1",1,2,2,*(undefined4 *)(param_2 + 8),iVar2);
    uVar3 = 0x2cac;
    goto LAB_000453ac;
  }
  if (iVar4 == 1) {
LAB_00045330:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar4 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_00045330;
    }
    if (iVar4 != 0) goto LAB_000453fc;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar4 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015e188/*=lst*/,*(undefined4 *)(DAT_0015e188/*=lst*/ + 0xc));
    if (local_20 == 0) goto LAB_000453fc;
    iVar1 = iVar1 + -1;
LAB_00045364:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015e18c/*=ft*/,*(undefined4 *)(DAT_0015e18c/*=ft*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("lambda1",1,2,2,1);
      uVar3 = 0x2c9b;
      goto LAB_000453ac;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar4 == 1) goto LAB_00045364;
  if ((iVar1 < 1) ||
     (iVar2 = FUN_0002b674(param_3,&DAT_00155dd0,&local_20,iVar4,"lambda1"), -1 < iVar2)) {
LAB_000453e4:
    uVar3 = FUN_00044eb8(param_1,local_20,local_1c);
    return uVar3;
  }
  uVar3 = 0x2c9f;
LAB_000453ac:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchPres.cmd_READ_PRES.lambda1",uVar3,0xd8,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


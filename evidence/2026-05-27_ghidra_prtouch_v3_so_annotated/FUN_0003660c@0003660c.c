/* FUN_0003660c @ 0003660c */

undefined4 FUN_0003660c(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined *puVar2;
  undefined4 uVar3;
  int iVar4;
  int local_24;
  int local_20;
  undefined *local_1c;
  
  local_24 = 0;
  local_20 = 0;
  iVar4 = *(int *)(param_2 + 8);
  local_1c = &_Py_TrueStruct;
  if (param_3 == 0) {
    if (iVar4 != 2) {
      if (iVar4 != 3) goto switchD_00036648_default;
      local_1c = *(undefined **)(param_2 + 0x14);
    }
    local_20 = *(int *)(param_2 + 0x10);
    local_24 = *(int *)(param_2 + 0xc);
    goto LAB_000367a4;
  }
  switch(iVar4) {
  case 0:
    goto LAB_00036678;
  case 1:
    goto LAB_00036670;
  case 2:
    break;
  case 3:
    local_1c = *(undefined **)(param_2 + 0x14);
    break;
  default:
    goto switchD_00036648_default;
  }
  local_20 = *(int *)(param_2 + 0x10);
LAB_00036670:
  local_24 = *(int *)(param_2 + 0xc);
LAB_00036678:
  iVar1 = PyDict_Size(param_3);
  if (iVar4 == 1) {
LAB_000366c4:
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d684/*=cmd_line*/,*(undefined4 *)(DAT_0015d684/*=cmd_line*/ + 0xc));
    if (local_20 == 0) {
      FUN_00026680("run_script_from_command",0,2,3,1);
      uVar3 = 0xb70f;
      goto LAB_00036710;
    }
    iVar1 = iVar1 + -1;
LAB_00036730:
    if (iVar1 < 1) goto LAB_000367a4;
    puVar2 = (undefined *)
             _PyDict_GetItem_KnownHash(param_3,DAT_0015d680/*=showlog*/,*(undefined4 *)(DAT_0015d680/*=showlog*/ + 0xc));
    if (puVar2 != (undefined *)0x0) {
      iVar1 = iVar1 + -1;
      local_1c = puVar2;
      goto LAB_0003679c;
    }
  }
  else {
    if (iVar4 == 2) goto LAB_00036730;
    if (iVar4 == 0) {
      local_24 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc))
      ;
      if (local_24 == 0) {
switchD_00036648_default:
        FUN_00026680("run_script_from_command",0,2,3,*(undefined4 *)(param_2 + 8));
        uVar3 = 0xb72b;
        goto LAB_00036710;
      }
      iVar1 = iVar1 + -1;
      goto LAB_000366c4;
    }
LAB_0003679c:
    if (iVar1 < 1) goto LAB_000367a4;
  }
  iVar4 = FUN_0002b674(param_3,&PTR_DAT_00155d48,&local_24,iVar4,"run_script_from_command");
  if (iVar4 < 0) {
    uVar3 = 0xb719;
LAB_00036710:
    FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.run_script_from_command",uVar3,
                 0x4d2,"klippy/extras/prtouch_v3_wrapper.py");
    return 0;
  }
LAB_000367a4:
  uVar3 = FUN_00036228(local_24,local_20,local_1c);
  return uVar3;
}


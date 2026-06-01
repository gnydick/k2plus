/* FUN_000318ac @ 000318ac */

undefined4 FUN_000318ac(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  char *pcVar3;
  int iVar4;
  int local_20;
  int local_1c;
  
  iVar4 = *(int *)(param_2 + 8);
  local_20 = 0;
  local_1c = 0;
  if (param_3 == 0) {
    if (iVar4 == 2) {
      local_20 = *(int *)(param_2 + 0xc);
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_00031a04;
    }
LAB_00031a14:
    FUN_00026680("cmd_SET_CUMULATIVE_HEATING_TIME",1,2,2,*(undefined4 *)(param_2 + 8));
    pcVar3 = "nit_prtouch_v3_wrapper";
    goto LAB_000319cc;
  }
  if (iVar4 == 1) {
LAB_00031950:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar4 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_00031950;
    }
    if (iVar4 != 0) goto LAB_00031a14;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar4 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
    if (local_20 == 0) goto LAB_00031a14;
    iVar1 = iVar1 + -1;
LAB_00031984:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d3ac/*=gcmd*/,*(undefined4 *)(DAT_0015d3ac/*=gcmd*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("cmd_SET_CUMULATIVE_HEATING_TIME",1,2,2,1);
      pcVar3 = "Number_Rshift";
      goto LAB_000319cc;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar4 == 1) goto LAB_00031984;
  if ((iVar1 < 1) ||
     (iVar4 = FUN_0002b674(param_3,&DAT_00155d14,&local_20,iVar4,"cmd_SET_CUMULATIVE_HEATING_TIME"),
     -1 < iVar4)) {
LAB_00031a04:
    uVar2 = FUN_000306a4(local_20,local_1c);
    return uVar2;
  }
  pcVar3 = "er_Rshift";
LAB_000319cc:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_SET_CUMULATIVE_HEATING_TIME",
               pcVar3,0x7df,"klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


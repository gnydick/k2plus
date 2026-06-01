/* FUN_0002ffb4 @ 0002ffb4 */

undefined4 FUN_0002ffb4(undefined4 param_1,int param_2,int param_3)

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
      goto LAB_0003010c;
    }
LAB_0003011c:
    FUN_00026680("cmd_SET_TEMP_NOT_LINEAR",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0xca50;
    goto LAB_000300d4;
  }
  if (iVar3 == 1) {
LAB_00030058:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_00030058;
    }
    if (iVar3 != 0) goto LAB_0003011c;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
    if (local_20 == 0) goto LAB_0003011c;
    iVar1 = iVar1 + -1;
LAB_0003008c:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d3ac/*=gcmd*/,*(undefined4 *)(DAT_0015d3ac/*=gcmd*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("cmd_SET_TEMP_NOT_LINEAR",1,2,2,1);
      uVar2 = 0xca3f;
      goto LAB_000300d4;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto LAB_0003008c;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,&DAT_00155928,&local_20,iVar3,"cmd_SET_TEMP_NOT_LINEAR"),
     -1 < iVar3)) {
LAB_0003010c:
    uVar2 = FUN_0002e788(local_20,local_1c);
    return uVar2;
  }
  uVar2 = 0xca43;
LAB_000300d4:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_SET_TEMP_NOT_LINEAR",uVar2,0x54c
               ,"klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


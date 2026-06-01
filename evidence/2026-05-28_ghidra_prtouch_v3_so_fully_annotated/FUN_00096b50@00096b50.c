/* FUN_00096b50 @ 00096b50 */

undefined4 FUN_00096b50(undefined4 param_1,int param_2,int param_3)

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
      goto LAB_00096ca0;
    }
LAB_00096cb0:
    FUN_00026680("_handle_homing_move_end",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0x8601;
    goto LAB_00096c70;
  }
  if (iVar3 == 1) {
LAB_00096bf4:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_00096bf4;
    }
    if (iVar3 != 0) goto LAB_00096cb0;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
    if (local_20 == 0) goto LAB_00096cb0;
    iVar1 = iVar1 + -1;
LAB_00096c28:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d200/*=hmove*/,*(undefined4 *)(DAT_0015d200/*=hmove*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("_handle_homing_move_end",1,2,2,1);
      uVar2 = 0x85f0;
      goto LAB_00096c70;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto LAB_00096c28;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,&DAT_00155f08,&local_20,iVar3,"_handle_homing_move_end"),
     -1 < iVar3)) {
LAB_00096ca0:
    uVar2 = FUN_00093034(local_20);
    return uVar2;
  }
  uVar2 = 0x85f4;
LAB_00096c70:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper._handle_homing_move_end",uVar2,0x38e
               ,"klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


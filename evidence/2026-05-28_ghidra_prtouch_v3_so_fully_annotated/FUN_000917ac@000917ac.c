/* FUN_000917ac @ 000917ac */

undefined4 FUN_000917ac(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int local_24;
  int local_20;
  int local_1c;
  
  iVar3 = *(int *)(param_2 + 8);
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  if (param_3 == 0) {
    if (iVar3 != 3) goto switchD_000917d8_default;
    local_24 = *(int *)(param_2 + 0xc);
    local_20 = *(int *)(param_2 + 0x10);
    local_1c = *(int *)(param_2 + 0x14);
LAB_00091970:
    uVar2 = FUN_000910f0(local_24,local_20,local_1c);
  }
  else {
    switch(iVar3) {
    case 0:
      goto LAB_00091808;
    case 1:
      goto LAB_00091800;
    case 2:
      break;
    case 3:
      local_1c = *(int *)(param_2 + 0x14);
      break;
    default:
      goto switchD_000917d8_default;
    }
    local_20 = *(int *)(param_2 + 0x10);
LAB_00091800:
    local_24 = *(int *)(param_2 + 0xc);
LAB_00091808:
    iVar1 = PyDict_Size(param_3);
    if (iVar3 == 1) {
LAB_00091854:
      local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d538/*=homing_state*/,*(undefined4 *)(DAT_0015d538/*=homing_state*/ + 0xc))
      ;
      if (local_20 == 0) {
        FUN_00026680("_handle_home_rails_end",1,3,3,1);
        uVar2 = 0x8cdd;
      }
      else {
        iVar1 = iVar1 + -1;
LAB_000918bc:
        local_1c = _PyDict_GetItem_KnownHash
                             (param_3,DAT_0015d534/*=rails*/,*(undefined4 *)(DAT_0015d534/*=rails*/ + 0xc));
        if (local_1c != 0) {
          iVar1 = iVar1 + -1;
          goto LAB_0009190c;
        }
        FUN_00026680("_handle_home_rails_end",1,3,3,2);
        uVar2 = 0x8ce3;
      }
    }
    else {
      if (iVar3 == 2) goto LAB_000918bc;
      if (iVar3 == 0) {
        local_24 = _PyDict_GetItem_KnownHash
                             (param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
        if (local_24 != 0) {
          iVar1 = iVar1 + -1;
          goto LAB_00091854;
        }
switchD_000917d8_default:
        FUN_00026680("_handle_home_rails_end",1,3,3,*(undefined4 *)(param_2 + 8));
        uVar2 = 0x8cf6;
        goto LAB_0009189c;
      }
LAB_0009190c:
      if ((iVar1 < 1) ||
         (iVar3 = FUN_0002b674(param_3,&PTR_DAT_00155ee8,&local_24,iVar3,"_handle_home_rails_end"),
         -1 < iVar3)) goto LAB_00091970;
      uVar2 = 0x8ce7;
    }
LAB_0009189c:
    FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper._handle_home_rails_end",uVar2,
                 0x3be,"klippy/extras/prtouch_v3_wrapper.py");
    uVar2 = 0;
  }
  return uVar2;
}


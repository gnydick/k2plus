/* FUN_00092e14 @ 00092e14 */

undefined4 FUN_00092e14(undefined4 param_1,int param_2,int param_3)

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
    if (iVar3 != 3) goto switchD_00092e40_default;
    local_24 = *(int *)(param_2 + 0xc);
    local_1c = *(int *)(param_2 + 0x14);
LAB_00092fd0:
    uVar2 = FUN_000919d4(local_24,local_1c);
  }
  else {
    switch(iVar3) {
    case 0:
      goto LAB_00092e70;
    case 1:
      goto LAB_00092e68;
    case 2:
      break;
    case 3:
      local_1c = *(int *)(param_2 + 0x14);
      break;
    default:
      goto switchD_00092e40_default;
    }
    local_20 = *(int *)(param_2 + 0x10);
LAB_00092e68:
    local_24 = *(int *)(param_2 + 0xc);
LAB_00092e70:
    iVar1 = PyDict_Size(param_3);
    if (iVar3 == 1) {
LAB_00092ebc:
      local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d538/*=homing_state*/,*(undefined4 *)(DAT_0015d538/*=homing_state*/ + 0xc))
      ;
      if (local_20 == 0) {
        FUN_00026680("_handle_home_rails_begin",1,3,3,1);
        uVar2 = 0x8a98;
      }
      else {
        iVar1 = iVar1 + -1;
LAB_00092f24:
        local_1c = _PyDict_GetItem_KnownHash
                             (param_3,DAT_0015d534/*=rails*/,*(undefined4 *)(DAT_0015d534/*=rails*/ + 0xc));
        if (local_1c != 0) {
          iVar1 = iVar1 + -1;
          goto LAB_00092f74;
        }
        FUN_00026680("_handle_home_rails_begin",1,3,3,2);
        uVar2 = 0x8a9e;
      }
    }
    else {
      if (iVar3 == 2) goto LAB_00092f24;
      if (iVar3 == 0) {
        local_24 = _PyDict_GetItem_KnownHash
                             (param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
        if (local_24 != 0) {
          iVar1 = iVar1 + -1;
          goto LAB_00092ebc;
        }
switchD_00092e40_default:
        FUN_00026680("_handle_home_rails_begin",1,3,3,*(undefined4 *)(param_2 + 8));
        uVar2 = 0x8ab1;
        goto LAB_00092f04;
      }
LAB_00092f74:
      if ((iVar1 < 1) ||
         (iVar3 = FUN_0002b674(param_3,&PTR_DAT_00155ef8,&local_24,iVar3,"_handle_home_rails_begin")
         , -1 < iVar3)) goto LAB_00092fd0;
      uVar2 = 0x8aa2;
    }
LAB_00092f04:
    FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper._handle_home_rails_begin",uVar2,
                 0x3ae,"klippy/extras/prtouch_v3_wrapper.py");
    uVar2 = 0;
  }
  return uVar2;
}


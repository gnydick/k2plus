/* FUN_00055aa8 @ 00055aa8 */

undefined4 FUN_00055aa8(undefined4 param_1,int param_2,int param_3)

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
    if (iVar3 != 3) goto switchD_00055ad4_default;
    local_20 = *(int *)(param_2 + 0x10);
    local_1c = *(int *)(param_2 + 0x14);
LAB_00055c64:
    uVar2 = FUN_00054250(local_20,local_1c);
  }
  else {
    switch(iVar3) {
    case 0:
      goto LAB_00055b04;
    case 1:
      goto LAB_00055afc;
    case 2:
      break;
    case 3:
      local_1c = *(int *)(param_2 + 0x14);
      break;
    default:
      goto switchD_00055ad4_default;
    }
    local_20 = *(int *)(param_2 + 0x10);
LAB_00055afc:
    local_24 = *(int *)(param_2 + 0xc);
LAB_00055b04:
    iVar1 = PyDict_Size(param_3);
    if (iVar3 == 1) {
LAB_00055b50:
      local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d8dc/*=matrix*/,*(undefined4 *)(DAT_0015d8dc/*=matrix*/ + 0xc))
      ;
      if (local_20 == 0) {
        FUN_00026680("bed_mesh_fall_comp_axis",1,3,3,1);
        uVar2 = 0x121c3;
      }
      else {
        iVar1 = iVar1 + -1;
LAB_00055bb8:
        local_1c = _PyDict_GetItem_KnownHash
                             (param_3,DAT_0015d8d8/*=comp_value*/,*(undefined4 *)(DAT_0015d8d8/*=comp_value*/ + 0xc));
        if (local_1c != 0) {
          iVar1 = iVar1 + -1;
          goto LAB_00055c08;
        }
        FUN_00026680("bed_mesh_fall_comp_axis",1,3,3,2);
        uVar2 = 0x121c9;
      }
    }
    else {
      if (iVar3 == 2) goto LAB_00055bb8;
      if (iVar3 == 0) {
        local_24 = _PyDict_GetItem_KnownHash
                             (param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
        if (local_24 != 0) {
          iVar1 = iVar1 + -1;
          goto LAB_00055b50;
        }
switchD_00055ad4_default:
        FUN_00026680("bed_mesh_fall_comp_axis",1,3,3,*(undefined4 *)(param_2 + 8));
        uVar2 = 0x121dc;
        goto LAB_00055b98;
      }
LAB_00055c08:
      if ((iVar1 < 1) ||
         (iVar3 = FUN_0002b674(param_3,&PTR_DAT_00155e14,&local_24,iVar3,"bed_mesh_fall_comp_axis"),
         -1 < iVar3)) goto LAB_00055c64;
      uVar2 = 0x121cd;
    }
LAB_00055b98:
    FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.bed_mesh_fall_comp_axis",uVar2,
                 0x7fc,"klippy/extras/prtouch_v3_wrapper.py");
    uVar2 = 0;
  }
  return uVar2;
}


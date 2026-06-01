/* FUN_00054024 @ 00054024 */

undefined4 FUN_00054024(undefined4 param_1,int param_2,int param_3)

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
    if (iVar3 != 3) goto switchD_00054050_default;
    local_20 = *(int *)(param_2 + 0x10);
    local_1c = *(int *)(param_2 + 0x14);
LAB_000541e0:
    uVar2 = FUN_000516f0(local_20,local_1c);
  }
  else {
    switch(iVar3) {
    case 0:
      goto LAB_00054080;
    case 1:
      goto LAB_00054078;
    case 2:
      break;
    case 3:
      local_1c = *(int *)(param_2 + 0x14);
      break;
    default:
      goto switchD_00054050_default;
    }
    local_20 = *(int *)(param_2 + 0x10);
LAB_00054078:
    local_24 = *(int *)(param_2 + 0xc);
LAB_00054080:
    iVar1 = PyDict_Size(param_3);
    if (iVar3 == 1) {
LAB_000540cc:
      local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d8dc/*=matrix*/,*(undefined4 *)(DAT_0015d8dc/*=matrix*/ + 0xc))
      ;
      if (local_20 == 0) {
        FUN_00026680("bed_mesh_fall_comp_diagonal",1,3,3,1);
        uVar2 = 0x12456;
      }
      else {
        iVar1 = iVar1 + -1;
LAB_00054134:
        local_1c = _PyDict_GetItem_KnownHash
                             (param_3,DAT_0015d8d8/*=comp_value*/,*(undefined4 *)(DAT_0015d8d8/*=comp_value*/ + 0xc));
        if (local_1c != 0) {
          iVar1 = iVar1 + -1;
          goto LAB_00054184;
        }
        FUN_00026680("bed_mesh_fall_comp_diagonal",1,3,3,2);
        uVar2 = 0x1245c;
      }
    }
    else {
      if (iVar3 == 2) goto LAB_00054134;
      if (iVar3 == 0) {
        local_24 = _PyDict_GetItem_KnownHash
                             (param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
        if (local_24 != 0) {
          iVar1 = iVar1 + -1;
          goto LAB_000540cc;
        }
switchD_00054050_default:
        FUN_00026680("bed_mesh_fall_comp_diagonal",1,3,3,*(undefined4 *)(param_2 + 8));
        uVar2 = 0x1246f;
        goto LAB_00054114;
      }
LAB_00054184:
      if ((iVar1 < 1) ||
         (iVar3 = FUN_0002b674(param_3,&PTR_DAT_00155e04,&local_24,iVar3,
                               "bed_mesh_fall_comp_diagonal"), -1 < iVar3)) goto LAB_000541e0;
      uVar2 = 0x12460;
    }
LAB_00054114:
    FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.bed_mesh_fall_comp_diagonal",uVar2
                 ,0x812,"klippy/extras/prtouch_v3_wrapper.py");
    uVar2 = 0;
  }
  return uVar2;
}


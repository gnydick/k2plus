/* FUN_00039188 @ 00039188 */

undefined4 FUN_00039188(undefined4 param_1,int param_2,int param_3)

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
    if (iVar3 != 3) goto switchD_000391b4_default;
    local_24 = *(int *)(param_2 + 0xc);
    local_20 = *(int *)(param_2 + 0x10);
    local_1c = *(int *)(param_2 + 0x14);
LAB_00039348:
    uVar2 = FUN_00037858(local_24,local_20,local_1c);
  }
  else {
    switch(iVar3) {
    case 0:
      goto LAB_000391e4;
    case 1:
      goto LAB_000391dc;
    case 2:
      break;
    case 3:
      local_1c = *(int *)(param_2 + 0x14);
      break;
    default:
      goto switchD_000391b4_default;
    }
    local_20 = *(int *)(param_2 + 0x10);
LAB_000391dc:
    local_24 = *(int *)(param_2 + 0xc);
LAB_000391e4:
    iVar1 = PyDict_Size(param_3);
    if (iVar3 == 1) {
LAB_00039230:
      local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d0e0/*=row_lent*/,*(undefined4 *)(DAT_0015d0e0/*=row_lent*/ + 0xc))
      ;
      if (local_20 == 0) {
        FUN_00026680("exten_matx",1,3,3,1);
        uVar2 = 0x93aa;
      }
      else {
        iVar1 = iVar1 + -1;
LAB_00039298:
        local_1c = _PyDict_GetItem_KnownHash
                             (param_3,DAT_0015d0dc/*=col_lent*/,*(undefined4 *)(DAT_0015d0dc/*=col_lent*/ + 0xc));
        if (local_1c != 0) {
          iVar1 = iVar1 + -1;
          goto LAB_000392e8;
        }
        FUN_00026680("exten_matx",1,3,3,2);
        uVar2 = 0x93b0;
      }
    }
    else {
      if (iVar3 == 2) goto LAB_00039298;
      if (iVar3 == 0) {
        local_24 = _PyDict_GetItem_KnownHash
                             (param_3,DAT_0015d0e4/*=src_matx*/,*(undefined4 *)(DAT_0015d0e4/*=src_matx*/ + 0xc));
        if (local_24 != 0) {
          iVar1 = iVar1 + -1;
          goto LAB_00039230;
        }
switchD_000391b4_default:
        FUN_00026680("exten_matx",1,3,3,*(undefined4 *)(param_2 + 8));
        uVar2 = 0x93c3;
        goto LAB_00039278;
      }
LAB_000392e8:
      if ((iVar1 < 1) ||
         (iVar3 = FUN_0002b674(param_3,&PTR_DAT_00155d80,&local_24,iVar3,"exten_matx"), -1 < iVar3))
      goto LAB_00039348;
      uVar2 = 0x93b4;
    }
LAB_00039278:
    FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.probe_outlier_check.exten_matx",
                 uVar2,0x3f3,"klippy/extras/prtouch_v3_wrapper.py");
    uVar2 = 0;
  }
  return uVar2;
}


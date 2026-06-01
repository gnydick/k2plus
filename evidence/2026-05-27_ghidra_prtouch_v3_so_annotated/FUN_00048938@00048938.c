/* FUN_00048938 @ 00048938 */

undefined4 FUN_00048938(undefined4 param_1,int param_2,int param_3)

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
      goto LAB_00048a90;
    }
LAB_00048aa0:
    FUN_00026680("_handle_resault",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0x1cae;
    goto LAB_00048a58;
  }
  if (iVar3 == 1) {
LAB_000489dc:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_000489dc;
    }
    if (iVar3 != 0) goto LAB_00048aa0;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
    if (local_20 == 0) goto LAB_00048aa0;
    iVar1 = iVar1 + -1;
LAB_00048a10:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d348/*=params*/,*(undefined4 *)(DAT_0015d348/*=params*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("_handle_resault",1,2,2,1);
      uVar2 = 0x1c9d;
      goto LAB_00048a58;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto LAB_00048a10;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,&DAT_00155dec,&local_20,iVar3,"_handle_resault"), -1 < iVar3)) {
LAB_00048a90:
    uVar2 = FUN_00045720(local_20,local_1c);
    return uVar2;
  }
  uVar2 = 0x1ca1;
LAB_00048a58:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchPres._handle_resault",uVar2,0x6e,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


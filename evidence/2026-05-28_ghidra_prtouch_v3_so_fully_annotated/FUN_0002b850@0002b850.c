/* FUN_0002b850 @ 0002b850 */

undefined4 FUN_0002b850(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int local_20;
  int local_1c;
  
  iVar4 = *(int *)(param_2 + 8);
  local_20 = 0;
  local_1c = 0;
  iVar2 = param_2;
  if (param_3 == 0) {
    if (iVar4 == 2) {
      local_20 = *(int *)(param_2 + 0xc);
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_0002b9a8;
    }
LAB_0002b9c0:
    FUN_00026680("lambda3",1,2,2,*(undefined4 *)(param_2 + 8),iVar2);
    uVar3 = 0x733a;
    goto LAB_0002b970;
  }
  if (iVar4 == 1) {
LAB_0002b8f4:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar4 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_0002b8f4;
    }
    if (iVar4 != 0) goto LAB_0002b9c0;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar4 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d318/*=x*/,*(undefined4 *)(DAT_0015d318/*=x*/ + 0xc));
    if (local_20 == 0) goto LAB_0002b9c0;
    iVar1 = iVar1 + -1;
LAB_0002b928:
    local_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d580/*=y*/,*(undefined4 *)(DAT_0015d580/*=y*/ + 0xc));
    if (local_1c == 0) {
      FUN_00026680("lambda3",1,2,2,1);
      uVar3 = 0x7329;
      goto LAB_0002b970;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar4 == 1) goto LAB_0002b928;
  if ((iVar1 < 1) ||
     (iVar2 = FUN_0002b674(param_3,&DAT_001558b8,&local_20,iVar4,"lambda3"), -1 < iVar2)) {
LAB_0002b9a8:
    uVar3 = FUN_00028f14(param_1,local_20,local_1c);
    return uVar3;
  }
  uVar3 = 0x732d;
LAB_0002b970:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.__init__.lambda3",uVar3,0x369,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


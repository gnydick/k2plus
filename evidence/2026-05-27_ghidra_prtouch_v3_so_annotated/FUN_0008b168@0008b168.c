/* FUN_0008b168 @ 0008b168 */

undefined4 FUN_0008b168(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int local_20;
  int local_1c;
  
  iVar4 = *(int *)(param_2 + 8);
  local_20 = 0;
  local_1c = DAT_0015ccc8;
  if (param_3 == 0) {
    if (iVar4 == 1) {
LAB_0008b2c0:
      local_20 = *(int *)(param_2 + 0xc);
      goto LAB_0008b1d4;
    }
    if (iVar4 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_0008b2c0;
    }
LAB_0008b2cc:
    FUN_00026680("prec_get_zeor_z",0,1,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0xc3a8;
    goto LAB_0008b288;
  }
  if (iVar4 == 1) {
LAB_0008b1ec:
    local_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar4 == 2) {
      local_1c = *(int *)(param_2 + 0x10);
      goto LAB_0008b1ec;
    }
    if (iVar4 != 0) goto LAB_0008b2cc;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar4 == 0) {
    local_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314/*=self*/,*(undefined4 *)(DAT_0015d314/*=self*/ + 0xc));
    if (local_20 == 0) goto LAB_0008b2cc;
    iVar1 = iVar1 + -1;
LAB_0008b220:
    if (iVar1 < 1) goto LAB_0008b1d4;
    iVar3 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d6f8/*=max_try*/,*(undefined4 *)(DAT_0015d6f8/*=max_try*/ + 0xc));
    if (iVar3 != 0) {
      iVar1 = iVar1 + -1;
      local_1c = iVar3;
      goto LAB_0008b1cc;
    }
  }
  else {
    if (iVar4 == 1) goto LAB_0008b220;
LAB_0008b1cc:
    if (iVar1 < 1) goto LAB_0008b1d4;
  }
  iVar4 = FUN_0002b674(param_3,&DAT_00155e98,&local_20,iVar4,"prec_get_zeor_z");
  if (iVar4 < 0) {
    uVar2 = 0xc398;
LAB_0008b288:
    FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.prec_get_zeor_z",uVar2,0x528,
                 "klippy/extras/prtouch_v3_wrapper.py");
    return 0;
  }
LAB_0008b1d4:
  uVar2 = FUN_000854f8(local_20,local_1c);
  return uVar2;
}


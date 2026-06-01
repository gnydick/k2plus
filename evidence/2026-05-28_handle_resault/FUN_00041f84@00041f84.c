/* FUN_00041f84 @ 00041f84 (depth 2) */

undefined4 FUN_00041f84(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iStack_20;
  int iStack_1c;
  
  iVar3 = *(int *)(param_2 + 8);
  iStack_20 = 0;
  iStack_1c = 0;
  if (param_3 == 0) {
    if (iVar3 == 2) {
      iStack_20 = *(int *)(param_2 + 0xc);
      iStack_1c = *(int *)(param_2 + 0x10);
      goto code_r0x000420dc;
    }
code_r0x000420ec:
    FUN_00026680("_handle_resault",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0x49f1;
    goto code_r0x000420a4;
  }
  if (iVar3 == 1) {
code_r0x00042028:
    iStack_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      iStack_1c = *(int *)(param_2 + 0x10);
      goto code_r0x00042028;
    }
    if (iVar3 != 0) goto code_r0x000420ec;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    iStack_20 = _PyDict_GetItem_KnownHash(param_3,DAT_0015d314,*(undefined4 *)(DAT_0015d314 + 0xc));
    if (iStack_20 == 0) goto code_r0x000420ec;
    iVar1 = iVar1 + -1;
code_r0x0004205c:
    iStack_1c = _PyDict_GetItem_KnownHash(param_3,DAT_0015d348,*(undefined4 *)(DAT_0015d348 + 0xc));
    if (iStack_1c == 0) {
      FUN_00026680("_handle_resault",1,2,2,1);
      uVar2 = 0x49e0;
      goto code_r0x000420a4;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto code_r0x0004205c;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0002b674(param_3,0x155da8,&iStack_20,iVar3,"_handle_resault"), -1 < iVar3)) {
code_r0x000420dc:
    uVar2 = func_0x0003ac20(iStack_20,iStack_1c);
    return uVar2;
  }
  uVar2 = 0x49e4;
code_r0x000420a4:
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax._handle_resault",uVar2,0x1a9,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


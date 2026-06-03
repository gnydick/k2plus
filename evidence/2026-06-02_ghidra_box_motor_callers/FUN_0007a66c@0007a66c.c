/* FUN_0007a66c @ 0007a66c (depth 0) */

undefined4 FUN_0007a66c(undefined4 param_1,int param_2,int param_3)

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
      goto code_r0x0007a7c8;
    }
code_r0x0007a7d8:
    FUN_00039e48("communication_create_connect",1,2,2,*(undefined4 *)(param_2 + 8));
    uVar2 = 0xe7eb;
    goto code_r0x0007a790;
  }
  if (iVar3 == 1) {
code_r0x0007a714:
    iStack_20 = *(int *)(param_2 + 0xc);
  }
  else {
    if (iVar3 == 2) {
      iStack_1c = *(int *)(param_2 + 0x10);
      goto code_r0x0007a714;
    }
    if (iVar3 != 0) goto code_r0x0007a7d8;
  }
  iVar1 = PyDict_Size(param_3);
  if (iVar3 == 0) {
    iStack_20 = _PyDict_GetItem_KnownHash(param_3,DAT_001f7540,*(undefined4 *)(DAT_001f7540 + 0xc));
    if (iStack_20 == 0) goto code_r0x0007a7d8;
    iVar1 = iVar1 + -1;
code_r0x0007a748:
    iStack_1c = _PyDict_GetItem_KnownHash(param_3,DAT_001f7698,*(undefined4 *)(DAT_001f7698 + 0xc));
    if (iStack_1c == 0) {
      FUN_00039e48("communication_create_connect",1,2,2,1);
      uVar2 = 0xe7da;
      goto code_r0x0007a790;
    }
    iVar1 = iVar1 + -1;
  }
  else if (iVar3 == 1) goto code_r0x0007a748;
  if ((iVar1 < 1) ||
     (iVar3 = FUN_0003d22c(param_3,0x1ed590,0,&iStack_20,iVar3,"communication_create_connect"),
     -1 < iVar3)) {
code_r0x0007a7c8:
    uVar2 = func_0x0007a110(iStack_20,iStack_1c);
    return uVar2;
  }
  uVar2 = 0xe7de;
code_r0x0007a790:
  FUN_0003cfc4("extras.box_wrapper.BoxAction.communication_create_connect",uVar2,0x702,
               "klippy/extras/box_wrapper.py");
  return 0;
}


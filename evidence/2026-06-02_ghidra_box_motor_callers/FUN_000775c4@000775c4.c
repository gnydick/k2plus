/* FUN_000775c4 @ 000775c4 (depth 0) */

undefined4 FUN_000775c4(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  
  iStack_1c = DAT_001f7a98;
  iVar4 = *(int *)(param_2 + 8);
  iStack_28 = 0;
  iStack_24 = 0;
  iStack_20 = 0;
  if (param_3 == 0) {
    if (iVar4 != 3) {
      if (iVar4 != 4) goto code_r0x00077804;
      iStack_1c = *(int *)(param_2 + 0x18);
    }
    iStack_20 = *(int *)(param_2 + 0x14);
    iStack_24 = *(int *)(param_2 + 0x10);
    iStack_28 = *(int *)(param_2 + 0xc);
    goto code_r0x000777bc;
  }
  switch(iVar4) {
  case 0:
    goto code_r0x0007763c;
  case 1:
    goto code_r0x00077634;
  case 2:
    goto code_r0x0007762c;
  case 3:
    break;
  case 4:
    iStack_1c = *(int *)(param_2 + 0x18);
    break;
  default:
    goto code_r0x00077804;
  }
  iStack_20 = *(int *)(param_2 + 0x14);
code_r0x0007762c:
  iStack_24 = *(int *)(param_2 + 0x10);
code_r0x00077634:
  iStack_28 = *(int *)(param_2 + 0xc);
code_r0x0007763c:
  iVar1 = PyDict_Size(param_3);
  switch(iVar4) {
  case 0:
    iStack_28 = _PyDict_GetItem_KnownHash(param_3,DAT_001f7540,*(undefined4 *)(DAT_001f7540 + 0xc));
    if (iStack_28 == 0) {
code_r0x00077804:
      FUN_00039e48("communication_set_box_mode",0,3,4,*(undefined4 *)(param_2 + 8));
      uVar3 = 0xed81;
      goto code_r0x000776d8;
    }
    iVar1 = iVar1 + -1;
    break;
  case 1:
    break;
  case 2:
    goto code_r0x000776f8;
  case 3:
    goto code_r0x00077748;
  default:
    goto code_r0x000777b4;
  }
  iStack_24 = _PyDict_GetItem_KnownHash(param_3,DAT_001f7698,*(undefined4 *)(DAT_001f7698 + 0xc));
  if (iStack_24 == 0) {
    FUN_00039e48("communication_set_box_mode",0,3,4,1);
    uVar3 = 0xed5d;
  }
  else {
    iVar1 = iVar1 + -1;
code_r0x000776f8:
    iStack_20 = _PyDict_GetItem_KnownHash(param_3,DAT_001f7a8c,*(undefined4 *)(DAT_001f7a8c + 0xc));
    if (iStack_20 != 0) {
      iVar1 = iVar1 + -1;
code_r0x00077748:
      if (0 < iVar1) {
        iVar2 = _PyDict_GetItem_KnownHash(param_3,DAT_001f75ac,*(undefined4 *)(DAT_001f75ac + 0xc));
        if (iVar2 != 0) {
          iVar1 = iVar1 + -1;
          iStack_1c = iVar2;
code_r0x000777b4:
          if (iVar1 < 1) goto code_r0x000777bc;
        }
        iVar4 = FUN_0003d22c(param_3,&PTR_DAT_001ed524,0,&iStack_28,iVar4,
                             "communication_set_box_mode");
        if (iVar4 < 0) {
          uVar3 = 0xed6d;
          goto code_r0x000776d8;
        }
      }
code_r0x000777bc:
      uVar3 = FUN_00076ee4(iStack_28,iStack_24,iStack_20,iStack_1c);
      return uVar3;
    }
    FUN_00039e48("communication_set_box_mode",0,3,4,2);
    uVar3 = 0xed63;
  }
code_r0x000776d8:
  FUN_0003cfc4("extras.box_wrapper.BoxAction.communication_set_box_mode",uVar3,0x72e,
               "klippy/extras/box_wrapper.py");
  return 0;
}


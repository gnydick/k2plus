/* FUN_00079d34 @ 00079d34 (depth 0) */

undefined4 FUN_00079d34(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  undefined4 uVar4;
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  undefined *puStack_20;
  undefined *puStack_1c;
  
  iStack_34 = 0;
  iStack_28 = DAT_001f7410;
  iStack_30 = 0;
  iStack_2c = 0;
  iStack_24 = DAT_001f7420;
  puStack_20 = &_Py_TrueStruct;
  uVar4 = *(undefined4 *)(param_2 + 8);
  puStack_1c = &_Py_NoneStruct;
  if (param_3 == 0) {
    switch(uVar4) {
    case 3:
      goto code_r0x0007a05c;
    case 4:
      goto code_r0x0007a054;
    case 5:
      goto code_r0x0007a04c;
    case 6:
      break;
    case 7:
      puStack_1c = *(undefined **)(param_2 + 0x24);
      break;
    default:
      goto code_r0x0007a0a0;
    }
    puStack_20 = *(undefined **)(param_2 + 0x20);
code_r0x0007a04c:
    iStack_24 = *(int *)(param_2 + 0x1c);
code_r0x0007a054:
    iStack_28 = *(int *)(param_2 + 0x18);
code_r0x0007a05c:
    iStack_2c = *(int *)(param_2 + 0x14);
    iStack_30 = *(int *)(param_2 + 0x10);
    iStack_34 = *(int *)(param_2 + 0xc);
    goto code_r0x0007a074;
  }
  switch(uVar4) {
  case 0:
    goto code_r0x00079df8;
  case 1:
    goto code_r0x00079df0;
  case 2:
    goto code_r0x00079de8;
  case 3:
    goto code_r0x00079de0;
  case 4:
    goto code_r0x00079dd8;
  case 5:
    goto code_r0x00079dd0;
  case 6:
    break;
  case 7:
    puStack_1c = *(undefined **)(param_2 + 0x24);
    break;
  default:
    goto code_r0x0007a0a0;
  }
  puStack_20 = *(undefined **)(param_2 + 0x20);
code_r0x00079dd0:
  iStack_24 = *(int *)(param_2 + 0x1c);
code_r0x00079dd8:
  iStack_28 = *(int *)(param_2 + 0x18);
code_r0x00079de0:
  iStack_2c = *(int *)(param_2 + 0x14);
code_r0x00079de8:
  iStack_30 = *(int *)(param_2 + 0x10);
code_r0x00079df0:
  iStack_34 = *(int *)(param_2 + 0xc);
code_r0x00079df8:
  iVar1 = PyDict_Size(param_3);
  switch(uVar4) {
  case 0:
    iStack_34 = _PyDict_GetItem_KnownHash(param_3,DAT_001f7540,*(undefined4 *)(DAT_001f7540 + 0xc));
    if (iStack_34 == 0) {
code_r0x0007a0a0:
      FUN_00039e48("communication_extrude_process",0,3,7,*(undefined4 *)(param_2 + 8));
      uVar4 = 0xe908;
      goto code_r0x00079ea0;
    }
    iVar1 = iVar1 + -1;
    break;
  case 1:
    break;
  case 2:
    goto code_r0x00079ec0;
  case 3:
    goto code_r0x00079f10;
  case 4:
    goto code_r0x00079f40;
  case 5:
    goto code_r0x00079f70;
  case 6:
    goto code_r0x00079fa0;
  default:
    goto code_r0x00079fd0;
  }
  iStack_30 = _PyDict_GetItem_KnownHash(param_3,DAT_001f7698,*(undefined4 *)(DAT_001f7698 + 0xc));
  if (iStack_30 == 0) {
    FUN_00039e48("communication_extrude_process",0,3,7,1);
    uVar4 = 0xe8c9;
  }
  else {
    iVar1 = iVar1 + -1;
code_r0x00079ec0:
    iStack_2c = _PyDict_GetItem_KnownHash(param_3,DAT_001f75ac,*(undefined4 *)(DAT_001f75ac + 0xc));
    if (iStack_2c != 0) {
      iVar1 = iVar1 + -1;
code_r0x00079f10:
      if (0 < iVar1) {
        iVar2 = _PyDict_GetItem_KnownHash(param_3,DAT_001f7a50,*(undefined4 *)(DAT_001f7a50 + 0xc));
        if (iVar2 != 0) {
          iVar1 = iVar1 + -1;
          iStack_28 = iVar2;
code_r0x00079f40:
          if (iVar1 < 1) goto code_r0x0007a074;
        }
        iVar2 = _PyDict_GetItem_KnownHash(param_3,DAT_001f7a4c,*(undefined4 *)(DAT_001f7a4c + 0xc));
        if (iVar2 != 0) {
          iVar1 = iVar1 + -1;
          iStack_24 = iVar2;
code_r0x00079f70:
          if (iVar1 < 1) goto code_r0x0007a074;
        }
        puVar3 = (undefined *)
                 _PyDict_GetItem_KnownHash(param_3,DAT_001f7a00,*(undefined4 *)(DAT_001f7a00 + 0xc))
        ;
        if (puVar3 != (undefined *)0x0) {
          iVar1 = iVar1 + -1;
          puStack_20 = puVar3;
code_r0x00079fa0:
          if (iVar1 < 1) goto code_r0x0007a074;
        }
        puVar3 = (undefined *)
                 _PyDict_GetItem_KnownHash(param_3,DAT_001f7870,*(undefined4 *)(DAT_001f7870 + 0xc))
        ;
        if (puVar3 != (undefined *)0x0) {
          iVar1 = iVar1 + -1;
          puStack_1c = puVar3;
code_r0x00079fd0:
          if (iVar1 < 1) goto code_r0x0007a074;
        }
        iVar1 = FUN_0003d22c(param_3,&PTR_DAT_001ed570,0,&iStack_34,uVar4,
                             "communication_extrude_process");
        if (iVar1 < 0) {
          uVar4 = 0xe8eb;
          goto code_r0x00079ea0;
        }
      }
code_r0x0007a074:
      uVar4 = func_0x00079030(iStack_34,iStack_30,iStack_2c,iStack_28,iStack_24,puStack_20,
                              puStack_1c);
      return uVar4;
    }
    FUN_00039e48("communication_extrude_process",0,3,7,2);
    uVar4 = 0xe8cf;
  }
code_r0x00079ea0:
  FUN_0003cfc4("extras.box_wrapper.BoxAction.communication_extrude_process",uVar4,0x709,
               "klippy/extras/box_wrapper.py");
  return 0;
}


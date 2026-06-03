/* FUN_00093a70 @ 00093a70 (depth 0) */

undefined4 FUN_00093a70(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined *puVar2;
  undefined4 uVar3;
  int iVar4;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  undefined *puStack_1c;
  
  iStack_28 = 0;
  iStack_24 = 0;
  iStack_20 = 0;
  iVar4 = *(int *)(param_2 + 8);
  puStack_1c = &_Py_TrueStruct;
  if (param_3 == 0) {
    if (iVar4 != 3) {
      if (iVar4 != 4) goto code_r0x00093cb8;
      puStack_1c = *(undefined **)(param_2 + 0x18);
    }
    iStack_20 = *(int *)(param_2 + 0x14);
    iStack_24 = *(int *)(param_2 + 0x10);
    iStack_28 = *(int *)(param_2 + 0xc);
    goto code_r0x00093c70;
  }
  switch(iVar4) {
  case 0:
    goto code_r0x00093aec;
  case 1:
    goto code_r0x00093ae4;
  case 2:
    goto code_r0x00093adc;
  case 3:
    break;
  case 4:
    puStack_1c = *(undefined **)(param_2 + 0x18);
    break;
  default:
    goto code_r0x00093cb8;
  }
  iStack_20 = *(int *)(param_2 + 0x14);
code_r0x00093adc:
  iStack_24 = *(int *)(param_2 + 0x10);
code_r0x00093ae4:
  iStack_28 = *(int *)(param_2 + 0xc);
code_r0x00093aec:
  iVar1 = PyDict_Size(param_3);
  switch(iVar4) {
  case 0:
    iStack_28 = _PyDict_GetItem_KnownHash(param_3,DAT_001f7540,*(undefined4 *)(DAT_001f7540 + 0xc));
    if (iStack_28 == 0) {
code_r0x00093cb8:
      FUN_00039e48("check_speed_and_extrude",0,3,4,*(undefined4 *)(param_2 + 8));
      uVar3 = 0x7c00;
      goto code_r0x00093b88;
    }
    iVar1 = iVar1 + -1;
    break;
  case 1:
    break;
  case 2:
    goto code_r0x00093ba8;
  case 3:
    goto code_r0x00093bf8;
  default:
    goto code_r0x00093c68;
  }
  iStack_24 = _PyDict_GetItem_KnownHash(param_3,DAT_001f7870,*(undefined4 *)(DAT_001f7870 + 0xc));
  if (iStack_24 == 0) {
    FUN_00039e48("check_speed_and_extrude",0,3,4,1);
    uVar3 = 0x7bdc;
  }
  else {
    iVar1 = iVar1 + -1;
code_r0x00093ba8:
    iStack_20 = _PyDict_GetItem_KnownHash(param_3,DAT_001f7788,*(undefined4 *)(DAT_001f7788 + 0xc));
    if (iStack_20 != 0) {
      iVar1 = iVar1 + -1;
code_r0x00093bf8:
      if (0 < iVar1) {
        puVar2 = (undefined *)
                 _PyDict_GetItem_KnownHash(param_3,DAT_001f7874,*(undefined4 *)(DAT_001f7874 + 0xc))
        ;
        if (puVar2 != (undefined *)0x0) {
          iVar1 = iVar1 + -1;
          puStack_1c = puVar2;
code_r0x00093c68:
          if (iVar1 < 1) goto code_r0x00093c70;
        }
        iVar4 = FUN_0003d22c(param_3,&PTR_DAT_001ed638,0,&iStack_28,iVar4,"check_speed_and_extrude")
        ;
        if (iVar4 < 0) {
          uVar3 = 0x7bec;
          goto code_r0x00093b88;
        }
      }
code_r0x00093c70:
      uVar3 = func_0x0009328c(iStack_28,iStack_24,iStack_20,puStack_1c);
      return uVar3;
    }
    FUN_00039e48("check_speed_and_extrude",0,3,4,2);
    uVar3 = 0x7be2;
  }
code_r0x00093b88:
  FUN_0003cfc4("extras.box_wrapper.BoxAction.check_speed_and_extrude",uVar3,0x402,
               "klippy/extras/box_wrapper.py");
  return 0;
}


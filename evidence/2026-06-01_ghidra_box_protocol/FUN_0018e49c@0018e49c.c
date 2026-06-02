/* FUN_0018e49c @ 0018e49c (depth 2) */

undefined4 FUN_0018e49c(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  undefined4 uVar4;
  int local_34;
  int iStack_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  undefined *local_1c;
  
  local_34 = 0;
  iStack_30 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = DAT_001f7a0c;
  local_20 = DAT_001f7974;
  local_1c = &_Py_TrueStruct;
  uVar4 = *(undefined4 *)(param_2 + 8);
  if (param_3 == 0) {
    switch(uVar4) {
    case 4:
      goto LAB_0018e7c4;
    case 5:
      goto LAB_0018e7bc;
    case 6:
      break;
    case 7:
      local_1c = *(undefined **)(param_2 + 0x24);
      break;
    default:
      goto switchD_0018e4f0_default;
    }
    local_20 = *(int *)(param_2 + 0x20);
LAB_0018e7bc:
    local_24 = *(int *)(param_2 + 0x1c);
LAB_0018e7c4:
    local_28 = *(int *)(param_2 + 0x18);
    local_2c = *(int *)(param_2 + 0x14);
    iStack_30 = *(int *)(param_2 + 0x10);
    local_34 = *(int *)(param_2 + 0xc);
    goto LAB_0018e7e4;
  }
  switch(uVar4) {
  case 0:
    goto LAB_0018e550;
  case 1:
    goto LAB_0018e548;
  case 2:
    goto LAB_0018e540;
  case 3:
    goto LAB_0018e538;
  case 4:
    goto LAB_0018e530;
  case 5:
    goto LAB_0018e528;
  case 6:
    break;
  case 7:
    local_1c = *(undefined **)(param_2 + 0x24);
    break;
  default:
    goto switchD_0018e4f0_default;
  }
  local_20 = *(int *)(param_2 + 0x20);
LAB_0018e528:
  local_24 = *(int *)(param_2 + 0x1c);
LAB_0018e530:
  local_28 = *(int *)(param_2 + 0x18);
LAB_0018e538:
  local_2c = *(int *)(param_2 + 0x14);
LAB_0018e540:
  iStack_30 = *(int *)(param_2 + 0x10);
LAB_0018e548:
  local_34 = *(int *)(param_2 + 0xc);
LAB_0018e550:
  iVar1 = PyDict_Size(param_3);
  switch(uVar4) {
  case 0:
    local_34 = _PyDict_GetItem_KnownHash(param_3,DAT_001f7540,*(undefined4 *)(DAT_001f7540 + 0xc));
    if (local_34 == 0) {
switchD_0018e4f0_default:
      FUN_00039e48("send_data",0,4,7,*(undefined4 *)(param_2 + 8));
      uVar4 = 0xce93;
      goto LAB_0018e5f8;
    }
    iVar1 = iVar1 + -1;
    break;
  case 1:
    break;
  case 2:
    goto LAB_0018e618;
  case 3:
    goto LAB_0018e668;
  case 4:
    goto LAB_0018e6b8;
  case 5:
    goto LAB_0018e6e8;
  case 6:
    goto LAB_0018e718;
  default:
    goto switchD_0018e560_default;
  }
  iStack_30 = _PyDict_GetItem_KnownHash(param_3,DAT_001f7698,*(undefined4 *)(DAT_001f7698 + 0xc));
  if (iStack_30 == 0) {
    FUN_00039e48("send_data",0,4,7,1);
    uVar4 = 0xce55;
  }
  else {
    iVar1 = iVar1 + -1;
LAB_0018e618:
    local_2c = _PyDict_GetItem_KnownHash(param_3,DAT_001f763c,*(undefined4 *)(DAT_001f763c + 0xc));
    if (local_2c == 0) {
      FUN_00039e48("send_data",0,4,7,2);
      uVar4 = 0xce5b;
    }
    else {
      iVar1 = iVar1 + -1;
LAB_0018e668:
      local_28 = _PyDict_GetItem_KnownHash(param_3,DAT_001f7968,*(undefined4 *)(DAT_001f7968 + 0xc))
      ;
      if (local_28 != 0) {
        iVar1 = iVar1 + -1;
LAB_0018e6b8:
        if (0 < iVar1) {
          iVar2 = _PyDict_GetItem_KnownHash
                            (param_3,DAT_001f77f0,*(undefined4 *)(DAT_001f77f0 + 0xc));
          if (iVar2 != 0) {
            iVar1 = iVar1 + -1;
            local_24 = iVar2;
LAB_0018e6e8:
            if (iVar1 < 1) goto LAB_0018e7e4;
          }
          iVar2 = _PyDict_GetItem_KnownHash
                            (param_3,DAT_001f7570,*(undefined4 *)(DAT_001f7570 + 0xc));
          if (iVar2 != 0) {
            iVar1 = iVar1 + -1;
            local_20 = iVar2;
LAB_0018e718:
            if (iVar1 < 1) goto LAB_0018e7e4;
          }
          puVar3 = (undefined *)
                   _PyDict_GetItem_KnownHash
                             (param_3,DAT_001f7a00,*(undefined4 *)(DAT_001f7a00 + 0xc));
          if (puVar3 != (undefined *)0x0) {
            iVar1 = iVar1 + -1;
            local_1c = puVar3;
switchD_0018e560_default:
            if (iVar1 < 1) goto LAB_0018e7e4;
          }
          iVar1 = FUN_0003d22c(param_3,&PTR_DAT_001edba4,0,&local_34,uVar4,"send_data");
          if (iVar1 < 0) {
            uVar4 = 0xce77;
            goto LAB_0018e5f8;
          }
        }
LAB_0018e7e4:
        uVar4 = FUN_0017dcd4(local_34,iStack_30,local_2c,local_28,local_24,local_20,local_1c);
        return uVar4;
      }
      FUN_00039e48("send_data",0,4,7,3);
      uVar4 = 0xce61;
    }
  }
LAB_0018e5f8:
  FUN_0003cfc4("extras.box_wrapper.BoxAction.send_data",uVar4,0x625,"klippy/extras/box_wrapper.py");
  return 0;
}


/* FUN_000737b4 @ 000737b4 (depth 0) */

undefined4 FUN_000737b4(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  
  iVar3 = *(int *)(param_2 + 8);
  iStack_28 = 0;
  iStack_24 = 0;
  iStack_20 = 0;
  iStack_1c = 0;
  if (param_3 == 0) {
    if (iVar3 != 4) goto code_r0x000739f0;
    iStack_28 = *(int *)(param_2 + 0xc);
    iStack_24 = *(int *)(param_2 + 0x10);
    iStack_20 = *(int *)(param_2 + 0x14);
    iStack_1c = *(int *)(param_2 + 0x18);
code_r0x000739dc:
    uVar2 = FUN_00073158(iStack_28,iStack_24,iStack_20,iStack_1c);
  }
  else {
    switch(iVar3) {
    case 0:
      goto code_r0x00073818;
    case 1:
      goto code_r0x00073810;
    case 2:
      goto code_r0x00073808;
    case 3:
      break;
    case 4:
      iStack_1c = *(int *)(param_2 + 0x18);
      break;
    default:
      goto code_r0x000739f0;
    }
    iStack_20 = *(int *)(param_2 + 0x14);
code_r0x00073808:
    iStack_24 = *(int *)(param_2 + 0x10);
code_r0x00073810:
    iStack_28 = *(int *)(param_2 + 0xc);
code_r0x00073818:
    iVar1 = PyDict_Size(param_3);
    switch(iVar3) {
    case 0:
      iStack_28 = _PyDict_GetItem_KnownHash
                            (param_3,DAT_001f7540,*(undefined4 *)(DAT_001f7540 + 0xc));
      if (iStack_28 != 0) {
        iVar1 = iVar1 + -1;
        goto code_r0x00073868;
      }
code_r0x000739f0:
      FUN_00039e48("communication_extrude2_process",1,4,4,*(undefined4 *)(param_2 + 8));
      uVar2 = 0xf719;
      break;
    case 1:
code_r0x00073868:
      iStack_24 = _PyDict_GetItem_KnownHash
                            (param_3,DAT_001f7698,*(undefined4 *)(DAT_001f7698 + 0xc));
      if (iStack_24 != 0) {
        iVar1 = iVar1 + -1;
        goto code_r0x000738d0;
      }
      FUN_00039e48("communication_extrude2_process",1,4,4,1);
      uVar2 = 0xf6f8;
      break;
    case 2:
code_r0x000738d0:
      iStack_20 = _PyDict_GetItem_KnownHash
                            (param_3,DAT_001f75ac,*(undefined4 *)(DAT_001f75ac + 0xc));
      if (iStack_20 != 0) {
        iVar1 = iVar1 + -1;
        goto code_r0x00073920;
      }
      FUN_00039e48("communication_extrude2_process",1,4,4,2);
      uVar2 = 0xf6fe;
      break;
    case 3:
code_r0x00073920:
      iStack_1c = _PyDict_GetItem_KnownHash
                            (param_3,DAT_001f7a50,*(undefined4 *)(DAT_001f7a50 + 0xc));
      if (iStack_1c != 0) {
        iVar1 = iVar1 + -1;
        goto code_r0x00073970;
      }
      FUN_00039e48("communication_extrude2_process",1,4,4,3);
      uVar2 = 0xf704;
      break;
    default:
code_r0x00073970:
      if ((iVar1 < 1) ||
         (iVar3 = FUN_0003d22c(param_3,&PTR_DAT_001ed4ac,0,&iStack_28,iVar3,
                               "communication_extrude2_process"), -1 < iVar3))
      goto code_r0x000739dc;
      uVar2 = 0xf708;
    }
    FUN_0003cfc4("extras.box_wrapper.BoxAction.communication_extrude2_process",uVar2,0x772,
                 "klippy/extras/box_wrapper.py");
    uVar2 = 0;
  }
  return uVar2;
}


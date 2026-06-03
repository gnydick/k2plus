/* FUN_00074044 @ 00074044 (depth 0) */

undefined4 FUN_00074044(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  
  iVar3 = *(int *)(param_2 + 8);
  iStack_24 = 0;
  iStack_20 = 0;
  iStack_1c = 0;
  if (param_3 == 0) {
    if (iVar3 != 3) goto code_r0x0007421c;
    iStack_24 = *(int *)(param_2 + 0xc);
    iStack_20 = *(int *)(param_2 + 0x10);
    iStack_1c = *(int *)(param_2 + 0x14);
code_r0x00074208:
    uVar2 = func_0x00073a48(iStack_24,iStack_20,iStack_1c);
  }
  else {
    switch(iVar3) {
    case 0:
      goto code_r0x000740a0;
    case 1:
      goto code_r0x00074098;
    case 2:
      break;
    case 3:
      iStack_1c = *(int *)(param_2 + 0x14);
      break;
    default:
      goto code_r0x0007421c;
    }
    iStack_20 = *(int *)(param_2 + 0x10);
code_r0x00074098:
    iStack_24 = *(int *)(param_2 + 0xc);
code_r0x000740a0:
    iVar1 = PyDict_Size(param_3);
    if (iVar3 == 1) {
code_r0x000740ec:
      iStack_20 = _PyDict_GetItem_KnownHash
                            (param_3,DAT_001f7698,*(undefined4 *)(DAT_001f7698 + 0xc));
      if (iStack_20 == 0) {
        FUN_00039e48("communication_tighten_up_enable",1,3,3,1);
        uVar2 = 0xf601;
      }
      else {
        iVar1 = iVar1 + -1;
code_r0x00074154:
        iStack_1c = _PyDict_GetItem_KnownHash
                              (param_3,DAT_001f73e8,*(undefined4 *)(DAT_001f73e8 + 0xc));
        if (iStack_1c != 0) {
          iVar1 = iVar1 + -1;
          goto code_r0x000741a4;
        }
        FUN_00039e48("communication_tighten_up_enable",1,3,3,2);
        uVar2 = 0xf607;
      }
    }
    else {
      if (iVar3 == 2) goto code_r0x00074154;
      if (iVar3 == 0) {
        iStack_24 = _PyDict_GetItem_KnownHash
                              (param_3,DAT_001f7540,*(undefined4 *)(DAT_001f7540 + 0xc));
        if (iStack_24 != 0) {
          iVar1 = iVar1 + -1;
          goto code_r0x000740ec;
        }
code_r0x0007421c:
        FUN_00039e48("communication_tighten_up_enable",1,3,3,*(undefined4 *)(param_2 + 8));
        uVar2 = 0xf61a;
        goto code_r0x00074134;
      }
code_r0x000741a4:
      if ((iVar1 < 1) ||
         (iVar3 = FUN_0003d22c(param_3,&PTR_DAT_001ed4c0,0,&iStack_24,iVar3,
                               "communication_tighten_up_enable"), -1 < iVar3))
      goto code_r0x00074208;
      uVar2 = 0xf60b;
    }
code_r0x00074134:
    FUN_0003cfc4("extras.box_wrapper.BoxAction.communication_tighten_up_enable",uVar2,0x76c,
                 "klippy/extras/box_wrapper.py");
    uVar2 = 0;
  }
  return uVar2;
}


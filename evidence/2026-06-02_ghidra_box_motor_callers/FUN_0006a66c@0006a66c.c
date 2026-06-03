/* FUN_0006a66c @ 0006a66c (depth 0) */

undefined4 FUN_0006a66c(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int unaff_r5;
  int iVar5;
  undefined4 uVar6;
  int unaff_r9;
  undefined4 uVar7;
  undefined4 in_stack_00000004;
  
  FUN_0003ba90();
  FUN_0003ba90();
  FUN_0003a434();
  iVar1 = FUN_0004b2c8();
  FUN_0003af90();
  if (iVar1 == 0) {
    uVar6 = 0x1491c;
    uVar7 = 0xa5f;
    iVar1 = 0;
  }
  else {
    FUN_0003a434();
    FUN_0003a434(iVar1);
    unaff_r5 = FUN_0003a2b4();
    if (unaff_r5 == 0) {
      uVar6 = 0x14928;
      iVar1 = 0;
    }
    else {
      iVar1 = FUN_0003a2b4(unaff_r5,DAT_001f8f48);
      if (iVar1 == 0) {
        uVar6 = 0x1492a;
      }
      else {
        FUN_0003a434(unaff_r5);
        iVar2 = FUN_0003b514(*(undefined4 *)(iVar1 + 4),in_stack_00000004);
        if ((iVar2 == 0) || (iVar2 = *(int *)(iVar1 + 0xc), iVar2 == 0)) {
          iVar2 = 0;
          iVar3 = FUN_0004b3f4(iVar1,DAT_001f8f4c);
        }
        else {
          iVar5 = *(int *)(iVar1 + 8);
          FUN_0003ba90(iVar2);
          FUN_0003ba90(iVar5);
          FUN_0003a434(iVar1);
          iVar3 = FUN_0004b2c8(iVar5,iVar2,DAT_001f8f4c);
          iVar1 = iVar5;
        }
        FUN_0003af90(iVar2);
        if (iVar3 != 0) {
          FUN_0003a434(iVar1);
          FUN_0003a434(iVar3);
          uVar4 = *(undefined4 *)(unaff_r9 + 0x28c);
          FUN_0003ba90(uVar4);
          goto code_r0x0006a77c;
        }
        uVar6 = 0x14939;
        unaff_r5 = 0;
      }
    }
    uVar7 = 0xa60;
  }
  uVar4 = 0;
  FUN_0003af90(iVar1);
  FUN_0003af90(unaff_r5);
  FUN_0003af90(0);
  FUN_0003af90(0);
  FUN_0003cfc4("extras.box_wrapper.BoxAction.set_temp",uVar6,uVar7,"klippy/extras/box_wrapper.py");
code_r0x0006a77c:
  FUN_0003af90();
  return uVar4;
}


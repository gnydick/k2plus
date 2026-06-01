/* FUN_00044eb8 @ 00044eb8 */

int FUN_00044eb8(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  undefined *local_30;
  
  iVar7 = *(int *)(param_1 + 0x34);
  FUN_00027104(0);
  iVar1 = FUN_00026a6c(param_3);
  if (iVar1 < 0) {
    iVar6 = 0;
    uVar8 = 0x2ccf;
    local_30 = (undefined *)0x0;
    iVar5 = 0;
    iVar4 = 0;
    iVar7 = 0;
    iVar3 = 0;
    iVar2 = 0;
    iVar1 = 0;
    goto LAB_00044f3c;
  }
  if (iVar1 == 0) {
    FUN_00027a8c(DAT_0015e180/*=[CFG=0x%02X MIN=%.0f MAX=%.0f DIF=%.0f AVG=%.0f] */);
    local_30 = DAT_0015e180/*=[CFG=0x%02X MIN=%.0f MAX=%.0f DIF=%.0f AVG=%.0f] */;
  }
  else {
    FUN_00027a8c(DAT_0015e17c/*=[CFG=0x%02X MIN=%.4f MAX=%.4f DIF=%.4f AVG=%.4f] */);
    local_30 = DAT_0015e17c/*=[CFG=0x%02X MIN=%.4f MAX=%.4f DIF=%.4f AVG=%.4f] */;
  }
  iVar1 = *(int *)(iVar7 + 8);
  if (iVar1 == 0) {
    uVar8 = 0x2cd7;
    FUN_00026728(&DAT_00141cf8);
    iVar1 = 0;
    iVar7 = 0;
    iVar6 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar3 = 0;
    iVar2 = 0;
    goto LAB_00044f3c;
  }
  iVar1 = FUN_00026ad8(iVar1,DAT_0015e184/*=cfg_regs*/);
  if (iVar1 == 0) {
    uVar8 = 0x2cd8;
    iVar7 = 0;
    iVar6 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar3 = 0;
    iVar2 = 0;
    goto LAB_00044f3c;
  }
  iVar2 = FUN_00030290(DAT_0015cc1c,param_2);
  if (iVar2 == 0) {
    uVar8 = 0x2cda;
    iVar7 = 0;
    iVar6 = 0;
    iVar4 = 0;
    iVar5 = 0;
    iVar3 = 0;
    goto LAB_00044f3c;
  }
  iVar3 = FUN_00030290(DAT_0015cc14,param_2);
  if (iVar3 == 0) {
    uVar8 = 0x2cdc;
    iVar7 = 0;
    iVar6 = 0;
    iVar4 = 0;
    iVar5 = 0;
    goto LAB_00044f3c;
  }
  iVar7 = FUN_00030290(DAT_0015cc14,param_2);
  if (iVar7 == 0) {
    uVar8 = 0x2cde;
    iVar6 = 0;
    iVar4 = 0;
    iVar5 = 0;
    goto LAB_00044f3c;
  }
  iVar4 = FUN_00030290(DAT_0015cc1c,param_2);
  if (iVar4 == 0) {
    uVar8 = 0x2ce0;
    iVar6 = 0;
    iVar5 = 0;
    goto LAB_00044f3c;
  }
  iVar5 = PyNumber_Subtract(iVar7,iVar4);
  if (iVar5 == 0) {
    uVar8 = 0x2ce2;
    iVar6 = 0;
    goto LAB_00044f3c;
  }
  FUN_00026bb0(iVar7);
  FUN_00026bb0(iVar4);
  iVar4 = FUN_00030290(DAT_0015cc24,param_2);
  if (iVar4 == 0) {
    uVar8 = 0x2ce6;
    iVar7 = 0;
    iVar6 = 0;
    goto LAB_00044f3c;
  }
  iVar7 = PyObject_Size(param_2);
  if (iVar7 == -1) {
    iVar6 = 0;
    uVar8 = 0x2ce8;
    iVar7 = 0;
    goto LAB_00044f3c;
  }
  iVar7 = PyLong_FromSsize_t();
  if (iVar7 == 0) {
    iVar6 = 0;
    uVar8 = 0x2ce9;
    goto LAB_00044f3c;
  }
  iVar6 = PyNumber_TrueDivide(iVar4,iVar7);
  if (iVar6 == 0) {
    uVar8 = 0x2ceb;
    goto LAB_00044f3c;
  }
  FUN_00026bb0(iVar4);
  FUN_00026bb0(iVar7);
  iVar7 = PyTuple_New(5);
  if (iVar7 == 0) {
    uVar8 = 0x2cef;
    iVar4 = 0;
    goto LAB_00044f3c;
  }
  *(int *)(iVar7 + 0xc) = iVar1;
  *(int *)(iVar7 + 0x10) = iVar2;
  *(int *)(iVar7 + 0x14) = iVar3;
  *(int *)(iVar7 + 0x18) = iVar5;
  *(int *)(iVar7 + 0x1c) = iVar6;
  if (local_30 == &_Py_NoneStruct) {
LAB_00045150:
    iVar1 = PyNumber_Remainder(local_30,iVar7);
  }
  else {
    iVar6 = *(int *)(iVar7 + 4);
    iVar1 = FUN_00029378(*(undefined4 *)(iVar6 + 0x54),0x10000000);
    if ((iVar1 != 0) && (iVar1 = FUN_00027688(iVar6,&PyUnicode_Type), iVar1 == 0))
    goto LAB_00045150;
    iVar1 = PyUnicode_Format(local_30,iVar7);
  }
  if (iVar1 != 0) {
    FUN_00026bb0(local_30);
    FUN_00026bb0(iVar7);
    return iVar1;
  }
  uVar8 = 0x2d00;
  iVar1 = 0;
  iVar6 = 0;
  iVar4 = 0;
  iVar5 = 0;
  iVar3 = 0;
  iVar2 = 0;
LAB_00044f3c:
  FUN_00027104(local_30);
  FUN_00027104(iVar1);
  FUN_00027104(iVar2);
  FUN_00027104(iVar3);
  FUN_00027104(iVar7);
  FUN_00027104(iVar4);
  FUN_00027104(iVar5);
  FUN_00027104(iVar6);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchPres.cmd_READ_PRES.lambda1",uVar8,0xd8,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


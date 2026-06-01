/* FUN_0002d4a8 @ 0002d4a8 */

int FUN_0002d4a8(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  undefined4 extraout_r2;
  undefined4 extraout_r2_00;
  
  if (param_1 != 0) {
    *(undefined4 *)(param_1 + 8) = param_2;
    *(undefined4 *)(param_1 + 0x48) = 0;
    *(undefined4 *)(param_1 + 0x14) = 0;
    *(int *)(param_1 + 0xc) = param_1;
    FUN_00027a9c(param_4);
    *(undefined4 *)(param_1 + 0x34) = param_4;
    FUN_00027a9c(param_5);
    *(undefined4 *)(param_1 + 0x10) = param_5;
    *(undefined4 *)(param_1 + 0x1c) = 0;
    *(undefined4 *)(param_1 + 0x20) = 0;
    FUN_00027a8c/*=Py_INCREF*/(extraout_r2);
    *(undefined4 *)(param_1 + 0x24) = extraout_r2_00;
    *(undefined4 *)(param_1 + 0x28) = 0;
    *(undefined4 *)(param_1 + 0x38) = 0;
    *(undefined4 *)(param_1 + 0x2c) = param_6;
    FUN_00027a8c/*=Py_INCREF*/(param_6);
    FUN_00027a9c(param_7);
    *(undefined4 *)(param_1 + 0x30) = param_7;
    *(undefined4 *)(param_1 + 0x40) = 0;
    *(undefined4 *)(param_1 + 0x44) = 0;
    *(undefined4 *)(param_1 + 0x3c) = 0;
    *(undefined4 *)(param_1 + 0x4c) = 0;
    *(undefined4 *)(param_1 + 0x50) = 0;
    *(undefined4 *)(param_1 + 0x54) = 0;
    *(undefined4 *)(param_1 + 0x58) = 0;
  }
  return param_1;
}


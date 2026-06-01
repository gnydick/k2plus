/* FUN_0002c9a0 @ 0002c9a0 */

int FUN_0002c9a0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined4 param_5)

{
  undefined4 extraout_r2;
  undefined4 extraout_r2_00;
  
  *(undefined4 *)(param_1 + 0xc) = param_2;
  *(code **)(param_1 + 8) = FUN_00028cec;
  FUN_00027a9c(param_2);
  *(undefined1 *)(param_1 + 0x40) = 0;
  *(undefined4 *)(param_1 + 0x3c) = 0;
  *(undefined4 *)(param_1 + 0x24) = 0;
  *(undefined4 *)(param_1 + 0x28) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined4 *)(param_1 + 0x18) = 0;
  *(undefined4 *)(param_1 + 0x1c) = 0;
  *(undefined4 *)(param_1 + 0x20) = 0;
  FUN_00027a9c(param_4);
  *(undefined4 *)(param_1 + 0x30) = param_4;
  FUN_00027a9c(extraout_r2);
  *(undefined4 *)(param_1 + 0x2c) = extraout_r2_00;
  FUN_00027a9c(param_5);
  *(undefined4 *)(param_1 + 0x34) = param_5;
  FUN_00027a9c(0);
  *(undefined4 *)(param_1 + 0x38) = 0;
  PyObject_GC_Track(param_1);
  return param_1;
}


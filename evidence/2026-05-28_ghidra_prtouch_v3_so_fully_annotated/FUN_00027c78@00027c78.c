/* FUN_00027c78 @ 00027c78 */

void FUN_00027c78(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x4c) = param_2;
  FUN_00027a8c/*=Py_INCREF*/(param_2);
  return;
}


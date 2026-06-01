/* FUN_00027110 @ 00027110 */

void FUN_00027110(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  uVar3 = *(undefined4 *)(param_1 + 0x34);
  uVar2 = *(undefined4 *)(param_1 + 0x38);
  uVar1 = *(undefined4 *)(param_1 + 0x3c);
  *(undefined4 *)(param_1 + 0x34) = param_2;
  *(undefined4 *)(param_1 + 0x38) = param_3;
  *(undefined4 *)(param_1 + 0x3c) = param_4;
  FUN_00027104/*=Py_XDECREF*/(uVar3);
  FUN_00027104/*=Py_XDECREF*/(uVar2);
  FUN_00027104/*=Py_XDECREF*/(uVar1);
  return;
}


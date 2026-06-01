/* FUN_0002a784 @ 0002a784 */

void FUN_0002a784(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  uVar3 = *param_1;
  uVar2 = param_1[1];
  uVar1 = param_1[2];
  *param_1 = param_2;
  param_1[1] = param_3;
  param_1[2] = param_4;
  FUN_00027104/*=Py_XDECREF*/(uVar3);
  FUN_00027104/*=Py_XDECREF*/(uVar2);
  FUN_00027104/*=Py_XDECREF*/(uVar1);
  return;
}


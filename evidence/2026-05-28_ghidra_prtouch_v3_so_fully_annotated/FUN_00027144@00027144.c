/* FUN_00027144 @ 00027144 */

void FUN_00027144(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  uVar1 = *param_1;
  uVar3 = param_1[1];
  uVar2 = param_1[2];
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  FUN_00027104/*=Py_XDECREF*/(uVar1);
  FUN_00027104/*=Py_XDECREF*/(uVar3);
  FUN_00027104/*=Py_XDECREF*/(uVar2);
  return;
}


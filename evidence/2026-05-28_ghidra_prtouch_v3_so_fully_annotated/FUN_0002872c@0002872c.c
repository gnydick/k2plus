/* FUN_0002872c @ 0002872c */

undefined4 FUN_0002872c(int param_1,undefined *param_2)

{
  undefined4 uVar1;
  
  uVar1 = *(undefined4 *)(param_1 + 0x28);
  if (param_2 == (undefined *)0x0) {
    param_2 = &_Py_NoneStruct;
  }
  FUN_00027a8c/*=Py_INCREF*/(param_2);
  *(undefined **)(param_1 + 0x28) = param_2;
  FUN_00027104/*=Py_XDECREF*/(uVar1);
  return 0;
}


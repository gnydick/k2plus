/* FUN_00027d9c @ 00027d9c */

void FUN_00027d9c(int param_1)

{
  undefined *puVar1;
  
  puVar1 = *(undefined **)(param_1 + 0x2c);
  if (puVar1 == (undefined *)0x0) {
    puVar1 = &_Py_NoneStruct;
  }
  FUN_00027a8c/*=Py_INCREF*/(puVar1);
  return;
}


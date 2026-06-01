/* FUN_00027d6c @ 00027d6c */

void FUN_00027d6c(int param_1)

{
  undefined *puVar1;
  
  puVar1 = *(undefined **)(param_1 + 0x30);
  if (puVar1 == (undefined *)0x0) {
    puVar1 = &_Py_NoneStruct;
  }
  FUN_00027a8c/*=Py_INCREF*/(puVar1);
  return;
}


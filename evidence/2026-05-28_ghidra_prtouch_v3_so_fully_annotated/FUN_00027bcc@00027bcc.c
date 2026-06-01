/* FUN_00027bcc @ 00027bcc */

void FUN_00027bcc(int param_1)

{
  undefined *puVar1;
  
  puVar1 = *(undefined **)(param_1 + 0x34);
  if (puVar1 == (undefined *)0x0) {
    puVar1 = &_Py_NoneStruct;
  }
  FUN_00027a8c/*=Py_INCREF*/(puVar1);
  return;
}


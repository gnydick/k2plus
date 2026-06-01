/* FUN_00027c48 @ 00027c48 */

void FUN_00027c48(int param_1)

{
  undefined *puVar1;
  
  puVar1 = *(undefined **)(param_1 + 0x30);
  if (puVar1 == (undefined *)0x0) {
    puVar1 = &_Py_NoneStruct;
  }
  FUN_00027a8c/*=Py_INCREF*/(puVar1);
  return;
}


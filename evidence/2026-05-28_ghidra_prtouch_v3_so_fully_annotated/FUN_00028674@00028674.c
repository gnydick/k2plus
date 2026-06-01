/* FUN_00028674 @ 00028674 */

undefined * FUN_00028674(int param_1)

{
  int iVar1;
  undefined *puVar2;
  
  puVar2 = *(undefined **)(param_1 + 0x50);
  if (puVar2 == (undefined *)0x0) {
    if (*(int *)(param_1 + 0x54) == 0) {
      puVar2 = &_Py_NoneStruct;
    }
    else {
      iVar1 = FUN_0002862c();
      if (iVar1 < 0) {
        return (undefined *)0x0;
      }
      puVar2 = *(undefined **)(param_1 + 0x50);
    }
  }
  FUN_00027a8c/*=Py_INCREF*/(puVar2);
  return puVar2;
}


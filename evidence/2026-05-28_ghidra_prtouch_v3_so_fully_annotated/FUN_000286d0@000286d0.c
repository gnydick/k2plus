/* FUN_000286d0 @ 000286d0 */

undefined * FUN_000286d0(int param_1)

{
  int iVar1;
  undefined *puVar2;
  
  puVar2 = *(undefined **)(param_1 + 0x4c);
  if (puVar2 == (undefined *)0x0) {
    if (*(int *)(param_1 + 0x54) == 0) {
      puVar2 = &_Py_NoneStruct;
    }
    else {
      iVar1 = FUN_0002862c();
      if (iVar1 < 0) {
        return (undefined *)0x0;
      }
      puVar2 = *(undefined **)(param_1 + 0x4c);
    }
  }
  FUN_00027a8c/*=Py_INCREF*/(puVar2);
  return puVar2;
}


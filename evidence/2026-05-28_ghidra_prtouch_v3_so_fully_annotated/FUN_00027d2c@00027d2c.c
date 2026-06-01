/* FUN_00027d2c @ 00027d2c */

undefined4 FUN_00027d2c(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = 0x2a0;
  if (param_1 == 0) {
    iVar1 = 0x284;
  }
  uVar2 = *(undefined4 *)((int)&__DT_PLTGOT + iVar1);
  FUN_00027a8c/*=Py_INCREF*/(uVar2);
  return uVar2;
}


/* FUN_00027fc0 @ 00027fc0 */

int FUN_00027fc0(int param_1,undefined4 param_2)

{
  uint uVar1;
  undefined4 extraout_r1;
  
  FUN_00027a40(param_1 + 4);
  uVar1 = PyType_GetFlags(extraout_r1);
  if ((uVar1 & 0x200) != 0) {
    FUN_00027a8c/*=Py_INCREF*/(param_2);
  }
  _Py_NewReference(param_1);
  return param_1;
}


/* FUN_00029b70 @ 00029b70 */

undefined4 FUN_00029b70(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    uVar1 = FUN_00029ae4();
    return uVar1;
  }
  FUN_00026bb0/*=Py_DECREF*/();
  FUN_000265fc(param_2);
  return 0xffffffff;
}


/* FUN_0002a5e4 @ 0002a5e4 */

undefined4 FUN_0002a5e4(int param_1)

{
  undefined4 uVar1;
  undefined4 local_c;
  
  local_c = 0;
  if (*(int *)(param_1 + 0x28) != 0) {
    *(undefined4 *)(param_1 + 0x28) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  uVar1 = _PyThreadState_UncheckedGet();
  FUN_00029b98(uVar1,&local_c);
  uVar1 = FUN_0002a4f4(param_1,local_c);
  FUN_00027104/*=Py_XDECREF*/(local_c);
  return uVar1;
}


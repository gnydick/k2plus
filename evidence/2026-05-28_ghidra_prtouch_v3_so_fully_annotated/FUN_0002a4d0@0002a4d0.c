/* FUN_0002a4d0 @ 0002a4d0 */

void FUN_0002a4d0(int param_1)

{
  if (param_1 == 0) {
    return;
  }
  if (*(int *)(*(int *)(param_1 + 0xc) + 0xc) == 0) {
    return;
  }
  *(undefined4 *)(*(int *)(param_1 + 0xc) + 0xc) = 0;
  FUN_00026bb0/*=Py_DECREF*/();
  return;
}


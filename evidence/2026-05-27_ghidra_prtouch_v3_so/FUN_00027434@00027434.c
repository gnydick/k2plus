/* FUN_00027434 @ 00027434 */

void FUN_00027434(int param_1)

{
  PyObject_GC_UnTrack();
  if (*(int *)(param_1 + 0x14) != 0) {
    PyObject_ClearWeakRefs();
  }
  FUN_0002729c(param_1);
  PyObject_GC_Del(param_1);
  return;
}


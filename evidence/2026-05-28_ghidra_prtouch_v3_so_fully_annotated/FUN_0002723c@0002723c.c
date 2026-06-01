/* FUN_0002723c @ 0002723c */

void FUN_0002723c(int param_1)

{
  int iVar1;
  
  PyObject_GC_UnTrack();
  if (*(int *)(param_1 + 0x20) != 0) {
    PyObject_ClearWeakRefs(param_1);
  }
  if (-1 < *(int *)(param_1 + 0x3c)) {
    PyObject_GC_Track(param_1);
    iVar1 = PyObject_CallFinalizerFromDealloc(param_1);
    if (iVar1 != 0) {
      return;
    }
    PyObject_GC_UnTrack(param_1);
  }
  FUN_0002717c(param_1);
  PyObject_GC_Del(param_1);
  return;
}


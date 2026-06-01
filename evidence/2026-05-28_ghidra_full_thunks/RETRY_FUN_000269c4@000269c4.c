/* FUN_000269c4 @ 000269c4 — 1800s budget, took ~0s */

int FUN_000269c4(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  code *pcVar2;
  
  pcVar2 = *(code **)(*(int *)(param_1 + 4) + 0x40);
  if (pcVar2 == (code *)0x0) {
    iVar1 = PyObject_Call();
    return iVar1;
  }
  iVar1 = Py_EnterRecursiveCall(" while calling a Python object");
  if (iVar1 == 0) {
    iVar1 = (*pcVar2)(param_1,param_2,param_3);
    Py_LeaveRecursiveCall();
    if (iVar1 != 0) {
      return iVar1;
    }
    iVar1 = PyErr_Occurred();
    if (iVar1 == 0) {
      PyErr_SetString(PyExc_SystemError,"NULL result without error in PyObject_Call");
      return 0;
    }
  }
  return 0;
}


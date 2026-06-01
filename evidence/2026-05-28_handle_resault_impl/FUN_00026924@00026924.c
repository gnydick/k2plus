/* FUN_00026924 @ 00026924 (depth 0) */

int FUN_00026924(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  code *pcVar3;
  
  pcVar3 = *(code **)(*(int *)(param_1 + 8) + 4);
  if ((*(uint *)(*(int *)(param_1 + 8) + 8) & 0x20) == 0) {
    uVar2 = *(undefined4 *)(param_1 + 0xc);
  }
  else {
    uVar2 = 0;
  }
  iVar1 = Py_EnterRecursiveCall(" while calling a Python object");
  if (iVar1 == 0) {
    iVar1 = (*pcVar3)(uVar2,param_2);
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


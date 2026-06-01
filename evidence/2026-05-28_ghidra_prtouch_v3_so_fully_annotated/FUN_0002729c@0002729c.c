/* FUN_0002729c @ 0002729c */

undefined4 FUN_0002729c(int param_1)

{
  int iVar1;
  int iVar2;
  
  if (*(int *)(param_1 + 0x34) != 0) {
    *(undefined4 *)(param_1 + 0x34) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  if (*(int *)(param_1 + 0x10) != 0) {
    *(undefined4 *)(param_1 + 0x10) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  if (*(int *)(param_1 + 0x1c) != 0) {
    *(undefined4 *)(param_1 + 0x1c) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  if (*(int *)(param_1 + 0x20) != 0) {
    *(undefined4 *)(param_1 + 0x20) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  if (*(int *)(param_1 + 0x24) != 0) {
    *(undefined4 *)(param_1 + 0x24) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  if (*(int *)(param_1 + 0x28) != 0) {
    *(undefined4 *)(param_1 + 0x28) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  if (*(int *)(param_1 + 0x2c) != 0) {
    *(undefined4 *)(param_1 + 0x2c) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  if (*(int *)(param_1 + 0x30) != 0) {
    *(undefined4 *)(param_1 + 0x30) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  if (*(int *)(param_1 + 0x38) != 0) {
    *(undefined4 *)(param_1 + 0x38) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  if (*(int *)(param_1 + 0x4c) != 0) {
    *(undefined4 *)(param_1 + 0x4c) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  if (*(int *)(param_1 + 0x50) != 0) {
    *(undefined4 *)(param_1 + 0x50) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  if (*(int *)(param_1 + 0x58) != 0) {
    *(undefined4 *)(param_1 + 0x58) = 0;
    FUN_00026bb0/*=Py_DECREF*/();
  }
  iVar2 = *(int *)(param_1 + 0x3c);
  if (iVar2 != 0) {
    for (iVar1 = 0; iVar1 < *(int *)(param_1 + 0x40); iVar1 = iVar1 + 1) {
      FUN_00027104/*=Py_XDECREF*/(*(undefined4 *)(iVar2 + iVar1 * 4));
    }
    PyObject_Free(*(undefined4 *)(param_1 + 0x3c));
    *(undefined4 *)(param_1 + 0x3c) = 0;
  }
  return 0;
}


/* FUN_0001df3c @ 0001df3c */

undefined4 FUN_0001df3c(void)

{
  int iVar1;
  undefined4 uVar2;
  
  if (DAT_0015dae8 == 0) {
    iVar1 = PyImport_ImportModule("collections.abc");
    if (iVar1 == 0) {
      PyErr_WriteUnraisable();
      iVar1 = PyErr_WarnEx(PyExc_RuntimeWarning,
                           "Cython module failed to register with collections.abc module",1);
      if (-1 < iVar1) {
LAB_0001dfc4:
        iVar1 = PyImport_ImportModule("backports_abc");
        if (iVar1 == 0) {
LAB_0001dfd8:
          PyErr_Clear();
          return 0;
        }
        iVar1 = thunk_FUN_0001ddec();
        FUN_00027104/*=Py_XDECREF*/();
        if (iVar1 == 0) goto LAB_0001dfd8;
        goto LAB_0001df5c;
      }
    }
    else {
      iVar1 = thunk_FUN_0001ddec();
      DAT_0015dae8 = 1;
      if (iVar1 != 0) {
        FUN_00026bb0/*=Py_DECREF*/();
        goto LAB_0001dfc4;
      }
    }
    uVar2 = 0xffffffff;
  }
  else {
LAB_0001df5c:
    uVar2 = 0;
  }
  return uVar2;
}


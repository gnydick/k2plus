/* thunk_FUN_0001ddec @ 0001df38 */

undefined4 thunk_FUN_0001ddec(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = PyDict_New();
  if ((((iVar1 != 0) &&
       (iVar2 = PyDict_SetItemString(iVar1,"_cython_coroutine_type",&_Py_NoneStruct), -1 < iVar2))
      && (iVar2 = PyDict_SetItemString(iVar1,"_cython_generator_type",DAT_0015dac4), -1 < iVar2)) &&
     (((iVar2 = PyDict_SetItemString(iVar1,"_module",param_1), -1 < iVar2 &&
       (iVar2 = PyDict_SetItemString(iVar1,"__builtins__",DAT_0015cbfc), -1 < iVar2)) &&
      (iVar2 = PyRun_StringFlags("if _cython_generator_type is not None:\n    try: Generator = _module.Generator\n    except AttributeError: pass\n    else: Generator.register(_cython_generator_type)\nif _cython_coroutine_type is not None:\n    try: Coroutine = _module.Coroutine\n    except AttributeError: pass\n    else: Coroutine.register(_cython_coroutine_type)\n"
                                 ,0x101,iVar1,iVar1,0), iVar2 != 0)))) {
    FUN_00026bb0/*=Py_DECREF*/();
    FUN_00026bb0/*=Py_DECREF*/(iVar1);
    return param_1;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  PyErr_WriteUnraisable(param_1);
  iVar1 = PyErr_WarnEx(PyExc_RuntimeWarning,"Cython module failed to patch module with custom type",
                       1);
  uVar3 = param_1;
  if (iVar1 < 0) {
    uVar3 = 0;
    FUN_00026bb0/*=Py_DECREF*/(param_1);
  }
  return uVar3;
}


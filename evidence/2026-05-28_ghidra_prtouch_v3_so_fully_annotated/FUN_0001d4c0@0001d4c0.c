/* FUN_0001d4c0 @ 0001d4c0 */

int FUN_0001d4c0(undefined4 param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  if (param_2 == 0) {
    iVar5 = PyList_New(0);
    iVar6 = iVar5;
    if (iVar5 == 0) {
      iVar3 = 0;
      iVar2 = 0;
      goto LAB_0001d580;
    }
  }
  else {
    iVar5 = 0;
    iVar6 = param_2;
  }
  iVar1 = PyModule_GetDict(DAT_0015cbf8);
  if (iVar1 == 0) {
    iVar3 = 0;
    iVar2 = iVar3;
  }
  else {
    iVar2 = PyDict_New();
    iVar3 = iVar2;
    if (iVar2 != 0) {
      if (param_3 == -1) {
        iVar3 = PyImport_ImportModuleLevelObject(param_1,iVar1,iVar2,iVar6,1,param_2);
        if ((iVar3 != 0) || (iVar4 = PyErr_ExceptionMatches(PyExc_ImportError), iVar4 == 0))
        goto LAB_0001d580;
        PyErr_Clear();
        param_3 = 0;
      }
      iVar3 = PyImport_ImportModuleLevelObject(param_1,iVar1,iVar2,iVar6,param_3,param_2);
    }
  }
LAB_0001d580:
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  return iVar3;
}


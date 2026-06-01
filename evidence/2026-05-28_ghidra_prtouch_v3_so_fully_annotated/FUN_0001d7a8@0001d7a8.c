/* FUN_0001d7a8 @ 0001d7a8 */

int FUN_0001d7a8(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = FUN_0001d650();
  iVar2 = DAT_0015cbf8;
  if (iVar1 != 0) {
    return 0;
  }
  if (DAT_0015cbf8 != 0) {
    FUN_00027a8c/*=Py_INCREF*/(DAT_0015cbf8);
    return iVar2;
  }
  iVar2 = PyObject_GetAttrString(param_1,"name");
  if (iVar2 != 0) {
    iVar1 = PyModule_NewObject();
    FUN_00026bb0/*=Py_DECREF*/(iVar2);
    if (iVar1 != 0) {
      iVar2 = PyModule_GetDict(iVar1);
      if ((((iVar2 != 0) &&
           (iVar3 = FUN_0001d5b4(param_1,iVar2,"loader","__loader__",1), -1 < iVar3)) &&
          (iVar3 = FUN_0001d5b4(param_1,iVar2,"origin","__file__",1), -1 < iVar3)) &&
         ((iVar3 = FUN_0001d5b4(param_1,iVar2,"parent","__package__",1), -1 < iVar3 &&
          (iVar2 = FUN_0001d5b4(param_1,iVar2,"submodule_search_locations","__path__",0), -1 < iVar2
          )))) {
        return iVar1;
      }
      goto LAB_0001d800;
    }
  }
  iVar1 = 0;
LAB_0001d800:
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  return 0;
}


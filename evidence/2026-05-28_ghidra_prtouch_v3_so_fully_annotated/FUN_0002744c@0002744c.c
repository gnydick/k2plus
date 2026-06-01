/* FUN_0002744c @ 0002744c */

undefined4 FUN_0002744c(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined *puVar4;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 auStack_2c [2];
  
  iVar2 = DAT_0015da68;
  if (DAT_0015da68 == 0) {
    return param_2;
  }
  FUN_00026318(param_1,&local_34,&local_30,auStack_2c);
  piVar1 = (int *)_PyObject_GetDictPtr(iVar2);
  puVar4 = &_Py_FalseStruct;
  if (piVar1 == (int *)0x0) {
    iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(DAT_0015da68,DAT_0015da7c/*=cline_in_traceback*/);
    if (iVar2 != 0) {
      iVar3 = PyObject_Not();
      if (iVar3 == 0) {
        puVar4 = &_Py_TrueStruct;
      }
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      goto LAB_0002751c;
    }
    PyErr_Clear();
LAB_00027564:
    PyObject_SetAttr(DAT_0015da68,DAT_0015da7c/*=cline_in_traceback*/,&_Py_FalseStruct);
  }
  else {
    iVar2 = *piVar1;
    if (*(int *)(iVar2 + 0x14) != DAT_0015da74 || *(int *)(iVar2 + 0x10) != DAT_0015da70) {
      DAT_0015da78 = (undefined *)
                     _PyDict_GetItem_KnownHash
                               (iVar2,DAT_0015da7c/*=cline_in_traceback*/,*(undefined4 *)(DAT_0015da7c/*=cline_in_traceback*/ + 0xc));
      DAT_0015da70 = *(int *)(*piVar1 + 0x10);
      DAT_0015da74 = *(int *)(*piVar1 + 0x14);
    }
    puVar4 = DAT_0015da78;
    if (DAT_0015da78 == (undefined *)0x0) goto LAB_00027564;
LAB_0002751c:
    if ((puVar4 != &_Py_FalseStruct) &&
       ((puVar4 == &_Py_TrueStruct || (iVar2 = PyObject_Not(puVar4), iVar2 == 0))))
    goto LAB_00027544;
  }
  param_2 = 0;
LAB_00027544:
  FUN_00027110(param_1,local_34,local_30,auStack_2c[0]);
  return param_2;
}


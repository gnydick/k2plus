/* FUN_0002cb54 @ 0002cb54 */

int FUN_0002cb54(int param_1,int param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  code *pcVar7;
  undefined *puVar8;
  int iVar9;
  int iVar10;
  
  iVar9 = *(int *)(param_1 + 4);
  if (*(code **)(iVar9 + 0x48) == PyObject_GenericGetAttr) {
    if ((*(int *)(iVar9 + 0x84) == 0) && (iVar2 = PyType_Ready(iVar9), iVar2 < 0)) {
      return 0;
    }
    iVar2 = _PyType_Lookup(iVar9,param_2);
    if (iVar2 != 0) {
      FUN_00027a8c/*=Py_INCREF*/();
      puVar8 = *(undefined **)(iVar2 + 4);
      uVar5 = FUN_00027688/*=Py_IS_TYPE*/(puVar8,&PyFunction_Type);
      if (uVar5 != 0) {
        uVar5 = 1;
      }
      if (puVar8 == &PyMethodDescr_Type) {
        uVar5 = uVar5 | 1;
      }
      if (uVar5 != 0) {
        iVar6 = 1;
        goto LAB_0002cbc8;
      }
      iVar6 = FUN_00026414(puVar8,DAT_0015dac0);
      if (iVar6 != 0) {
        iVar6 = 1;
        pcVar7 = (code *)0x0;
        goto LAB_0002cbcc;
      }
      pcVar7 = *(code **)(puVar8 + 0x88);
      if (pcVar7 == (code *)0x0) goto LAB_0002cbc4;
      iVar6 = 0;
      if (*(int *)(puVar8 + 0x8c) == 0) goto LAB_0002cbcc;
LAB_0002cd04:
      iVar1 = (*pcVar7)(iVar2,param_1,*(undefined4 *)(param_1 + 4));
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      goto LAB_0002cb8c;
    }
LAB_0002cbc4:
    iVar6 = 0;
LAB_0002cbc8:
    pcVar7 = (code *)0x0;
LAB_0002cbcc:
    piVar3 = (int *)_PyObject_GetDictPtr(param_1);
    if ((piVar3 == (int *)0x0) || (iVar10 = *piVar3, iVar10 == 0)) {
LAB_0002cd2c:
      if (iVar6 != 0) {
LAB_0002cd34:
        *param_3 = iVar2;
        return iVar6;
      }
      if (pcVar7 == (code *)0x0) {
        if (iVar2 == 0) {
          PyErr_Format(PyExc_AttributeError,"\'%.50s\' object has no attribute \'%U\'",
                       *(undefined4 *)(iVar9 + 0xc),param_2);
          return 0;
        }
        goto LAB_0002cd34;
      }
      goto LAB_0002cd04;
    }
    uVar4 = FUN_00027a8c/*=Py_INCREF*/(iVar10);
    iVar1 = _PyDict_GetItem_KnownHash(uVar4,param_2,*(undefined4 *)(param_2 + 0xc));
    if (iVar1 == 0) {
      FUN_00026bb0/*=Py_DECREF*/(iVar10);
      goto LAB_0002cd2c;
    }
    FUN_00027a8c/*=Py_INCREF*/();
    FUN_00026bb0/*=Py_DECREF*/(iVar10);
    FUN_00027104/*=Py_XDECREF*/(iVar2);
  }
  else {
    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/();
LAB_0002cb8c:
    if (iVar1 == 0) goto LAB_0002cb94;
  }
  iVar9 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyMethod_Type);
  if ((iVar9 != 0) && (param_1 == *(int *)(iVar1 + 0xc))) {
    iVar9 = *(int *)(iVar1 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar9);
    FUN_00026bb0/*=Py_DECREF*/(iVar1);
    *param_3 = iVar9;
    return 1;
  }
LAB_0002cb94:
  *param_3 = iVar1;
  return 0;
}


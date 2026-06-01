/* FUN_0001d6f4 @ 0001d6f4 */

undefined * FUN_0001d6f4(undefined *param_1,int param_2)

{
  undefined *puVar1;
  int iVar2;
  int *piVar3;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = *(int *)(param_2 + 8);
  iVar5 = 0;
  piVar3 = (int *)(param_2 + 0xc);
  while( true ) {
    if (iVar6 <= iVar5) {
      if (param_1 == (undefined *)0x0) {
        param_1 = &PyType_Type;
      }
      FUN_00027a8c/*=Py_INCREF*/(param_1);
      return param_1;
    }
    puVar4 = *(undefined **)(*piVar3 + 4);
    puVar1 = puVar4;
    if (((param_1 != (undefined *)0x0) &&
        (iVar2 = PyType_IsSubtype(param_1,puVar4), puVar1 = param_1, iVar2 == 0)) &&
       (iVar2 = PyType_IsSubtype(puVar4,param_1), puVar1 = puVar4, iVar2 == 0)) break;
    param_1 = puVar1;
    iVar5 = iVar5 + 1;
    piVar3 = piVar3 + 1;
  }
  PyErr_SetString(PyExc_TypeError,
                  "metaclass conflict: the metaclass of a derived class must be a (non-strict) subclass of the metaclasses of all its bases"
                 );
  return (undefined *)0x0;
}


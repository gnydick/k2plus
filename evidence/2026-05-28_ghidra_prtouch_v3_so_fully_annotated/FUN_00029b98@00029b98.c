/* FUN_00029b98 @ 00029b98 */

undefined4 FUN_00029b98(undefined4 param_1,undefined4 *param_2)

{
  undefined *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined *puVar4;
  undefined4 uVar5;
  undefined *puVar6;
  undefined *local_34;
  undefined *local_30;
  undefined4 local_2c [2];
  
  uVar2 = FUN_00026318(param_1,&local_34,&local_30,local_2c);
  puVar4 = local_30;
  puVar1 = local_34;
  if (local_34 == (undefined *)0x0) {
    FUN_00027104/*=Py_XDECREF*/(local_2c[0]);
    FUN_00027104/*=Py_XDECREF*/(local_30);
    puVar4 = &_Py_NoneStruct;
    FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
    goto LAB_00029bf8;
  }
  if (local_34 == PyExc_StopIteration) {
    if (local_30 == (undefined *)0x0) {
      puVar4 = &_Py_NoneStruct;
      FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
    }
    else {
      puVar6 = *(undefined **)(local_30 + 4);
      if (local_34 == puVar6) {
        puVar4 = *(undefined **)(local_30 + 0x20);
LAB_00029c8c:
        FUN_00027a8c/*=Py_INCREF*/(puVar4);
      }
      else {
        iVar3 = FUN_00029378(*(undefined4 *)(puVar6 + 0x54),0x4000000);
        if (iVar3 == 0) {
          iVar3 = FUN_00026414(puVar6,puVar1);
          if (iVar3 != 0) goto LAB_00029ca4;
          goto LAB_00029c44;
        }
        if (0 < *(int *)(puVar4 + 8)) {
          puVar4 = *(undefined **)(puVar4 + 0xc);
          goto LAB_00029c8c;
        }
        puVar4 = &_Py_NoneStruct;
        FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
      }
      FUN_00026bb0/*=Py_DECREF*/(local_30);
      if (puVar4 == (undefined *)0x0) goto LAB_00029ca4;
    }
LAB_00029c44:
    FUN_00027104/*=Py_XDECREF*/(local_2c[0]);
  }
  else {
    iVar3 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(local_34);
    if (iVar3 == 0) goto LAB_00029d54;
LAB_00029ca4:
    PyErr_NormalizeException(&local_34,&local_30,local_2c);
    uVar5 = *(undefined4 *)(local_30 + 4);
    iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar5,PyExc_StopIteration);
    if ((iVar3 == 0) && (iVar3 = PyType_IsSubtype(uVar5), iVar3 == 0)) {
LAB_00029d54:
      FUN_00027110(uVar2,local_34,local_30,local_2c[0]);
      return 0xffffffff;
    }
    FUN_00027104/*=Py_XDECREF*/(local_2c[0]);
    FUN_00026bb0/*=Py_DECREF*/(local_34);
    puVar4 = *(undefined **)(local_30 + 0x20);
    FUN_00027a8c/*=Py_INCREF*/(puVar4);
    local_34 = local_30;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_34);
LAB_00029bf8:
  *param_2 = puVar4;
  return 0;
}


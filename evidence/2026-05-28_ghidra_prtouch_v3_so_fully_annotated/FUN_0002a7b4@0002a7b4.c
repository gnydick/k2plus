/* FUN_0002a7b4 @ 0002a7b4 */

undefined4
FUN_0002a7b4(int param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4,
            undefined4 *param_5,int *param_6,int param_7,int param_8)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  undefined *puVar7;
  
  iVar2 = *(int *)(param_1 + 4);
  iVar6 = *(int *)(iVar2 + 0x38);
  if ((iVar6 == 0) || (*(int *)(iVar6 + 4) == 0)) {
    PyErr_Format(PyExc_TypeError,"\'%.200s\' object is unsliceable",*(undefined4 *)(iVar2 + 0xc),
                 iVar2,param_1,param_2,param_3);
LAB_0002a82c:
    uVar3 = 0;
  }
  else {
    if (param_6 == (int *)0x0) {
      iVar2 = param_1;
      if (param_4 == (undefined4 *)0x0) {
        if (param_7 == 0) {
          puVar1 = (undefined *)0x0;
          puVar7 = &_Py_NoneStruct;
        }
        else {
          puVar1 = (undefined *)PyLong_FromSsize_t(param_2);
          puVar7 = puVar1;
          if (puVar1 == (undefined *)0x0) goto LAB_0002a82c;
        }
      }
      else {
        puVar1 = (undefined *)0x0;
        puVar7 = (undefined *)*param_4;
      }
      if (param_5 == (undefined4 *)0x0) {
        if (param_8 == 0) {
          puVar4 = &_Py_NoneStruct;
          puVar5 = (undefined *)0x0;
        }
        else {
          puVar4 = (undefined *)PyLong_FromSsize_t(param_3);
          puVar5 = puVar4;
          if (puVar4 == (undefined *)0x0) {
            FUN_00027104/*=Py_XDECREF*/(puVar1);
            return 0;
          }
        }
      }
      else {
        puVar4 = (undefined *)*param_5;
        puVar5 = (undefined *)0x0;
      }
      iVar2 = PySlice_New(puVar7,puVar4,&_Py_NoneStruct,&_Py_NoneStruct,iVar2,&_Py_NoneStruct);
      FUN_00027104/*=Py_XDECREF*/(puVar1);
      FUN_00027104/*=Py_XDECREF*/(puVar5);
      if (iVar2 == 0) goto LAB_0002a82c;
    }
    else {
      iVar2 = *param_6;
    }
    uVar3 = (**(code **)(iVar6 + 4))(param_1,iVar2);
    if (param_6 == (int *)0x0) {
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
    }
  }
  return uVar3;
}


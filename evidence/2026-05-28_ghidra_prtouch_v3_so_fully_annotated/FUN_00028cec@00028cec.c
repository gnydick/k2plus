/* FUN_00028cec @ 00028cec */

int FUN_00028cec(int param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined *puVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  
  iVar5 = *(int *)(param_1 + 0xc);
  iVar1 = param_1;
  if (*(int *)(param_1 + 0x3c) == 0) {
    if (param_3 == 0) {
      uVar6 = 0x96f6;
      puVar4 = (undefined *)0x0;
    }
    else {
      puVar4 = *(undefined **)(*(int *)(iVar5 + 8) + 8);
      if (puVar4 == (undefined *)0x0) {
        uVar6 = 0x96f7;
        FUN_00026728("std_list");
        param_3 = 0;
      }
      else {
        if (puVar4 != &_Py_NoneStruct) {
          FUN_00027a8c/*=Py_INCREF*/(puVar4);
          iVar7 = 0;
          goto LAB_00028df4;
        }
        uVar6 = 0x96fa;
        PyErr_SetString(PyExc_TypeError,"\'NoneType\' object is not iterable",param_3,
                        &PyExc_TypeError,param_1,param_2);
        param_3 = 0;
        puVar4 = (undefined *)0x0;
      }
    }
  }
  else {
    if (*(int *)(param_1 + 0x3c) != 1) {
      return 0;
    }
    puVar4 = *(undefined **)(iVar5 + 0x10);
    *(undefined4 *)(iVar5 + 0x10) = 0;
    iVar7 = *(int *)(iVar5 + 0x14);
    if (param_3 == 0) {
      uVar6 = 0x971f;
    }
    else {
LAB_00028df4:
      if (*(int *)(puVar4 + 8) <= iVar7) {
        FUN_00026bb0/*=Py_DECREF*/(puVar4);
        PyErr_SetNone(PyExc_StopIteration);
        goto LAB_00028ebc;
      }
      uVar2 = *(undefined4 *)(*(int *)(puVar4 + 0xc) + iVar7 * 4);
      FUN_00027a8c/*=Py_INCREF*/(uVar2);
      uVar6 = *(undefined4 *)(iVar5 + 0xc);
      *(undefined4 *)(iVar5 + 0xc) = uVar2;
      FUN_00027104/*=Py_XDECREF*/(uVar6);
      iVar3 = *(int *)(*(int *)(iVar5 + 8) + 0xc);
      if (iVar3 == 0) {
        uVar6 = 0x9709;
        FUN_00026728("std_mean");
        param_3 = 0;
      }
      else {
        param_3 = PyNumber_Subtract(*(undefined4 *)(iVar5 + 0xc),iVar3);
        if (param_3 == 0) {
          uVar6 = 0x970a;
        }
        else {
          iVar1 = PyNumber_Power(param_3,DAT_0015d0b4,&_Py_NoneStruct,&DAT_0015cbf8,iVar1,
                                 &_Py_NoneStruct);
          if (iVar1 != 0) {
            FUN_00026bb0/*=Py_DECREF*/(param_3);
            *(undefined **)(iVar5 + 0x10) = puVar4;
            *(int *)(iVar5 + 0x14) = iVar7 + 1;
            FUN_00027144(param_1 + 0x10);
            *(undefined4 *)(param_1 + 0x3c) = 1;
            return iVar1;
          }
          uVar6 = 0x970c;
        }
      }
    }
  }
  FUN_00027104/*=Py_XDECREF*/(puVar4);
  FUN_00027104/*=Py_XDECREF*/(param_3);
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00028ae4("genexpr",uVar6,0x431,"klippy/extras/prtouch_v3_wrapper.py");
LAB_00028ebc:
  FUN_00027104/*=Py_XDECREF*/(0);
  *(undefined4 *)(param_1 + 0x3c) = 0xffffffff;
  FUN_0002717c(param_1);
  return 0;
}


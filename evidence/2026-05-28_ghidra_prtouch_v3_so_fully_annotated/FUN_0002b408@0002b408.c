/* FUN_0002b408 @ 0002b408 */

int FUN_0002b408(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined4 param_5)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  FUN_00027104/*=Py_XDECREF*/(0);
  iVar2 = PyNumber_Subtract(param_4,param_2);
  if (iVar2 == 0) {
    uVar5 = 0x9445;
    iVar3 = 0;
    iVar4 = 0;
  }
  else {
    iVar3 = PyNumber_Subtract(param_3,param_1);
    if (iVar3 == 0) {
      uVar5 = 0x9447;
      iVar4 = 0;
    }
    else {
      iVar4 = PyNumber_TrueDivide(iVar2,iVar3);
      if (iVar4 == 0) {
        uVar5 = 0x9449;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(iVar2);
        FUN_00026bb0/*=Py_DECREF*/(iVar3);
        iVar3 = PyNumber_Subtract(param_5,param_1);
        if (iVar3 == 0) {
          uVar5 = 0x944d;
          iVar2 = 0;
        }
        else {
          iVar2 = PyNumber_Multiply(iVar4,iVar3);
          if (iVar2 == 0) {
            uVar5 = 0x944f;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(iVar4);
            FUN_00026bb0/*=Py_DECREF*/(iVar3);
            iVar3 = PyNumber_Add(iVar2,param_2);
            if (iVar3 == 0) {
              uVar5 = 0x9453;
              iVar4 = 0;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(iVar2);
              iVar2 = PyTuple_New(2);
              if (iVar2 == 0) {
                uVar5 = 0x9456;
                iVar4 = 0;
              }
              else {
                *(int *)(iVar2 + 0xc) = iVar3;
                uVar1 = DAT_0015d0b4;
                FUN_00027a8c/*=Py_INCREF*/(DAT_0015d0b4);
                uVar5 = DAT_0015cc2c;
                *(undefined4 *)(iVar2 + 0x10) = uVar1;
                iVar3 = FUN_000269c4/*=__Pyx_PyObject_Call*/(uVar5,iVar2,0);
                if (iVar3 != 0) {
                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                  return iVar3;
                }
                uVar5 = 0x945e;
                iVar3 = 0;
                iVar4 = 0;
              }
            }
          }
        }
      }
    }
  }
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.probe_outlier_check.exten_matx.lambda7"
               ,uVar5,0x3fb,"klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


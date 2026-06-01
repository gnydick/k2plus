/* FUN_00045444 @ 00045444 */

int FUN_00045444(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  
  iVar7 = *(int *)(param_1 + 0x34);
  FUN_00027104/*=Py_XDECREF*/(0);
  iVar7 = *(int *)(iVar7 + 8);
  if (iVar7 == 0) {
    uVar8 = 0x1ce5;
    FUN_00026728(&DAT_00141cf8);
    iVar7 = 0;
    iVar3 = 0;
    iVar4 = 0;
    iVar6 = 0;
    iVar5 = 0;
    iVar2 = 0;
    iVar1 = 0;
  }
  else {
    iVar7 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar7,DAT_0015e184/*=cfg_regs*/);
    if (iVar7 == 0) {
      uVar8 = 0x1ce6;
      iVar3 = 0;
      iVar4 = 0;
      iVar6 = 0;
      iVar5 = 0;
      iVar2 = 0;
      iVar1 = 0;
    }
    else {
      iVar1 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc1c,param_2);
      if (iVar1 == 0) {
        uVar8 = 0x1ce8;
        iVar3 = 0;
        iVar4 = 0;
        iVar6 = 0;
        iVar5 = 0;
        iVar2 = 0;
      }
      else {
        iVar2 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc14,param_2);
        if (iVar2 == 0) {
          uVar8 = 0x1cea;
          iVar3 = 0;
          iVar4 = 0;
          iVar6 = 0;
          iVar5 = 0;
        }
        else {
          iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc14,param_2);
          if (iVar3 == 0) {
            uVar8 = 0x1cec;
            iVar4 = 0;
            iVar6 = 0;
            iVar5 = 0;
          }
          else {
            iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc1c,param_2);
            if (iVar4 == 0) {
              uVar8 = 0x1cee;
              iVar6 = 0;
              iVar5 = 0;
            }
            else {
              iVar5 = PyNumber_Subtract(iVar3,iVar4);
              if (iVar5 == 0) {
                uVar8 = 0x1cf0;
                iVar6 = 0;
              }
              else {
                FUN_00026bb0/*=Py_DECREF*/(iVar3);
                FUN_00026bb0/*=Py_DECREF*/(iVar4);
                iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc24,param_2);
                if (iVar4 == 0) {
                  uVar8 = 0x1cf4;
                  iVar3 = 0;
                  iVar6 = 0;
                }
                else {
                  iVar3 = PyObject_Size(param_2);
                  if (iVar3 == -1) {
                    iVar6 = 0;
                    uVar8 = 0x1cf6;
                    iVar3 = 0;
                  }
                  else {
                    iVar3 = PyLong_FromSsize_t();
                    if (iVar3 == 0) {
                      iVar6 = 0;
                      uVar8 = 0x1cf7;
                    }
                    else {
                      iVar6 = PyNumber_TrueDivide(iVar4,iVar3);
                      if (iVar6 == 0) {
                        uVar8 = 0x1cf9;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(iVar4);
                        FUN_00026bb0/*=Py_DECREF*/(iVar3);
                        iVar3 = PyTuple_New(5);
                        if (iVar3 == 0) {
                          uVar8 = 0x1cfd;
                          iVar4 = 0;
                        }
                        else {
                          *(int *)(iVar3 + 0xc) = iVar7;
                          *(int *)(iVar3 + 0x10) = iVar1;
                          *(int *)(iVar3 + 0x14) = iVar2;
                          *(int *)(iVar3 + 0x18) = iVar5;
                          *(int *)(iVar3 + 0x1c) = iVar6;
                          iVar7 = PyUnicode_Format(DAT_0015e190/*=CFG,0x%02X,MIN,%.4f,MAX,%.4f,DIF,%.4f,AVG,%.4f\n*/,iVar3);
                          if (iVar7 != 0) {
                            FUN_00026bb0/*=Py_DECREF*/(iVar3);
                            return iVar7;
                          }
                          uVar8 = 0x1d0e;
                          iVar7 = 0;
                          iVar4 = 0;
                          iVar6 = 0;
                          iVar5 = 0;
                          iVar2 = 0;
                          iVar1 = 0;
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  FUN_00027104/*=Py_XDECREF*/(iVar7);
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00027104/*=Py_XDECREF*/(iVar6);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchPres._handle_resault.lambda",uVar8,0x76,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


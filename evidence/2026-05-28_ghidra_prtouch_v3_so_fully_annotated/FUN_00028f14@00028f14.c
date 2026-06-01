/* FUN_00028f14 @ 00028f14 */

int FUN_00028f14(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 uVar8;
  
  iVar7 = *(int *)(param_1 + 0x34);
  uVar6 = param_2;
  uVar8 = param_3;
  FUN_00027104/*=Py_XDECREF*/(0);
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015da9c && *(int *)(DAT_0015da8c + 0x10) == DAT_0015da98
     ) {
    if (DAT_0015daa0 == 0) {
      iVar2 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015daa4/*=math*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      iVar2 = DAT_0015daa0;
    }
  }
  else {
    iVar2 = FUN_000283f4(DAT_0015daa4/*=math*/,&DAT_0015da98,&DAT_0015daa0,DAT_0015da9c,param_1,uVar6,uVar8);
  }
  if (iVar2 == 0) {
    uVar6 = 0x7357;
    iVar3 = 0;
    iVar1 = 0;
    iVar4 = 0;
  }
  else {
    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015d2b4/*=e*/);
    if (iVar1 == 0) {
      uVar6 = 0x7359;
      iVar3 = 0;
      iVar4 = 0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      puVar5 = &_Py_NoneStruct;
      iVar2 = PyNumber_Power(param_2,DAT_0015d0b4,&_Py_NoneStruct);
      if (iVar2 == 0) {
        uVar6 = 0x735c;
        iVar3 = 0;
        iVar4 = 0;
      }
      else {
        iVar3 = PyNumber_Power(param_3,DAT_0015d0b4,puVar5);
        if (iVar3 == 0) {
          uVar6 = 0x735e;
          iVar4 = 0;
        }
        else {
          iVar4 = PyNumber_Add(iVar2,iVar3);
          if (iVar4 == 0) {
            uVar6 = 0x7360;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(iVar2);
            FUN_00026bb0/*=Py_DECREF*/(iVar3);
            iVar2 = *(int *)(iVar7 + 8);
            if (iVar2 == 0) {
              uVar6 = 0x7364;
              FUN_00026728(&DAT_00141cf8);
              iVar3 = 0;
              iVar2 = 0;
            }
            else {
              iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015daa8/*=gas_calr*/);
              if (iVar3 == 0) {
                uVar6 = 0x7365;
                iVar2 = 0;
              }
              else {
                iVar2 = PyNumber_Power(iVar3,DAT_0015d0b4,puVar5);
                if (iVar2 == 0) {
                  uVar6 = 0x7367;
                }
                else {
                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                  iVar3 = PyNumber_Multiply(DAT_0015d0b4,iVar2);
                  if (iVar3 == 0) {
                    uVar6 = 0x736a;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(iVar2);
                    iVar2 = PyNumber_TrueDivide(iVar4,iVar3);
                    if (iVar2 == 0) {
                      uVar6 = 0x736d;
                    }
                    else {
                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                      iVar3 = PyNumber_Negative(iVar2);
                      if (iVar3 == 0) {
                        uVar6 = 0x7371;
                        iVar4 = 0;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(iVar2);
                        iVar2 = PyNumber_Power(iVar1,iVar3,puVar5);
                        if (iVar2 == 0) {
                          uVar6 = 0x7374;
                          iVar4 = 0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(iVar1);
                          FUN_00026bb0/*=Py_DECREF*/(iVar3);
                          if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015dab4 &&
                              *(int *)(DAT_0015da8c + 0x10) == DAT_0015dab0) {
                            if (DAT_0015dab8 == 0) {
                              iVar3 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015daa4/*=math*/);
                            }
                            else {
                              FUN_00027a8c/*=Py_INCREF*/();
                              iVar3 = DAT_0015dab8;
                            }
                          }
                          else {
                            iVar3 = FUN_000283f4(DAT_0015daa4/*=math*/,&DAT_0015dab0);
                          }
                          if (iVar3 == 0) {
                            uVar6 = 0x7378;
                            iVar1 = 0;
                            iVar4 = 0;
                          }
                          else {
                            iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015dabc/*=pi*/);
                            if (iVar1 == 0) {
                              uVar6 = 0x737a;
                              iVar4 = 0;
                            }
                            else {
                              FUN_00026bb0/*=Py_DECREF*/(iVar3);
                              iVar3 = PyNumber_Multiply(DAT_0015d0b4,iVar1);
                              if (iVar3 == 0) {
                                uVar6 = 0x737d;
                                iVar4 = 0;
                              }
                              else {
                                FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                iVar7 = *(int *)(iVar7 + 8);
                                if (iVar7 == 0) {
                                  uVar6 = 0x7380;
                                  FUN_00026728(&DAT_00141cf8);
                                  iVar1 = 0;
                                  iVar4 = 0;
                                }
                                else {
                                  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar7,DAT_0015daa8/*=gas_calr*/);
                                  if (iVar1 == 0) {
                                    uVar6 = 0x7381;
                                    iVar4 = 0;
                                  }
                                  else {
                                    iVar4 = PyNumber_Power(iVar1,DAT_0015d0b4,puVar5);
                                    if (iVar4 == 0) {
                                      uVar6 = 0x7383;
                                    }
                                    else {
                                      FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                      iVar1 = PyNumber_Multiply(iVar3,iVar4);
                                      if (iVar1 == 0) {
                                        uVar6 = 0x7386;
                                      }
                                      else {
                                        FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                        FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                        iVar7 = PyNumber_TrueDivide(iVar2,iVar1);
                                        if (iVar7 != 0) {
                                          FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                          FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                          return iVar7;
                                        }
                                        uVar6 = 0x738a;
                                        iVar3 = 0;
                                        iVar4 = 0;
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
              }
            }
          }
        }
      }
    }
  }
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.__init__.lambda3",uVar6,0x369,
               "klippy/extras/prtouch_v3_wrapper.py");
  return 0;
}


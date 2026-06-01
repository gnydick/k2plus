/* FUN_000b6ba0 @ 000b6ba0 */

undefined * FUN_000b6ba0(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined *puVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  int local_48;
  code *local_44;
  int local_40;
  
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d310/*=config*/);
  if (iVar1 == 0) {
    uVar6 = 0x3d1a;
    uVar10 = 0x144;
    iVar5 = 0;
    iVar8 = 0;
    iVar2 = 0;
    iVar3 = 0;
    iVar4 = 0;
    local_48 = 0;
    local_44 = (code *)0x0;
    local_40 = 0;
  }
  else {
    iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015e6dc/*=getfloat*/);
    if (iVar2 == 0) {
      uVar6 = 0x3d1c;
      uVar10 = 0x144;
      iVar5 = 0;
      iVar8 = 0;
      iVar3 = 0;
      iVar4 = 0;
      local_48 = 0;
      local_44 = (code *)0x0;
      local_40 = 0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
      iVar1 = PyDict_New();
      if (iVar1 == 0) {
        uVar6 = 0x3d1f;
        uVar10 = 0x144;
        iVar5 = 0;
        iVar8 = 0;
        iVar3 = 0;
        iVar4 = 0;
        local_48 = 0;
        local_44 = (code *)0x0;
        local_40 = 0;
      }
      else {
        iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
        if (iVar3 == 0) {
          uVar6 = 0x3d21;
          uVar10 = 0x144;
          iVar5 = 0;
          iVar8 = 0;
          iVar4 = 0;
          local_48 = 0;
          local_44 = (code *)0x0;
          local_40 = 0;
        }
        else {
          iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015e040/*=pres*/);
          if (iVar4 == 0) {
            uVar6 = 0x3d23;
            uVar10 = 0x144;
            iVar5 = 0;
            iVar8 = 0;
            local_48 = 0;
            local_44 = (code *)0x0;
            local_40 = 0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(iVar3);
            iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar4,DAT_0015e150/*=acq_tkms*/);
            if (iVar3 == 0) {
              uVar6 = 0x3d26;
              uVar10 = 0x144;
              iVar5 = 0;
              iVar8 = 0;
              local_48 = 0;
              local_44 = (code *)0x0;
              local_40 = 0;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(iVar4);
              iVar4 = FUN_000abbb0(0,iVar3,DAT_0015db20);
              if (iVar4 == 0) {
                uVar6 = 0x3d29;
                uVar10 = 0x144;
                iVar5 = 0;
                iVar8 = 0;
                local_48 = 0;
                local_44 = (code *)0x0;
                local_40 = 0;
              }
              else {
                FUN_00026bb0/*=Py_DECREF*/(iVar3);
                iVar5 = PyDict_SetItem(iVar1,DAT_0015d13c/*=default*/,iVar4);
                if (iVar5 < 0) {
                  iVar5 = 0;
                  uVar6 = 0x3d2c;
                  local_48 = 0;
                  uVar10 = 0x144;
                  local_44 = (code *)0x0;
                  iVar8 = 0;
                  local_40 = 0;
                  iVar3 = 0;
                }
                else {
                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                  iVar5 = PyDict_SetItem(iVar1,DAT_0015e998/*=minval*/,DAT_0015db2c);
                  if (iVar5 < 0) {
                    iVar5 = 0;
                    uVar6 = 0x3d2e;
                    local_48 = 0;
                    uVar10 = 0x144;
                    local_44 = (code *)0x0;
                    iVar8 = 0;
                    local_40 = 0;
                    iVar4 = 0;
                    iVar3 = 0;
                  }
                  else {
                    iVar5 = PyDict_SetItem(iVar1,DAT_0015e99c/*=maxval*/,DAT_0015cca8);
                    if (iVar5 < 0) {
                      iVar5 = 0;
                      uVar6 = 0x3d2f;
                      local_48 = 0;
                      uVar10 = 0x144;
                      local_44 = (code *)0x0;
                      iVar8 = 0;
                      local_40 = 0;
                      iVar4 = 0;
                      iVar3 = 0;
                    }
                    else {
                      iVar4 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar2,DAT_0015cd74,iVar1);
                      if (iVar4 == 0) {
                        uVar6 = 0x3d30;
                        uVar10 = 0x144;
                        iVar5 = 0;
                        iVar8 = 0;
                        iVar3 = 0;
                        local_48 = 0;
                        local_44 = (code *)0x0;
                        local_40 = 0;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(iVar2);
                        FUN_00026bb0/*=Py_DECREF*/(iVar1);
                        iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e150/*=acq_tkms*/,iVar4);
                        if (iVar1 < 0) {
                          iVar5 = 0;
                          uVar6 = 0x3d34;
                          local_48 = 0;
                          uVar10 = 0x144;
                          local_44 = (code *)0x0;
                          iVar8 = 0;
                          local_40 = 0;
                          iVar3 = 0;
                          iVar2 = 0;
                          iVar1 = 0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(iVar4);
                          iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
                          if (iVar1 == 0) {
                            uVar6 = 0x3d3e;
                            uVar10 = 0x145;
                            iVar5 = 0;
                            iVar8 = 0;
                            iVar2 = 0;
                            iVar3 = 0;
                            iVar4 = 0;
                            local_48 = 0;
                            local_44 = (code *)0x0;
                            local_40 = 0;
                          }
                          else {
                            iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015e1d4/*=get_constant_float*/);
                            if (iVar2 == 0) {
                              uVar6 = 0x3d40;
                              uVar10 = 0x145;
                              iVar5 = 0;
                              iVar8 = 0;
                              iVar3 = 0;
                              iVar4 = 0;
                              local_48 = 0;
                              local_44 = (code *)0x0;
                              local_40 = 0;
                            }
                            else {
                              FUN_00026bb0/*=Py_DECREF*/(iVar1);
                              iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
                              if ((iVar1 == 0) || (iVar1 = *(int *)(iVar2 + 0xc), iVar1 == 0)) {
                                iVar1 = 0;
                                iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar2,DAT_0015e1d8/*=CLOCK_FREQ*/);
                              }
                              else {
                                iVar5 = *(int *)(iVar2 + 8);
                                FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                iVar4 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar5,iVar1,DAT_0015e1d8/*=CLOCK_FREQ*/);
                                iVar2 = iVar5;
                              }
                              FUN_00027104/*=Py_XDECREF*/(iVar1);
                              if (iVar4 == 0) {
                                uVar6 = 0x3d4f;
                                uVar10 = 0x145;
                                iVar5 = 0;
                                iVar1 = 0;
                                iVar8 = 0;
                                iVar3 = 0;
                                local_48 = 0;
                                local_44 = (code *)0x0;
                                local_40 = 0;
                              }
                              else {
                                FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e138/*=mcu_freq*/,iVar4);
                                if (iVar1 < 0) {
                                  iVar5 = 0;
                                  uVar6 = 0x3d52;
                                  local_48 = 0;
                                  uVar10 = 0x145;
                                  local_44 = (code *)0x0;
                                  iVar8 = 0;
                                  local_40 = 0;
                                  iVar3 = 0;
                                  iVar2 = 0;
                                  iVar1 = 0;
                                }
                                else {
                                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e098/*=printer*/);
                                  if (iVar2 == 0) {
                                    uVar6 = 0x3d5c;
                                    uVar10 = 0x146;
                                    iVar5 = 0;
                                    iVar1 = 0;
                                    iVar8 = 0;
                                    iVar3 = 0;
                                    iVar4 = 0;
                                    local_48 = 0;
                                    local_44 = (code *)0x0;
                                    local_40 = 0;
                                  }
                                  else {
                                    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e108/*=lookup_object*/);
                                    if (iVar1 == 0) {
                                      uVar6 = 0x3d5e;
                                      uVar10 = 0x146;
                                      iVar5 = 0;
                                      iVar8 = 0;
                                      iVar3 = 0;
                                      iVar4 = 0;
                                      local_48 = 0;
                                      local_44 = (code *)0x0;
                                      local_40 = 0;
                                    }
                                    else {
                                      FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),&PyMethod_Type
                                                          );
                                      if ((iVar5 == 0) ||
                                         (iVar5 = *(int *)(iVar1 + 0xc), iVar5 == 0)) {
                                        iVar5 = 0;
                                        iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar1,DAT_0015dd04/*=toolhead*/);
                                      }
                                      else {
                                        iVar8 = *(int *)(iVar1 + 8);
                                        FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                        FUN_00027a8c/*=Py_INCREF*/(iVar8);
                                        FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                        iVar4 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar8,iVar5,DAT_0015dd04/*=toolhead*/);
                                        iVar1 = iVar8;
                                      }
                                      FUN_00027104/*=Py_XDECREF*/(iVar5);
                                      if (iVar4 == 0) {
                                        uVar6 = 0x3d6d;
                                        uVar10 = 0x146;
                                        iVar5 = 0;
                                        iVar8 = 0;
                                        iVar2 = 0;
                                        iVar3 = 0;
                                        local_48 = 0;
                                        local_44 = (code *)0x0;
                                        local_40 = 0;
                                      }
                                      else {
                                        FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                        iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/,iVar4);
                                        if (iVar1 < 0) {
                                          iVar5 = 0;
                                          uVar6 = 0x3d70;
                                          local_48 = 0;
                                          uVar10 = 0x146;
                                          local_44 = (code *)0x0;
                                          iVar8 = 0;
                                          local_40 = 0;
                                          iVar3 = 0;
                                          iVar2 = 0;
                                          iVar1 = 0;
                                        }
                                        else {
                                          FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                          iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
                                          if (iVar2 == 0) {
                                            uVar6 = 0x3d7a;
                                            uVar10 = 0x147;
                                            iVar5 = 0;
                                            iVar1 = 0;
                                            iVar8 = 0;
                                            iVar3 = 0;
                                            iVar4 = 0;
                                            local_48 = 0;
                                            local_44 = (code *)0x0;
                                            local_40 = 0;
                                          }
                                          else {
                                            iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015eb08/*=get_kinematics*/);
                                            if (iVar3 == 0) {
                                              uVar6 = 0x3d7c;
                                              uVar10 = 0x147;
                                              iVar5 = 0;
                                              iVar1 = 0;
                                              iVar8 = 0;
                                              iVar4 = 0;
                                              local_48 = 0;
                                              local_44 = (code *)0x0;
                                              local_40 = 0;
                                            }
                                            else {
                                              FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                              iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),
                                                                   &PyMethod_Type);
                                              if ((iVar1 == 0) ||
                                                 (iVar5 = *(int *)(iVar3 + 0xc), iVar5 == 0)) {
                                                iVar5 = 0;
                                                iVar1 = FUN_0004adcc(iVar3);
                                              }
                                              else {
                                                iVar8 = *(int *)(iVar3 + 8);
                                                FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                                FUN_00027a8c/*=Py_INCREF*/(iVar8);
                                                FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                iVar1 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar8,iVar5);
                                                iVar3 = iVar8;
                                              }
                                              FUN_00027104/*=Py_XDECREF*/(iVar5);
                                              if (iVar1 == 0) {
                                                uVar6 = 0x3d8b;
                                                uVar10 = 0x147;
                                                iVar5 = 0;
                                                iVar8 = 0;
                                                iVar2 = 0;
                                                iVar4 = 0;
                                                local_48 = 0;
                                                local_44 = (code *)0x0;
                                                local_40 = 0;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015eb0c/*=get_steppers*/);
                                                if (iVar3 == 0) {
                                                  uVar6 = 0x3d8e;
                                                  uVar10 = 0x147;
                                                  iVar5 = 0;
                                                  iVar8 = 0;
                                                  iVar2 = 0;
                                                  iVar4 = 0;
                                                  local_48 = 0;
                                                  local_44 = (code *)0x0;
                                                  local_40 = 0;
                                                }
                                                else {
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),
                                                                       &PyMethod_Type);
                                                  if ((iVar1 == 0) ||
                                                     (iVar1 = *(int *)(iVar3 + 0xc), iVar1 == 0)) {
                                                    iVar1 = 0;
                                                    iVar4 = FUN_0004adcc(iVar3);
                                                  }
                                                  else {
                                                    iVar5 = *(int *)(iVar3 + 8);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                    iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar5,iVar1);
                                                    iVar3 = iVar5;
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(iVar1);
                                                  if (iVar4 != 0) {
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                    uVar6 = *(undefined4 *)(iVar4 + 4);
                                                    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar6,&PyList_Type);
                                                    if ((iVar1 == 0) &&
                                                       (iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar6,&PyTuple_Type),
                                                       iVar1 == 0)) {
                                                      iVar3 = PyObject_GetIter(iVar4);
                                                      if (iVar3 == 0) {
                                                        uVar6 = 0x3da4;
                                                        uVar10 = 0x147;
                                                        iVar5 = 0;
                                                        iVar1 = 0;
                                                        iVar8 = 0;
                                                        iVar2 = 0;
                                                        local_48 = 0;
                                                        local_44 = (code *)0x0;
                                                        local_40 = 0;
                                                        goto LAB_000b7f4c;
                                                      }
                                                      local_44 = *(code **)(*(int *)(iVar3 + 4) +
                                                                           0x70);
                                                      if (local_44 == (code *)0x0) {
                                                        uVar6 = 0x3da6;
                                                        uVar10 = 0x147;
                                                        iVar5 = 0;
                                                        iVar1 = 0;
                                                        iVar8 = 0;
                                                        iVar2 = 0;
                                                        local_48 = 0;
                                                        local_44 = (code *)0x0;
                                                        local_40 = 0;
                                                        goto LAB_000b7f4c;
                                                      }
                                                      iVar8 = -1;
                                                    }
                                                    else {
                                                      FUN_00027a8c/*=Py_INCREF*/(iVar4);
                                                      local_44 = (code *)0x0;
                                                      iVar8 = 0;
                                                      iVar3 = iVar4;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                    local_40 = 0;
LAB_000b7074:
                                                    if (local_44 == (code *)0x0) {
                                                      iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                            (iVar3 + 4),&PyList_Type
                                                                          );
                                                      if (iVar1 == 0) {
                                                        if (*(int *)(iVar3 + 8) <= iVar8)
                                                        goto LAB_000b7570;
                                                        iVar9 = *(int *)(iVar3 + iVar8 * 4 + 0xc);
                                                      }
                                                      else {
                                                        if (*(int *)(iVar3 + 8) <= iVar8)
                                                        goto LAB_000b7570;
                                                        iVar9 = *(int *)(*(int *)(iVar3 + 0xc) +
                                                                        iVar8 * 4);
                                                      }
                                                      iVar8 = iVar8 + 1;
                                                      FUN_00027a8c/*=Py_INCREF*/(iVar9);
                                                    }
                                                    else {
                                                      iVar9 = (*local_44)(iVar3);
                                                      if (iVar9 == 0) {
                                                        iVar1 = PyErr_Occurred();
                                                        if (iVar1 == 0) goto LAB_000b7570;
                                                        iVar1 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar1,
                                                  PyExc_StopIteration);
                                                  if (iVar1 == 0) {
                                                    uVar6 = 0x3dc2;
                                                    uVar10 = 0x147;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = iVar9;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  PyErr_Clear();
LAB_000b7570:
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015ea44/*=stp_base*/);
                                                  if (iVar3 == 0) {
                                                    uVar6 = 0x3e60;
                                                    uVar10 = 0x14b;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e16c/*=steppers*/);
                                                  if (iVar2 == 0) {
                                                    uVar6 = 0x3e62;
                                                    uVar10 = 0x14b;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar1 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar2,2,0);
                                                  if (iVar1 == 0) {
                                                    uVar6 = 0x3e64;
                                                    uVar10 = 0x14b;
                                                    iVar5 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar1,DAT_0015ea48/*=get_step_dist*/);
                                                  if (iVar2 == 0) {
                                                    uVar6 = 0x3e67;
                                                    uVar10 = 0x14b;
                                                    iVar5 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),
                                                                       &PyMethod_Type);
                                                  if ((iVar1 == 0) ||
                                                     (iVar1 = *(int *)(iVar2 + 0xc), iVar1 == 0)) {
                                                    iVar1 = 0;
                                                    iVar4 = FUN_0004adcc(iVar2);
                                                  }
                                                  else {
                                                    iVar5 = *(int *)(iVar2 + 8);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar1);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                    iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar5,iVar1);
                                                    iVar2 = iVar5;
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(iVar1);
                                                  if (iVar4 == 0) {
                                                    uVar6 = 0x3e76;
                                                    uVar10 = 0x14b;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  iVar2 = PyNumber_Multiply(iVar3,iVar4);
                                                  if (iVar2 == 0) {
                                                    uVar6 = 0x3e79;
                                                    uVar10 = 0x14b;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                  iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e134/*=per_step_mm*/,iVar2);
                                                  if (iVar1 < 0) {
                                                    iVar5 = 0;
                                                    uVar6 = 0x3e7d;
                                                    local_48 = 0;
                                                    uVar10 = 0x14b;
                                                    local_44 = (code *)0x0;
                                                    iVar8 = 0;
                                                    iVar3 = 0;
                                                    iVar1 = 0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
                                                  if (iVar4 == 0) {
                                                    uVar6 = 0x3e87;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    iVar3 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar4,DAT_0015e1ec/*=add_config_cmd*/);
                                                  if (iVar3 == 0) {
                                                    uVar6 = 0x3e89;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                  iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
                                                  if (iVar4 == 0) {
                                                    uVar6 = 0x3e8c;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  local_44 = (code *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,
                                                  DAT_0015e16c/*=steppers*/);
                                                  if (local_44 == (code *)0x0) {
                                                    uVar6 = 0x3e8e;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  local_48 = FUN_0002d990/*=__Pyx_GetItemInt*/(local_44,0);
                                                  if (local_48 == 0) {
                                                    uVar6 = 0x3e90;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_44);
                                                  local_44 = (code *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_48,
                                                  DAT_0015ea4c/*=get_oid*/);
                                                  if (local_44 == (code *)0x0) {
                                                    uVar6 = 0x3e93;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_48);
                                                  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                        ((int)local_44 + 4),
                                                                       &PyMethod_Type);
                                                  if ((iVar1 == 0) ||
                                                     (iVar5 = *(int *)((int)local_44 + 0xc),
                                                     iVar5 == 0)) {
                                                    iVar5 = 0;
                                                    iVar1 = FUN_0004adcc(local_44);
                                                  }
                                                  else {
                                                    iVar8 = *(int *)((int)local_44 + 8);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar8);
                                                    FUN_00026bb0/*=Py_DECREF*/(local_44);
                                                    iVar1 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar8,iVar5);
                                                    local_44 = (code *)iVar8;
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(iVar5);
                                                  if (iVar1 == 0) {
                                                    uVar6 = 0x3ea2;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_44);
                                                  local_48 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e16c/*=steppers*/);
                                                  if (local_48 == 0) {
                                                    uVar6 = 0x3ea5;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    local_44 = (code *)0x0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar8 = FUN_0002d990/*=__Pyx_GetItemInt*/(local_48,1,0);
                                                  if (iVar8 == 0) {
                                                    uVar6 = 0x3ea7;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar2 = 0;
                                                    local_44 = (code *)0x0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_48);
                                                  local_48 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar8,DAT_0015ea4c/*=get_oid*/);
                                                  if (local_48 == 0) {
                                                    uVar6 = 0x3eaa;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar2 = 0;
                                                    local_44 = (code *)0x0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar8);
                                                  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_48 + 4)
                                                                       ,&PyMethod_Type);
                                                  if ((iVar5 == 0) ||
                                                     (iVar5 = *(int *)(local_48 + 0xc), iVar5 == 0))
                                                  {
                                                    iVar5 = 0;
                                                    local_44 = (code *)FUN_0004adcc(local_48);
                                                  }
                                                  else {
                                                    iVar8 = *(int *)(local_48 + 8);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar8);
                                                    FUN_00026bb0/*=Py_DECREF*/(local_48);
                                                    local_44 = (code *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar8,iVar5);
                                                    local_48 = iVar8;
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(iVar5);
                                                  if (local_44 == (code *)0x0) {
                                                    uVar6 = 0x3eb9;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_48);
                                                  iVar8 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e16c/*=steppers*/);
                                                  if (iVar8 == 0) {
                                                    uVar6 = 0x3ebc;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar5 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar8,2,0);
                                                  if (iVar5 == 0) {
                                                    uVar6 = 0x3ebe;
                                                    uVar10 = 0x14d;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar8);
                                                  iVar8 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,DAT_0015ea4c/*=get_oid*/);
                                                  if (iVar8 == 0) {
                                                    uVar6 = 0x3ec1;
                                                    uVar10 = 0x14d;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar8 + 4),
                                                                       &PyMethod_Type);
                                                  if ((iVar5 == 0) ||
                                                     (iVar5 = *(int *)(iVar8 + 0xc), iVar5 == 0)) {
                                                    iVar5 = 0;
                                                    local_48 = FUN_0004adcc(iVar8);
                                                  }
                                                  else {
                                                    iVar2 = *(int *)(iVar8 + 8);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar8);
                                                    local_48 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar2,iVar5);
                                                    iVar8 = iVar2;
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(iVar5);
                                                  if (local_48 == 0) {
                                                    uVar6 = 0x3ed0;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar2 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar8);
                                                  iVar8 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e1e4/*=swap_pin*/);
                                                  if (iVar8 == 0) {
                                                    uVar6 = 0x3ed3;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar2 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar8 + 4),
                                                                       &PyDict_Type);
                                                  if (iVar5 == 0) {
                                                    iVar5 = PyObject_GetItem(iVar8,DAT_0015e1f0/*=pin*/);
                                                  }
                                                  else {
                                                    iVar5 = FUN_00029448();
                                                  }
                                                  if (iVar5 == 0) {
                                                    uVar6 = 0x3ed5;
                                                    uVar10 = 0x14d;
                                                    iVar2 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar8);
                                                  iVar8 = PyTuple_New(5);
                                                  if (iVar8 == 0) {
                                                    uVar6 = 0x3ed8;
                                                    uVar10 = 0x14d;
                                                    iVar2 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  *(int *)(iVar8 + 0xc) = iVar4;
                                                  *(code **)(iVar8 + 0x14) = local_44;
                                                  *(int *)(iVar8 + 0x10) = iVar1;
                                                  *(int *)(iVar8 + 0x18) = local_48;
                                                  *(int *)(iVar8 + 0x1c) = iVar5;
                                                  iVar1 = PyUnicode_Format(DAT_0015eb14/*=config_prtouch_step oid=%d oid_xstp=%d oid_ystp=%d oid_zs...*/,iVar8);
                                                  if (iVar1 == 0) {
                                                    uVar6 = 0x3ee9;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar8);
                                                  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar3 + 4),
                                                                       &PyMethod_Type);
                                                  if ((iVar5 == 0) ||
                                                     (iVar5 = *(int *)(iVar3 + 0xc), iVar5 == 0)) {
                                                    iVar5 = 0;
                                                    iVar8 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar3,iVar1);
                                                  }
                                                  else {
                                                    iVar2 = *(int *)(iVar3 + 8);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                    iVar8 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar2,iVar5,iVar1);
                                                    iVar3 = iVar2;
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(iVar5);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                  if (iVar8 == 0) {
                                                    uVar6 = 0x3ef9;
                                                    uVar10 = 0x14d;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar8);
                                                  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
                                                  if (iVar2 == 0) {
                                                    uVar6 = 0x3f05;
                                                    uVar10 = 0x14f;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar3 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e1fc/*=lookup_query_command*/);
                                                  if (iVar3 == 0) {
                                                    uVar6 = 0x3f07;
                                                    uVar10 = 0x14f;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  iVar2 = PyDict_New();
                                                  if (iVar2 == 0) {
                                                    uVar6 = 0x3f0a;
                                                    uVar10 = 0x14f;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
                                                  if (iVar5 == 0) {
                                                    uVar6 = 0x3f0c;
                                                    uVar10 = 0x14f;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar1 = PyDict_SetItem(iVar2,DAT_0015e048/*=oid*/,iVar5);
                                                  if (iVar1 < 0) {
                                                    iVar8 = 0;
                                                    uVar6 = 0x3f0e;
                                                    local_48 = 0;
                                                    uVar10 = 0x14f;
                                                    local_44 = (code *)0x0;
                                                    iVar1 = 0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                  iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar3,DAT_0015cd7c,iVar2);
                                                  if (iVar5 == 0) {
                                                    uVar6 = 0x3f10;
                                                    uVar10 = 0x14f;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e200/*=cmd_start*/,iVar5);
                                                  if (iVar1 < 0) {
                                                    iVar8 = 0;
                                                    uVar6 = 0x3f14;
                                                    local_48 = 0;
                                                    uVar10 = 0x14f;
                                                    local_44 = (code *)0x0;
                                                    iVar3 = 0;
                                                    iVar2 = 0;
                                                    iVar1 = 0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                  iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
                                                  if (iVar5 == 0) {
                                                    uVar6 = 0x3f1e;
                                                    uVar10 = 0x150;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    iVar3 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,DAT_0015e1fc/*=lookup_query_command*/);
                                                  if (iVar2 == 0) {
                                                    iVar8 = 0;
                                                    uVar6 = 0x3f20;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar3 = 0;
                                                    iVar1 = 0;
                                                    uVar10 = 0x150;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                  iVar5 = PyDict_New();
                                                  if (iVar5 == 0) {
                                                    uVar6 = 0x3f23;
                                                    uVar10 = 0x150;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar3 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
                                                  if (iVar3 == 0) {
                                                    uVar6 = 0x3f25;
                                                    uVar10 = 0x150;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar1 = PyDict_SetItem(iVar5,DAT_0015e048/*=oid*/,iVar3);
                                                  if (iVar1 < 0) {
                                                    iVar8 = 0;
                                                    uVar6 = 0x3f27;
                                                    local_48 = 0;
                                                    uVar10 = 0x150;
                                                    local_44 = (code *)0x0;
                                                    iVar1 = 0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                  iVar3 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar2,DAT_0015cd84,iVar5);
                                                  if (iVar3 == 0) {
                                                    uVar6 = 0x3f29;
                                                    uVar10 = 0x150;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                  iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e044/*=cmd_stop*/,iVar3);
                                                  if (iVar1 < 0) {
                                                    iVar5 = 0;
                                                    uVar6 = 0x3f2d;
                                                    local_48 = 0;
                                                    uVar10 = 0x150;
                                                    local_44 = (code *)0x0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    iVar1 = 0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
                                                  if (iVar3 == 0) {
                                                    uVar6 = 0x3f37;
                                                    uVar10 = 0x151;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015e1fc/*=lookup_query_command*/);
                                                  if (iVar5 == 0) {
                                                    uVar6 = 0x3f39;
                                                    uVar10 = 0x151;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                  iVar3 = PyDict_New();
                                                  if (iVar3 == 0) {
                                                    uVar6 = 0x3f3c;
                                                    uVar10 = 0x151;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
                                                  if (iVar2 == 0) {
                                                    uVar6 = 0x3f3e;
                                                    uVar10 = 0x151;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar1 = PyDict_SetItem(iVar3,DAT_0015e048/*=oid*/,iVar2);
                                                  if (iVar1 < 0) {
                                                    iVar8 = 0;
                                                    uVar6 = 0x3f40;
                                                    local_48 = 0;
                                                    uVar10 = 0x151;
                                                    local_44 = (code *)0x0;
                                                    iVar1 = 0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar5,DAT_0015cd90,iVar3);
                                                  if (iVar2 == 0) {
                                                    uVar6 = 0x3f42;
                                                    uVar10 = 0x151;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                  iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e168/*=cmd_read*/,iVar2);
                                                  if (iVar1 < 0) {
                                                    iVar5 = 0;
                                                    uVar6 = 0x3f46;
                                                    local_48 = 0;
                                                    uVar10 = 0x151;
                                                    local_44 = (code *)0x0;
                                                    iVar8 = 0;
                                                    iVar3 = 0;
                                                    iVar1 = 0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcfc/*=mcu*/);
                                                  if (iVar2 == 0) {
                                                    uVar6 = 0x3f50;
                                                    uVar10 = 0x152;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    iVar3 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar2,DAT_0015e1fc/*=lookup_query_command*/);
                                                  if (iVar3 == 0) {
                                                    uVar6 = 0x3f52;
                                                    uVar10 = 0x152;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  iVar2 = PyDict_New();
                                                  if (iVar2 == 0) {
                                                    uVar6 = 0x3f55;
                                                    uVar10 = 0x152;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
                                                  if (iVar5 == 0) {
                                                    uVar6 = 0x3f57;
                                                    uVar10 = 0x152;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar1 = PyDict_SetItem(iVar2,DAT_0015e048/*=oid*/,iVar5);
                                                  if (iVar1 < 0) {
                                                    iVar8 = 0;
                                                    uVar6 = 0x3f59;
                                                    local_48 = 0;
                                                    uVar10 = 0x152;
                                                    local_44 = (code *)0x0;
                                                    iVar1 = 0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                  iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar3,DAT_0015cd9c,iVar2);
                                                  if (iVar5 == 0) {
                                                    uVar6 = 0x3f5b;
                                                    uVar10 = 0x152;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  iVar1 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e084/*=cmd_cnt*/,iVar5);
                                                  if (iVar1 < 0) {
                                                    iVar8 = 0;
                                                    uVar6 = 0x3f5f;
                                                    local_48 = 0;
                                                    uVar10 = 0x152;
                                                    local_44 = (code *)0x0;
                                                    iVar2 = 0;
                                                    iVar1 = 0;
                                                    iVar3 = iVar8;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                  puVar7 = &_Py_NoneStruct;
                                                  FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                                                  goto LAB_000b7d68;
                                                  }
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(local_40);
                                                  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar9,DAT_0015eb10/*=is_active_axis*/);
                                                  local_40 = iVar9;
                                                  if (iVar2 == 0) {
                                                    uVar6 = 0x3dd2;
                                                    uVar10 = 0x148;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),
                                                                       &PyMethod_Type);
                                                  if ((iVar1 == 0) ||
                                                     (iVar5 = *(int *)(iVar2 + 0xc), iVar5 == 0)) {
                                                    iVar5 = 0;
                                                    iVar1 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar2,DAT_0015d318/*=x*/);
                                                  }
                                                  else {
                                                    iVar4 = *(int *)(iVar2 + 8);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar4);
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                    iVar1 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar4,iVar5,DAT_0015d318/*=x*/);
                                                    iVar2 = iVar4;
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(iVar5);
                                                  if (iVar1 == 0) {
                                                    uVar6 = 0x3de0;
                                                    uVar10 = 0x148;
                                                    iVar5 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar1);
                                                  if (iVar5 < 0) {
                                                    iVar5 = 0;
                                                    local_48 = 0;
                                                    uVar6 = 0x3de3;
                                                    local_44 = (code *)0x0;
                                                    uVar10 = 0x148;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                  if (iVar5 == 0) {
                                                    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e16c/*=steppers*/);
                                                    if (iVar1 == 0) {
                                                      uVar6 = 0x3de9;
                                                      uVar10 = 0x148;
                                                      iVar5 = 0;
                                                      iVar8 = 0;
                                                      iVar2 = 0;
                                                      local_48 = 0;
                                                      local_44 = (code *)0x0;
                                                      iVar4 = 0;
                                                      goto LAB_000b7f4c;
                                                    }
                                                    iVar4 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar1,0,0);
                                                    if (iVar4 == 0) {
                                                      uVar6 = 0x3deb;
                                                      uVar10 = 0x148;
                                                      iVar5 = 0;
                                                      iVar8 = 0;
                                                      iVar2 = 0;
                                                      local_48 = 0;
                                                      local_44 = (code *)0x0;
                                                      goto LAB_000b7f4c;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                  }
                                                  else {
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar9);
                                                    iVar4 = iVar9;
                                                  }
                                                  iVar5 = 0;
                                                  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e16c/*=steppers*/);
                                                  if (iVar2 == 0) {
                                                    uVar6 = 0x3df1;
                                                    uVar10 = 0x148;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar1 = FUN_0002d850(iVar2,0,iVar4,0,0);
                                                  if (iVar1 < 0) {
                                                    uVar6 = 0x3df3;
                                                    local_48 = 0;
                                                    uVar10 = 0x148;
                                                    local_44 = (code *)0x0;
                                                    iVar8 = 0;
                                                    iVar1 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar9,DAT_0015eb10/*=is_active_axis*/);
                                                  if (iVar1 == 0) {
                                                    uVar6 = 0x3dfe;
                                                    uVar10 = 0x149;
                                                    iVar5 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar1 + 4),
                                                                       &PyMethod_Type);
                                                  if ((iVar5 == 0) ||
                                                     (iVar5 = *(int *)(iVar1 + 0xc), iVar5 == 0)) {
                                                    iVar5 = 0;
                                                    iVar2 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar1,DAT_0015d580/*=y*/);
                                                  }
                                                  else {
                                                    iVar4 = *(int *)(iVar1 + 8);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar4);
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                    iVar2 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar4,iVar5,DAT_0015d580/*=y*/);
                                                    iVar1 = iVar4;
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(iVar5);
                                                  if (iVar2 == 0) {
                                                    uVar6 = 0x3e0c;
                                                    uVar10 = 0x149;
                                                    iVar5 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                  iVar1 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar2);
                                                  if (iVar1 < 0) {
                                                    iVar5 = 0;
                                                    local_48 = 0;
                                                    uVar6 = 0x3e0f;
                                                    local_44 = (code *)0x0;
                                                    uVar10 = 0x149;
                                                    iVar8 = 0;
                                                    iVar1 = 0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  if (iVar1 == 0) {
                                                    iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e16c/*=steppers*/);
                                                    if (iVar2 == 0) {
                                                      uVar6 = 0x3e15;
                                                      uVar10 = 0x149;
                                                      iVar5 = 0;
                                                      iVar1 = 0;
                                                      iVar8 = 0;
                                                      local_48 = 0;
                                                      local_44 = (code *)0x0;
                                                      iVar4 = 0;
                                                      goto LAB_000b7f4c;
                                                    }
                                                    iVar4 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar2,1,0);
                                                    if (iVar4 == 0) {
                                                      uVar6 = 0x3e17;
                                                      uVar10 = 0x149;
                                                      iVar5 = 0;
                                                      iVar1 = 0;
                                                      iVar8 = 0;
                                                      local_48 = 0;
                                                      local_44 = (code *)0x0;
                                                      goto LAB_000b7f4c;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  }
                                                  else {
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar9);
                                                    iVar4 = iVar9;
                                                  }
                                                  iVar5 = 0;
                                                  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e16c/*=steppers*/);
                                                  if (iVar1 == 0) {
                                                    uVar6 = 0x3e1d;
                                                    uVar10 = 0x149;
                                                    iVar5 = 0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar2 = FUN_0002d850(iVar1,1,iVar4,0,0);
                                                  if (iVar2 < 0) {
                                                    uVar6 = 0x3e1f;
                                                    local_48 = 0;
                                                    uVar10 = 0x149;
                                                    local_44 = (code *)0x0;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar9,DAT_0015eb10/*=is_active_axis*/);
                                                  if (iVar2 == 0) {
                                                    uVar6 = 0x3e2a;
                                                    uVar10 = 0x14a;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),
                                                                       &PyMethod_Type);
                                                  if ((iVar1 == 0) ||
                                                     (iVar5 = *(int *)(iVar2 + 0xc), iVar5 == 0)) {
                                                    iVar5 = 0;
                                                    iVar1 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar2,DAT_0015d6e0/*=z*/);
                                                  }
                                                  else {
                                                    iVar4 = *(int *)(iVar2 + 8);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar5);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar4);
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                    iVar1 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar4,iVar5,DAT_0015d6e0/*=z*/);
                                                    iVar2 = iVar4;
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(iVar5);
                                                  if (iVar1 == 0) {
                                                    uVar6 = 0x3e38;
                                                    uVar10 = 0x14a;
                                                    iVar5 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar1);
                                                  if (iVar5 < 0) {
                                                    iVar5 = 0;
                                                    local_48 = 0;
                                                    uVar6 = 0x3e3b;
                                                    local_44 = (code *)0x0;
                                                    uVar10 = 0x14a;
                                                    iVar8 = 0;
                                                    iVar2 = 0;
                                                    iVar4 = 0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                  if (iVar5 == 0) {
                                                    iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e16c/*=steppers*/);
                                                    if (iVar1 == 0) {
                                                      uVar6 = 0x3e41;
                                                      uVar10 = 0x14a;
                                                      iVar5 = 0;
                                                      iVar8 = 0;
                                                      iVar2 = 0;
                                                      local_48 = 0;
                                                      local_44 = (code *)0x0;
                                                      iVar4 = 0;
                                                      goto LAB_000b7f4c;
                                                    }
                                                    iVar4 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar1,2,0);
                                                    if (iVar4 == 0) {
                                                      uVar6 = 0x3e43;
                                                      uVar10 = 0x14a;
                                                      iVar5 = 0;
                                                      iVar8 = 0;
                                                      iVar2 = 0;
                                                      local_48 = 0;
                                                      local_44 = (code *)0x0;
                                                      goto LAB_000b7f4c;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar1);
                                                  }
                                                  else {
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar9);
                                                    iVar4 = iVar9;
                                                  }
                                                  iVar5 = 0;
                                                  iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e16c/*=steppers*/);
                                                  if (iVar2 == 0) {
                                                    uVar6 = 0x3e49;
                                                    uVar10 = 0x14a;
                                                    iVar5 = 0;
                                                    iVar1 = 0;
                                                    iVar8 = 0;
                                                    local_48 = 0;
                                                    local_44 = (code *)0x0;
                                                    goto LAB_000b7f4c;
                                                  }
                                                  iVar1 = FUN_0002d850(iVar2,2,iVar4,0,0);
                                                  if (iVar1 < 0) goto LAB_000b86c0;
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                  goto LAB_000b7074;
                                                  }
                                                  uVar6 = 0x3d9d;
                                                  uVar10 = 0x147;
                                                  iVar5 = 0;
                                                  iVar1 = 0;
                                                  iVar8 = 0;
                                                  iVar2 = 0;
                                                  local_48 = 0;
                                                  local_44 = (code *)0x0;
                                                  local_40 = 0;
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
          }
        }
      }
    }
  }
  goto LAB_000b7f4c;
LAB_000b86c0:
  uVar6 = 0x3e4b;
  local_48 = 0;
  uVar10 = 0x14a;
  local_44 = (code *)0x0;
  iVar1 = iVar5;
  iVar8 = iVar5;
LAB_000b7f4c:
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00027104/*=Py_XDECREF*/(local_44);
  FUN_00027104/*=Py_XDECREF*/(local_48);
  FUN_00027104/*=Py_XDECREF*/(iVar8);
  puVar7 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchStep.build_config",uVar6,uVar10,
               "klippy/extras/prtouch_v3_wrapper.py");
LAB_000b7d68:
  FUN_00027104/*=Py_XDECREF*/(local_40);
  return puVar7;
}


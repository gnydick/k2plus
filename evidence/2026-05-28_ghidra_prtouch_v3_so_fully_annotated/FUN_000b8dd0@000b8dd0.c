/* FUN_000b8dd0 @ 000b8dd0 */

/* WARNING: Type propagation algorithm not settling */

undefined * FUN_000b8dd0(undefined4 param_1,undefined4 param_2)

{
  int *******pppppppiVar1;
  int *******pppppppiVar2;
  int *******pppppppiVar3;
  int *******pppppppiVar4;
  int ******ppppppiVar5;
  int *******pppppppiVar6;
  int *******pppppppiVar7;
  int *******pppppppiVar8;
  int *******pppppppiVar9;
  int iVar10;
  int iVar11;
  int *******pppppppiVar12;
  int *******pppppppiVar13;
  int *****pppppiVar14;
  int *******pppppppiVar15;
  int ******ppppppiVar16;
  int *piVar17;
  int iVar18;
  undefined *puVar19;
  int *******pppppppiVar20;
  int *******pppppppiVar21;
  int *****pppppiVar22;
  undefined4 uVar23;
  undefined4 uVar24;
  int *******pppppppiVar25;
  int *******local_c4;
  int *******local_c0;
  int *******local_bc;
  int *******local_b8;
  int *******local_b4;
  int ******local_b0;
  int ******local_a4;
  int *******local_a0;
  int *******local_9c;
  int *******local_98;
  int *******local_94;
  int *******local_90;
  int local_8c;
  int *****local_80;
  int *******local_60;
  int *******local_5c;
  int *******local_58;
  int *******local_54;
  int *******local_50;
  int *******local_4c;
  int *******local_48;
  int *******local_44;
  int *******local_40;
  int *******local_3c;
  int *******local_38;
  int *******local_34;
  int *******local_30;
  int *******local_2c;
  
  pppppppiVar25 = (int *******)0x0;
  local_60 = (int *******)0x0;
  local_5c = (int *******)0x0;
  local_58 = (int *******)0x0;
  local_54 = (int *******)0x0;
  local_50 = (int *******)0x0;
  local_4c = (int *******)0x0;
  local_48 = (int *******)0x0;
  pppppppiVar4 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015e024/*=get_int*/);
  if (pppppppiVar4 == (int *******)0x0) {
    uVar23 = 0x514d;
    uVar24 = 0x1d2;
    pppppppiVar6 = (int *******)0x0;
    pppppppiVar9 = (int *******)0x0;
    local_a0 = (int *******)0x0;
    local_9c = (int *******)0x0;
    pppppppiVar25 = (int *******)0x0;
    local_c4 = (int *******)0x0;
    local_c0 = (int *******)0x0;
    local_bc = (int *******)0x0;
    local_b8 = (int *******)0x0;
    local_b4 = (int *******)0x0;
    local_b0 = (int ******)0x0;
    local_a4 = (int ******)0x0;
  }
  else {
    local_a4 = (int ******)FUN_000269c4/*=__Pyx_PyObject_Call*/(pppppppiVar4,DAT_0015ce3c,0);
    if (local_a4 == (int ******)0x0) {
      uVar23 = 0x514f;
      uVar24 = 0x1d2;
      pppppppiVar6 = (int *******)0x0;
      pppppppiVar9 = (int *******)0x0;
      local_a0 = (int *******)0x0;
      local_9c = (int *******)0x0;
      pppppppiVar25 = (int *******)0x0;
      local_c4 = (int *******)0x0;
      local_c0 = (int *******)0x0;
      local_bc = (int *******)0x0;
      local_b8 = (int *******)0x0;
      local_b4 = (int *******)0x0;
      local_b0 = (int ******)0x0;
      local_60 = (int *******)0x0;
    }
    else {
      local_60 = (int *******)local_a4;
      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
      local_60 = (int *******)0x0;
      ppppppiVar5 = (int ******)FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_a4);
      if ((int)ppppppiVar5 < 0) {
        local_bc = (int *******)0x0;
        uVar23 = 0x515c;
        local_b0 = (int ******)0x0;
        uVar24 = 0x1d3;
        local_b4 = (int *******)0x0;
        pppppppiVar9 = (int *******)0x0;
        local_b8 = (int *******)0x0;
        pppppppiVar4 = (int *******)0x0;
        local_c4 = (int *******)0x0;
        local_9c = (int *******)0x0;
        local_c0 = (int *******)0x0;
        local_a0 = (int *******)0x0;
        pppppppiVar6 = (int *******)0x0;
      }
      else if (ppppppiVar5 == (int ******)0x0) {
        pppppppiVar25 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e044/*=cmd_stop*/);
        local_54 = pppppppiVar25;
        if (pppppppiVar25 == (int *******)0x0) {
          uVar23 = 0x526e;
          uVar24 = 0x1d8;
          pppppppiVar6 = (int *******)0x0;
          pppppppiVar4 = (int *******)0x0;
          pppppppiVar9 = (int *******)0x0;
          local_a0 = (int *******)0x0;
          local_9c = (int *******)0x0;
          pppppppiVar25 = (int *******)0x0;
          local_c4 = (int *******)0x0;
          local_c0 = (int *******)0x0;
          local_bc = (int *******)0x0;
          local_b8 = (int *******)0x0;
          local_b4 = (int *******)0x0;
          local_b0 = (int ******)0x0;
        }
        else {
          pppppppiVar4 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar25,DAT_0015e014/*=send*/);
          local_5c = pppppppiVar4;
          if (pppppppiVar4 == (int *******)0x0) {
            uVar23 = 0x5270;
            uVar24 = 0x1d8;
            pppppppiVar6 = (int *******)0x0;
            pppppppiVar4 = (int *******)0x0;
            pppppppiVar9 = (int *******)0x0;
            local_a0 = (int *******)0x0;
            local_9c = (int *******)0x0;
            pppppppiVar25 = (int *******)0x0;
            local_c4 = (int *******)0x0;
            local_c0 = (int *******)0x0;
            local_bc = (int *******)0x0;
            local_b8 = (int *******)0x0;
            local_b4 = (int *******)0x0;
            local_b0 = (int ******)0x0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
            pppppppiVar25 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
            local_54 = pppppppiVar25;
            if (pppppppiVar25 == (int *******)0x0) {
              uVar23 = 0x5273;
              uVar24 = 0x1d8;
              pppppppiVar6 = (int *******)0x0;
              pppppppiVar4 = (int *******)0x0;
              pppppppiVar9 = (int *******)0x0;
              local_a0 = (int *******)0x0;
              local_9c = (int *******)0x0;
              pppppppiVar25 = (int *******)0x0;
              local_c4 = (int *******)0x0;
              local_c0 = (int *******)0x0;
              local_bc = (int *******)0x0;
              local_b8 = (int *******)0x0;
              local_b4 = (int *******)0x0;
              local_b0 = (int ******)0x0;
            }
            else {
              iVar10 = PyList_New(1);
              if (iVar10 == 0) {
                uVar23 = 0x5275;
                uVar24 = 0x1d8;
                pppppppiVar6 = (int *******)0x0;
                pppppppiVar4 = (int *******)0x0;
                pppppppiVar9 = (int *******)0x0;
                local_a0 = (int *******)0x0;
                local_9c = (int *******)0x0;
                pppppppiVar25 = (int *******)0x0;
                local_c4 = (int *******)0x0;
                local_c0 = (int *******)0x0;
                local_bc = (int *******)0x0;
                local_b8 = (int *******)0x0;
                local_b4 = (int *******)0x0;
                local_b0 = (int ******)0x0;
              }
              else {
                **(int **)(iVar10 + 0xc) = (int)pppppppiVar25;
                local_54 = (int *******)ppppppiVar5;
                iVar11 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar4[1],&PyMethod_Type);
                if ((iVar11 != 0) &&
                   (local_54 = (int *******)pppppppiVar4[3], local_54 != (int *******)0x0)) {
                  pppppppiVar25 = (int *******)pppppppiVar4[2];
                  FUN_00027a8c/*=Py_INCREF*/();
                  FUN_00027a8c/*=Py_INCREF*/(pppppppiVar25);
                  local_5c = pppppppiVar25;
                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                }
                pppppppiVar4 = local_54;
                pppppppiVar25 = local_5c;
                if (local_54 == (int *******)0x0) {
                  iVar11 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_5c,iVar10);
                }
                else {
                  iVar11 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_5c,local_54,iVar10);
                }
                FUN_00027104/*=Py_XDECREF*/(pppppppiVar4);
                local_54 = (int *******)0x0;
                FUN_00026bb0/*=Py_DECREF*/(iVar10);
                if (iVar11 == 0) {
                  uVar23 = 0x5287;
                  uVar24 = 0x1d8;
                  pppppppiVar6 = (int *******)0x0;
                  pppppppiVar4 = (int *******)0x0;
                  pppppppiVar9 = (int *******)0x0;
                  local_a0 = (int *******)0x0;
                  local_9c = (int *******)0x0;
                  pppppppiVar25 = (int *******)0x0;
                  local_c4 = (int *******)0x0;
                  local_c0 = (int *******)0x0;
                  local_bc = (int *******)0x0;
                  local_b8 = (int *******)0x0;
                  local_b4 = (int *******)0x0;
                  local_b0 = (int ******)0x0;
                }
                else {
                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                  local_5c = (int *******)0x0;
                  FUN_00026bb0/*=Py_DECREF*/(iVar11);
                  pppppppiVar9 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                  if (pppppppiVar9 == (int *******)0x0) {
                    uVar23 = 0x5293;
                    uVar24 = 0x1d9;
                    pppppppiVar6 = (int *******)0x0;
                    pppppppiVar4 = (int *******)0x0;
                    local_a0 = (int *******)0x0;
                    local_9c = (int *******)0x0;
                    pppppppiVar25 = (int *******)0x0;
                    local_c4 = (int *******)0x0;
                    local_c0 = (int *******)0x0;
                    local_bc = (int *******)0x0;
                    local_b8 = (int *******)0x0;
                    local_b4 = (int *******)0x0;
                    local_b0 = (int ******)0x0;
                  }
                  else {
                    pppppppiVar25 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar9,DAT_0015e040/*=pres*/);
                    local_5c = pppppppiVar25;
                    if (pppppppiVar25 == (int *******)0x0) {
                      uVar23 = 0x5295;
                      uVar24 = 0x1d9;
                      pppppppiVar6 = (int *******)0x0;
                      pppppppiVar4 = (int *******)0x0;
                      local_a0 = (int *******)0x0;
                      local_9c = (int *******)0x0;
                      pppppppiVar25 = (int *******)0x0;
                      local_c4 = (int *******)0x0;
                      local_c0 = (int *******)0x0;
                      local_bc = (int *******)0x0;
                      local_b8 = (int *******)0x0;
                      local_b4 = (int *******)0x0;
                      local_b0 = (int ******)0x0;
                    }
                    else {
                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar9);
                      pppppppiVar9 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar25,DAT_0015e1b8/*=sen_cout*/);
                      if (pppppppiVar9 == (int *******)0x0) {
                        uVar23 = 0x5298;
                        uVar24 = 0x1d9;
                        pppppppiVar6 = (int *******)0x0;
                        pppppppiVar4 = (int *******)0x0;
                        local_a0 = (int *******)0x0;
                        local_9c = (int *******)0x0;
                        pppppppiVar25 = (int *******)0x0;
                        local_c4 = (int *******)0x0;
                        local_c0 = (int *******)0x0;
                        local_bc = (int *******)0x0;
                        local_b8 = (int *******)0x0;
                        local_b4 = (int *******)0x0;
                        local_b0 = (int ******)0x0;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                        pppppppiVar25 = (int *******)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,pppppppiVar9);
                        local_5c = pppppppiVar25;
                        if (pppppppiVar25 != (int *******)0x0) {
                          FUN_00026bb0/*=Py_DECREF*/(pppppppiVar9);
                          ppppppiVar5 = pppppppiVar25[1];
                          iVar10 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,&PyList_Type);
                          if ((iVar10 == 0) &&
                             (iVar10 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,&PyTuple_Type), iVar10 == 0)) {
                            pppppppiVar9 = (int *******)PyObject_GetIter(pppppppiVar25);
                            if (pppppppiVar9 == (int *******)0x0) {
                              uVar23 = 0x52a2;
                              uVar24 = 0x1d9;
                              pppppppiVar6 = (int *******)0x0;
                              pppppppiVar4 = (int *******)0x0;
                              local_a0 = (int *******)0x0;
                              local_9c = (int *******)0x0;
                              pppppppiVar25 = (int *******)0x0;
                              local_c4 = (int *******)0x0;
                              local_c0 = (int *******)0x0;
                              local_bc = (int *******)0x0;
                              local_b8 = (int *******)0x0;
                              local_b4 = (int *******)0x0;
                              local_b0 = (int ******)0x0;
                              goto LAB_000b9b14;
                            }
                            local_80 = pppppppiVar9[1][0x1c];
                            if (local_80 == (int *****)0x0) {
                              uVar23 = 0x52a4;
                              uVar24 = 0x1d9;
                              pppppppiVar6 = (int *******)0x0;
                              pppppppiVar4 = (int *******)0x0;
                              local_a0 = (int *******)0x0;
                              local_9c = (int *******)0x0;
                              pppppppiVar25 = (int *******)0x0;
                              local_c4 = (int *******)0x0;
                              local_c0 = (int *******)0x0;
                              local_bc = (int *******)0x0;
                              local_b8 = (int *******)0x0;
                              local_b4 = (int *******)0x0;
                              local_b0 = (int ******)0x0;
                              goto LAB_000b9b14;
                            }
                            local_8c = -1;
                          }
                          else {
                            FUN_00027a8c/*=Py_INCREF*/(pppppppiVar25);
                            local_80 = (int *****)0x0;
                            local_8c = 0;
                            pppppppiVar9 = pppppppiVar25;
                          }
                          FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                          local_5c = (int *******)0x0;
                          local_bc = (int *******)0x0;
                          local_90 = (int *******)0x0;
                          local_94 = (int *******)0x0;
                          local_98 = (int *******)0x0;
                          local_c0 = (int *******)0x0;
                          local_9c = (int *******)0x0;
                          local_a0 = (int *******)0x0;
                          pppppppiVar6 = (int *******)0x0;
                          pppppppiVar8 = (int *******)(int ******)0x0;
LAB_000b99f8:
                          local_b0 = (int ******)pppppppiVar8;
                          if (local_80 == (int *****)0x0) {
                            iVar10 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar9[1],&PyList_Type);
                            if (iVar10 == 0) {
                              if ((int)pppppppiVar9[2] <= local_8c) goto LAB_000b9c24;
                              local_5c = (int *******)pppppppiVar9[local_8c + 3];
                            }
                            else {
                              if ((int)pppppppiVar9[2] <= local_8c) goto LAB_000b9c24;
                              local_5c = (int *******)pppppppiVar9[3][local_8c];
                            }
                            FUN_00027a8c/*=Py_INCREF*/();
                            local_8c = local_8c + 1;
                          }
                          else {
                            local_5c = (int *******)(*(code *)local_80)(pppppppiVar9);
                            if (local_5c == (int *******)0x0) {
                              iVar10 = PyErr_Occurred();
                              if (iVar10 == 0) goto LAB_000b9c24;
                              iVar10 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar10,PyExc_StopIteration);
                              if (iVar10 == 0) {
                                local_b4 = local_90;
                                uVar23 = 0x52c0;
                                uVar24 = 0x1d9;
                                local_b8 = local_94;
                                local_c4 = local_98;
                                pppppppiVar4 = (int *******)0x0;
                                pppppppiVar25 = (int *******)0x0;
                                goto LAB_000b9b14;
                              }
                              PyErr_Clear();
LAB_000b9c24:
                              FUN_00026bb0/*=Py_DECREF*/(pppppppiVar9);
LAB_000b96ec:
                              puVar19 = &_Py_NoneStruct;
                              FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                              local_b4 = local_90;
                              local_b8 = local_94;
                              local_c4 = local_98;
                              local_b0 = (int ******)pppppppiVar8;
                              goto LAB_000b9734;
                            }
                          }
                          pppppppiVar7 = local_5c;
                          FUN_00027104/*=Py_XDECREF*/(pppppppiVar6);
                          pppppppiVar25 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/);
                          pppppppiVar6 = pppppppiVar7;
                          local_5c = pppppppiVar25;
                          if (pppppppiVar25 == (int *******)0x0) {
                            uVar23 = 0x52d0;
                            local_b4 = local_90;
                            uVar24 = 0x1da;
                            local_b8 = local_94;
                            local_c4 = local_98;
                            pppppppiVar4 = (int *******)0x0;
                            pppppppiVar25 = (int *******)0x0;
                          }
                          else {
                            pppppppiVar4 = (int *******)FUN_0002e468(pppppppiVar25,pppppppiVar7);
                            if (pppppppiVar4 == (int *******)0x0) {
                              uVar23 = 0x52d2;
                              local_b4 = local_90;
                              uVar24 = 0x1da;
                              local_b8 = local_94;
                              local_c4 = local_98;
                              pppppppiVar25 = (int *******)0x0;
                            }
                            else {
                              FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                              local_5c = (int *******)0x0;
                              ppppppiVar5 = pppppppiVar4[1];
                              iVar10 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,&PyTuple_Type);
                              if ((iVar10 == 0) &&
                                 (iVar11 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,&PyList_Type), iVar11 == 0)) {
                                local_44 = (int *******)&local_5c;
                                local_40 = (int *******)&local_54;
                                local_3c = (int *******)&local_58;
                                local_38 = (int *******)&local_50;
                                local_34 = (int *******)&local_4c;
                                local_30 = (int *******)&local_48;
                                local_2c = (int *******)&local_60;
                                pppppppiVar13 = (int *******)PyObject_GetIter(pppppppiVar4);
                                pppppppiVar25 = pppppppiVar13;
                                if (pppppppiVar13 == (int *******)0x0) {
                                  uVar23 = 0x5305;
                                }
                                else {
                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                  pppppiVar22 = pppppppiVar13[1][0x1c];
                                  iVar10 = 0;
                                  do {
                                    pppppiVar14 = (int *****)(*(code *)pppppiVar22)(pppppppiVar13);
                                    if (pppppiVar14 == (int *****)0x0) {
                                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar13);
                                      iVar11 = FUN_00029ae4();
                                      if (iVar11 == 0) {
                                        FUN_0002662c(iVar10);
                                      }
                                      uVar23 = 0x5316;
                                      pppppppiVar4 = (int *******)0x0;
                                      pppppppiVar25 = (int *******)0x0;
                                      goto LAB_000ba0c0;
                                    }
                                    pppppppiVar4 = (int *******)(&local_44 + iVar10);
                                    iVar10 = iVar10 + 1;
                                    **pppppppiVar4 = pppppiVar14;
                                  } while (iVar10 != 7);
                                  uVar23 = (*(code *)pppppiVar22)(pppppppiVar13);
                                  iVar10 = FUN_00029b70(uVar23,7);
                                  if (-1 < iVar10) goto LAB_000b9cf0;
                                  uVar23 = 0x530e;
                                  pppppppiVar4 = (int *******)0x0;
                                }
LAB_000ba0c0:
                                uVar24 = 0x1da;
                                local_b4 = local_90;
                                local_b8 = local_94;
                                local_c4 = local_98;
                              }
                              else {
                                ppppppiVar5 = pppppppiVar4[2];
                                if (ppppppiVar5 == (int ******)0x7) {
                                  pppppppiVar25 = (int *******)pppppppiVar4[3];
                                  if (iVar10 == 0) {
                                    local_5c = (int *******)*pppppppiVar25;
                                    local_54 = (int *******)pppppppiVar25[1];
                                    local_58 = (int *******)pppppppiVar25[2];
                                    local_50 = (int *******)pppppppiVar25[3];
                                    local_4c = (int *******)pppppppiVar25[4];
                                    local_48 = (int *******)pppppppiVar25[5];
                                    local_60 = (int *******)pppppppiVar25[6];
                                  }
                                  else {
                                    local_54 = (int *******)pppppppiVar4[4];
                                    local_58 = (int *******)pppppppiVar4[5];
                                    local_50 = (int *******)pppppppiVar4[6];
                                    local_4c = (int *******)pppppppiVar4[7];
                                    local_48 = (int *******)pppppppiVar4[8];
                                    local_60 = (int *******)pppppppiVar4[9];
                                    local_5c = pppppppiVar25;
                                  }
                                  FUN_00027a8c/*=Py_INCREF*/(local_5c);
                                  FUN_00027a8c/*=Py_INCREF*/(local_54);
                                  FUN_00027a8c/*=Py_INCREF*/(local_58);
                                  FUN_00027a8c/*=Py_INCREF*/(local_50);
                                  FUN_00027a8c/*=Py_INCREF*/(local_4c);
                                  FUN_00027a8c/*=Py_INCREF*/(local_48);
                                  FUN_00027a8c/*=Py_INCREF*/(local_60);
                                  pppppppiVar13 = pppppppiVar4;
LAB_000b9cf0:
                                  pppppppiVar25 = (int *******)0x0;
                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar13);
                                  pppppppiVar20 = local_5c;
                                  FUN_00027104/*=Py_XDECREF*/(local_a0);
                                  pppppppiVar21 = local_54;
                                  local_5c = (int *******)0x0;
                                  FUN_00027104/*=Py_XDECREF*/(local_9c);
                                  pppppppiVar12 = local_58;
                                  local_54 = (int *******)0x0;
                                  FUN_00027104/*=Py_XDECREF*/(local_c0);
                                  pppppppiVar1 = local_50;
                                  local_c4 = local_50;
                                  local_58 = (int *******)0x0;
                                  FUN_00027104/*=Py_XDECREF*/(local_98);
                                  pppppppiVar2 = local_4c;
                                  local_b8 = local_4c;
                                  local_50 = (int *******)0x0;
                                  FUN_00027104/*=Py_XDECREF*/(local_94);
                                  pppppppiVar3 = local_48;
                                  local_b4 = local_48;
                                  local_4c = (int *******)0x0;
                                  FUN_00027104/*=Py_XDECREF*/(local_90);
                                  pppppppiVar13 = local_60;
                                  local_b0 = (int ******)local_60;
                                  local_48 = (int *******)0x0;
                                  FUN_00027104/*=Py_XDECREF*/(pppppppiVar8);
                                  ppppppiVar5 = (int ******)
                                                PyObject_RichCompare(pppppppiVar2,DAT_0015cc98,4);
                                  local_a0 = pppppppiVar20;
                                  local_9c = pppppppiVar21;
                                  local_60 = (int *******)ppppppiVar5;
                                  if (ppppppiVar5 == (int ******)0x0) {
                                    local_c0 = pppppppiVar12;
                                    uVar23 = 0x532f;
                                    uVar24 = 0x1db;
                                    pppppppiVar4 = (int *******)0x0;
                                    pppppppiVar25 = (int *******)0x0;
                                  }
                                  else {
                                    iVar10 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
                                    if (iVar10 < 0) {
                                      local_c0 = pppppppiVar12;
                                      uVar24 = 0x1db;
                                      uVar23 = 0x5330;
                                      pppppppiVar4 = (int *******)0x0;
                                    }
                                    else {
                                      FUN_00026bb0/*=Py_DECREF*/(ppppppiVar5);
                                      pppppppiVar4 = DAT_0015ccc4;
                                      local_60 = (int *******)0x0;
                                      if (iVar10 == 0) {
                                        FUN_00027a8c/*=Py_INCREF*/(DAT_0015ccc4);
                                      }
                                      else {
                                        FUN_00027a8c/*=Py_INCREF*/(pppppppiVar2);
                                        pppppppiVar4 = pppppppiVar2;
                                      }
                                      local_c0 = (int *******)
                                                 PyNumber_TrueDivide(pppppppiVar1,pppppppiVar4);
                                      if (local_c0 == (int *******)0x0) {
                                        uVar24 = 0x1db;
                                        local_c0 = pppppppiVar12;
                                        uVar23 = 0x5339;
                                        pppppppiVar25 = (int *******)0x0;
                                        local_60 = (int *******)(int ******)0x0;
                                      }
                                      else {
                                        local_60 = local_c0;
                                        FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                        FUN_00026bb0/*=Py_DECREF*/(pppppppiVar12);
                                        local_60 = (int *******)0x0;
                                        pppppppiVar4 = (int *******)
                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                                        if (pppppppiVar4 == (int *******)0x0) {
                                          uVar23 = 0x5346;
                                          uVar24 = 0x1dc;
                                          pppppppiVar25 = (int *******)0x0;
                                        }
                                        else {
                                          pppppppiVar25 =
                                               (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar4,DAT_0015d6ac/*=print_msg*/);
                                          local_48 = pppppppiVar25;
                                          if (pppppppiVar25 == (int *******)0x0) {
                                            uVar23 = 0x5348;
                                            uVar24 = 0x1dc;
                                            pppppppiVar25 = (int *******)0x0;
                                          }
                                          else {
                                            FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                            puVar19 = DAT_0015eb18/*=PRES_CHECK_INFO_CH%d*/;
                                            if (DAT_0015eb18/*=PRES_CHECK_INFO_CH%d*/ == &_Py_NoneStruct) {
LAB_000ba150:
                                              pppppppiVar4 = (int *******)
                                                             PyNumber_Remainder(puVar19,pppppppiVar7
                                                                               );
                                            }
                                            else {
                                              ppppppiVar5 = pppppppiVar7[1];
                                              iVar10 = FUN_00029378(ppppppiVar5[0x15],0x10000000);
                                              if ((iVar10 != 0) &&
                                                 (iVar10 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,&PyUnicode_Type)
                                                 , iVar10 == 0)) goto LAB_000ba150;
                                              pppppppiVar4 = (int *******)
                                                             PyUnicode_Format(puVar19,pppppppiVar7);
                                            }
                                            if (pppppppiVar4 == (int *******)0x0) {
                                              uVar23 = 0x534b;
                                              uVar24 = 0x1dc;
                                              pppppppiVar25 = (int *******)0x0;
                                            }
                                            else {
                                              pppppppiVar8 = (int *******)
                                                             PyNumber_Subtract(pppppppiVar21,
                                                                               pppppppiVar20);
                                              local_4c = pppppppiVar8;
                                              if (pppppppiVar8 == (int *******)0x0) {
                                                uVar23 = 0x534d;
                                                uVar24 = 0x1dc;
                                                pppppppiVar25 = (int *******)0x0;
                                              }
                                              else {
                                                pppppppiVar12 = (int *******)PyTuple_New(5);
                                                local_50 = pppppppiVar12;
                                                if (pppppppiVar12 == (int *******)0x0) {
                                                  uVar23 = 0x534f;
                                                  uVar24 = 0x1dc;
                                                  pppppppiVar25 = (int *******)0x0;
                                                }
                                                else {
                                                  FUN_00027a8c/*=Py_INCREF*/(pppppppiVar20);
                                                  pppppppiVar12[3] = (int ******)pppppppiVar20;
                                                  FUN_00027a8c/*=Py_INCREF*/(pppppppiVar21);
                                                  pppppppiVar12[4] = (int ******)pppppppiVar21;
                                                  FUN_00027a8c/*=Py_INCREF*/(local_c0);
                                                  pppppppiVar12[5] = (int ******)local_c0;
                                                  pppppppiVar12[6] = (int ******)pppppppiVar8;
                                                  FUN_00027a8c/*=Py_INCREF*/(pppppppiVar2);
                                                  pppppppiVar12[7] = (int ******)pppppppiVar2;
                                                  pppppppiVar8 = (int *******)
                                                                 PyUnicode_Format(DAT_0015eb1c/*=min=%d, max=%d, avg=%d, dif=%d, len=%d*/,
                                                                                  pppppppiVar12);
                                                  local_4c = pppppppiVar8;
                                                  if (pppppppiVar8 != (int *******)0x0) {
                                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar12);
                                                    local_50 = (int *******)0x0;
                                                    iVar10 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar25[1],
                                                                          &PyMethod_Type);
                                                    if ((iVar10 == 0) ||
                                                       (local_50 = (int *******)pppppppiVar25[3],
                                                       local_50 == (int *******)0x0)) {
                                                      iVar10 = 0;
                                                    }
                                                    else {
                                                      pppppppiVar12 = (int *******)pppppppiVar25[2];
                                                      FUN_00027a8c/*=Py_INCREF*/();
                                                      FUN_00027a8c/*=Py_INCREF*/(pppppppiVar12);
                                                      local_48 = pppppppiVar12;
                                                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                                                      iVar10 = 1;
                                                    }
                                                    pppppppiVar12 = local_48;
                                                    ppppppiVar5 = local_48[1];
                                                    iVar11 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,
                                                                          &PyFunction_Type);
                                                    pppppppiVar25 = local_50;
                                                    iVar18 = iVar10 + 2;
                                                    if (iVar11 == 0) {
                                                      iVar11 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,
                                                                            &PyCFunction_Type);
                                                      if (((iVar11 != 0) ||
                                                          (iVar11 = PyType_IsSubtype(ppppppiVar5,
                                                                                     &
                                                  PyCFunction_Type), iVar11 != 0)) &&
                                                  (((uint)pppppppiVar12[2][2] & 0xffffff8d) == 0x80)
                                                  ) {
                                                    local_44 = pppppppiVar25;
                                                    local_40 = pppppppiVar4;
                                                    local_3c = pppppppiVar8;
                                                    local_60 = (int *******)
                                                               FUN_000260b8(pppppppiVar12,
                                                                            (int)&local_40 +
                                                                            iVar10 * -4,iVar18);
                                                    if (local_60 != (int *******)0x0)
                                                    goto LAB_000ba2a0;
                                                    uVar23 = 0x537c;
                                                    uVar24 = 0x1dc;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_60 = (int *******)(int ******)0x0;
                                                    goto LAB_000b9b14;
                                                  }
                                                  pppppppiVar15 = (int *******)PyTuple_New(iVar18);
                                                  local_58 = pppppppiVar15;
                                                  if (pppppppiVar15 == (int *******)0x0) {
                                                    uVar23 = 0x5384;
                                                    uVar24 = 0x1dc;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    goto LAB_000b9b14;
                                                  }
                                                  if (pppppppiVar25 != (int *******)0x0) {
                                                    pppppppiVar15[3] = (int ******)pppppppiVar25;
                                                    local_50 = (int *******)0x0;
                                                  }
                                                  local_4c = (int *******)0x0;
                                                  pppppppiVar15[iVar10 + 3] =
                                                       (int ******)pppppppiVar4;
                                                  pppppppiVar15[iVar10 + 4] =
                                                       (int ******)pppppppiVar8;
                                                  local_60 = (int *******)
                                                             FUN_000269c4/*=__Pyx_PyObject_Call*/(pppppppiVar12,
                                                                          pppppppiVar15,0);
                                                  if (local_60 == (int *******)0x0) {
                                                    uVar23 = 0x538f;
                                                    uVar24 = 0x1dc;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_60 = (int *******)(int ******)0x0;
                                                    goto LAB_000b9b14;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar15);
                                                  local_58 = (int *******)0x0;
                                                  }
                                                  else {
                                                    local_44 = local_50;
                                                    local_40 = pppppppiVar4;
                                                    local_3c = pppppppiVar8;
                                                    local_60 = (int *******)
                                                               FUN_0002e684(pppppppiVar12,
                                                                            (int)&local_40 +
                                                                            iVar10 * -4,iVar18);
                                                    if (local_60 == (int *******)0x0) {
                                                      uVar23 = 0x5372;
                                                      uVar24 = 0x1dc;
                                                      pppppppiVar25 = (int *******)0x0;
                                                      local_60 = (int *******)(int ******)0x0;
                                                      goto LAB_000b9b14;
                                                    }
LAB_000ba2a0:
                                                    FUN_00027104/*=Py_XDECREF*/(pppppppiVar25);
                                                    local_50 = (int *******)0x0;
                                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar8);
                                                    local_4c = (int *******)0x0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_48);
                                                  FUN_00026bb0/*=Py_DECREF*/(local_60);
                                                  local_60 = (int *******)0x0;
                                                  pppppppiVar25 =
                                                       (int *******)
                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                                                  local_48 = pppppppiVar25;
                                                  if (pppppppiVar25 == (int *******)0x0) {
                                                    uVar23 = 0x539d;
                                                    uVar24 = 0x1dd;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                  }
                                                  else {
                                                    pppppppiVar8 = (int *******)
                                                                   FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar25,
                                                                                DAT_0015d6c0/*=check_reise*/);
                                                    local_58 = pppppppiVar8;
                                                    if (pppppppiVar8 == (int *******)0x0) {
                                                      uVar23 = 0x539f;
                                                      uVar24 = 0x1dd;
                                                      pppppppiVar4 = (int *******)0x0;
                                                      pppppppiVar25 = (int *******)0x0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                                                      pppppppiVar25 =
                                                           (int *******)
                                                           PyNumber_Subtract(pppppppiVar21,
                                                                             pppppppiVar20);
                                                      local_48 = pppppppiVar25;
                                                      if (pppppppiVar25 == (int *******)0x0) {
                                                        uVar23 = 0x53a2;
                                                        uVar24 = 0x1dd;
                                                        pppppppiVar4 = (int *******)0x0;
                                                        pppppppiVar25 = (int *******)0x0;
                                                      }
                                                      else {
                                                        pppppppiVar12 =
                                                             (int *******)
                                                             FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                                                        local_4c = pppppppiVar12;
                                                        if (pppppppiVar12 == (int *******)0x0) {
                                                          uVar23 = 0x53a4;
                                                          uVar24 = 0x1dd;
                                                          pppppppiVar4 = (int *******)0x0;
                                                          pppppppiVar25 = (int *******)0x0;
                                                        }
                                                        else {
                                                          pppppppiVar4 = (int *******)
                                                                         FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar12,
                                                                                      DAT_0015e040/*=pres*/);
                                                          if (pppppppiVar4 == (int *******)0x0) {
                                                            uVar23 = 0x53a6;
                                                            uVar24 = 0x1dd;
                                                            pppppppiVar25 = (int *******)0x0;
                                                          }
                                                          else {
                                                            FUN_00026bb0/*=Py_DECREF*/(pppppppiVar12);
                                                            pppppppiVar12 =
                                                                 (int *******)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar4,
                                                                              DAT_0015eb20/*=chk_hold*/);
                                                            local_4c = pppppppiVar12;
                                                            if (pppppppiVar12 == (int *******)0x0) {
                                                              uVar23 = 0x53a9;
                                                              uVar24 = 0x1dd;
                                                              pppppppiVar25 = (int *******)0x0;
                                                            }
                                                            else {
                                                              FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                              pppppppiVar4 = (int *******)
                                                                             PyObject_RichCompare
                                                                                       (
                                                  pppppppiVar25,pppppppiVar12,0);
                                                  if (pppppppiVar4 == (int *******)0x0) {
                                                    uVar23 = 0x53ac;
                                                    uVar24 = 0x1dd;
                                                    pppppppiVar25 = (int *******)0x0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                                                    local_48 = (int *******)0x0;
                                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar12);
                                                    local_4c = (int *******)0x0;
                                                    if (*(int *)(DAT_0015da8c + 0x14) ==
                                                        DAT_0015eb2c &&
                                                        *(int *)(DAT_0015da8c + 0x10) ==
                                                        DAT_0015eb28) {
                                                      if (DAT_0015eb30 == (int *******)0x0) {
                                                        local_a0 = (int *******)
                                                                   FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd30/*=PR_ERR_CODE_PRES_NOT_BE_SENSED*/);
                                                      }
                                                      else {
                                                        FUN_00027a8c/*=Py_INCREF*/();
                                                        local_a0 = DAT_0015eb30;
                                                      }
                                                    }
                                                    else {
                                                      local_a0 = (int *******)
                                                                 FUN_000283f4(DAT_0015dd30/*=PR_ERR_CODE_PRES_NOT_BE_SENSED*/,
                                                                              &DAT_0015eb28,
                                                                              &DAT_0015eb30);
                                                    }
                                                    local_4c = local_a0;
                                                    if (local_a0 == (int *******)0x0) {
                                                      uVar23 = 0x53af;
                                                      uVar24 = 0x1dd;
                                                      pppppppiVar25 = (int *******)0x0;
                                                      local_a0 = pppppppiVar20;
                                                    }
                                                    else {
                                                      pppppppiVar25 = (int *******)PyList_New(1);
                                                      local_48 = pppppppiVar25;
                                                      if (pppppppiVar25 != (int *******)0x0) {
                                                        FUN_00027a8c/*=Py_INCREF*/(pppppppiVar7);
                                                        *pppppppiVar25[3] = (int *****)pppppppiVar7;
                                                        local_50 = (int *******)0x0;
                                                        iVar10 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar8[1],
                                                                              &PyMethod_Type);
                                                        if ((iVar10 == 0) ||
                                                           (local_50 = (int *******)pppppppiVar8[3],
                                                           local_50 == (int *******)0x0)) {
                                                          iVar10 = 0;
                                                        }
                                                        else {
                                                          pppppppiVar12 =
                                                               (int *******)pppppppiVar8[2];
                                                          FUN_00027a8c/*=Py_INCREF*/();
                                                          FUN_00027a8c/*=Py_INCREF*/(pppppppiVar12);
                                                          local_58 = pppppppiVar12;
                                                          FUN_00026bb0/*=Py_DECREF*/(pppppppiVar8);
                                                          iVar10 = 1;
                                                        }
                                                        pppppppiVar8 = local_58;
                                                        ppppppiVar5 = local_58[1];
                                                        iVar11 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,
                                                                              &PyFunction_Type);
                                                        pppppppiVar12 = local_50;
                                                        iVar18 = iVar10 + 4;
                                                        if (iVar11 == 0) {
                                                          iVar11 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,
                                                                                &PyCFunction_Type);
                                                          if (((iVar11 != 0) ||
                                                              (iVar11 = PyType_IsSubtype(ppppppiVar5
                                                                                         ,&
                                                  PyCFunction_Type), iVar11 != 0)) &&
                                                  (((uint)pppppppiVar8[2][2] & 0xffffff8d) == 0x80))
                                                  {
                                                    local_44 = pppppppiVar12;
                                                    local_3c = DAT_0015eb34/*=PRES_CHECK*/;
                                                    local_38 = local_a0;
                                                    local_40 = pppppppiVar4;
                                                    local_34 = pppppppiVar25;
                                                    local_60 = (int *******)
                                                               FUN_000260b8(pppppppiVar8,
                                                                            (int)&local_40 +
                                                                            iVar10 * -4,iVar18);
                                                    if (local_60 != (int *******)0x0)
                                                    goto LAB_000ba6b8;
                                                    uVar23 = 0x53d0;
                                                    uVar24 = 0x1dd;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_a0 = pppppppiVar20;
                                                    local_60 = (int *******)(int ******)0x0;
                                                    goto LAB_000b9b14;
                                                  }
                                                  pppppppiVar15 = (int *******)PyTuple_New(iVar18);
                                                  local_54 = pppppppiVar15;
                                                  if (pppppppiVar15 == (int *******)0x0) {
                                                    uVar23 = 0x53d9;
                                                    uVar24 = 0x1dd;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_a0 = pppppppiVar20;
                                                    goto LAB_000b9b14;
                                                  }
                                                  if (pppppppiVar12 != (int *******)0x0) {
                                                    pppppppiVar15[3] = (int ******)pppppppiVar12;
                                                    local_50 = (int *******)0x0;
                                                  }
                                                  pppppppiVar15[iVar10 + 3] =
                                                       (int ******)pppppppiVar4;
                                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015eb34/*=PRES_CHECK*/);
                                                  pppppppiVar4 = DAT_0015eb34/*=PRES_CHECK*/;
                                                  pppppppiVar15[iVar10 + 6] =
                                                       (int ******)pppppppiVar25;
                                                  pppppppiVar15[iVar10 + 4] =
                                                       (int ******)pppppppiVar4;
                                                  pppppppiVar15[iVar10 + 5] = (int ******)local_a0;
                                                  local_4c = (int *******)0x0;
                                                  local_48 = (int *******)0x0;
                                                  local_60 = (int *******)
                                                             FUN_000269c4/*=__Pyx_PyObject_Call*/(pppppppiVar8,pppppppiVar15
                                                                          ,0);
                                                  if (local_60 == (int *******)0x0) {
                                                    uVar23 = 0x53ea;
                                                    uVar24 = 0x1dd;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_a0 = pppppppiVar20;
                                                    local_60 = (int *******)(int ******)0x0;
                                                    goto LAB_000b9b14;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar15);
                                                  local_54 = (int *******)0x0;
                                                  }
                                                  else {
                                                    local_44 = local_50;
                                                    local_3c = DAT_0015eb34/*=PRES_CHECK*/;
                                                    local_38 = local_a0;
                                                    local_40 = pppppppiVar4;
                                                    local_34 = pppppppiVar25;
                                                    local_60 = (int *******)
                                                               FUN_0002e684(pppppppiVar8,
                                                                            (int)&local_40 +
                                                                            iVar10 * -4,iVar18);
                                                    if (local_60 == (int *******)0x0) {
                                                      uVar23 = 0x53c5;
                                                      uVar24 = 0x1dd;
                                                      pppppppiVar25 = (int *******)0x0;
                                                      local_a0 = pppppppiVar20;
                                                      local_60 = (int *******)(int ******)0x0;
                                                      goto LAB_000b9b14;
                                                    }
LAB_000ba6b8:
                                                    FUN_00027104/*=Py_XDECREF*/(pppppppiVar12);
                                                    local_50 = (int *******)0x0;
                                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                    FUN_00026bb0/*=Py_DECREF*/(local_a0);
                                                    local_4c = (int *******)0x0;
                                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                                                    local_48 = (int *******)0x0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                  FUN_00026bb0/*=Py_DECREF*/(local_60);
                                                  local_60 = (int *******)0x0;
                                                  pppppppiVar25 =
                                                       (int *******)
                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                                                  local_58 = pppppppiVar25;
                                                  if (pppppppiVar25 == (int *******)0x0) {
                                                    uVar23 = 0x53f8;
                                                    uVar24 = 0x1de;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_a0 = pppppppiVar20;
                                                  }
                                                  else {
                                                    pppppppiVar4 = (int *******)
                                                                   FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar25,
                                                                                DAT_0015d6ac/*=print_msg*/);
                                                    local_54 = pppppppiVar4;
                                                    if (pppppppiVar4 == (int *******)0x0) {
                                                      uVar23 = 0x53fa;
                                                      uVar24 = 0x1de;
                                                      pppppppiVar4 = (int *******)0x0;
                                                      pppppppiVar25 = (int *******)0x0;
                                                      local_a0 = pppppppiVar20;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                                                      puVar19 = DAT_0015eb38/*=PRES_CHECK_STA_CH%d*/;
                                                      local_58 = (int *******)0x0;
                                                      if (DAT_0015eb38/*=PRES_CHECK_STA_CH%d*/ == &_Py_NoneStruct) {
LAB_000ba864:
                                                        pppppppiVar25 =
                                                             (int *******)
                                                             PyNumber_Remainder(puVar19,pppppppiVar7
                                                                               );
                                                      }
                                                      else {
                                                        ppppppiVar5 = pppppppiVar7[1];
                                                        iVar10 = FUN_00029378(ppppppiVar5[0x15],
                                                                              0x10000000);
                                                        if ((iVar10 != 0) &&
                                                           (iVar10 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,
                                                                                  &PyUnicode_Type),
                                                           iVar10 == 0)) goto LAB_000ba864;
                                                        pppppppiVar25 =
                                                             (int *******)
                                                             PyUnicode_Format(puVar19,pppppppiVar7);
                                                      }
                                                      local_58 = pppppppiVar25;
                                                      if (pppppppiVar25 != (int *******)0x0) {
                                                        local_48 = (int *******)0x0;
                                                        iVar10 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar4[1],
                                                                              &PyMethod_Type);
                                                        if ((iVar10 == 0) ||
                                                           (local_48 = (int *******)pppppppiVar4[3],
                                                           local_48 == (int *******)0x0)) {
                                                          iVar10 = 0;
                                                        }
                                                        else {
                                                          pppppppiVar7 = (int *******)
                                                                         pppppppiVar4[2];
                                                          FUN_00027a8c/*=Py_INCREF*/();
                                                          FUN_00027a8c/*=Py_INCREF*/(pppppppiVar7);
                                                          local_54 = pppppppiVar7;
                                                          FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                          iVar10 = 1;
                                                        }
                                                        pppppppiVar4 = local_54;
                                                        ppppppiVar5 = local_54[1];
                                                        iVar11 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,
                                                                              &PyFunction_Type);
                                                        pppppppiVar7 = local_48;
                                                        iVar18 = iVar10 + 2;
                                                        if (iVar11 == 0) {
                                                          iVar11 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,
                                                                                &PyCFunction_Type);
                                                          if (((iVar11 != 0) ||
                                                              (iVar11 = PyType_IsSubtype(ppppppiVar5
                                                                                         ,&
                                                  PyCFunction_Type), iVar11 != 0)) &&
                                                  (((uint)pppppppiVar4[2][2] & 0xffffff8d) == 0x80))
                                                  {
                                                    local_44 = pppppppiVar7;
                                                    local_3c = DAT_0015eb3c/*=SUCCESS: Strain gauge dynamic detection passed.*/;
                                                    local_40 = pppppppiVar25;
                                                    local_60 = (int *******)
                                                               FUN_000260b8(pppppppiVar4,
                                                                            (int)&local_40 +
                                                                            iVar10 * -4,iVar18);
                                                    if (local_60 != (int *******)0x0)
                                                    goto LAB_000ba9d4;
                                                    uVar23 = 0x5417;
                                                    uVar24 = 0x1de;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_a0 = pppppppiVar20;
                                                    local_60 = (int *******)(int ******)0x0;
                                                    goto LAB_000b9b14;
                                                  }
                                                  pppppppiVar8 = (int *******)PyTuple_New(iVar18);
                                                  local_4c = pppppppiVar8;
                                                  if (pppppppiVar8 == (int *******)0x0) {
                                                    uVar23 = 0x541e;
                                                    uVar24 = 0x1de;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_a0 = pppppppiVar20;
                                                    goto LAB_000b9b14;
                                                  }
                                                  if (pppppppiVar7 != (int *******)0x0) {
                                                    pppppppiVar8[3] = (int ******)pppppppiVar7;
                                                    local_48 = (int *******)0x0;
                                                  }
                                                  pppppppiVar8[iVar10 + 3] =
                                                       (int ******)pppppppiVar25;
                                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015eb3c/*=SUCCESS: Strain gauge dynamic detection passed.*/);
                                                  pppppppiVar8[iVar10 + 4] =
                                                       (int ******)DAT_0015eb3c/*=SUCCESS: Strain gauge dynamic detection passed.*/;
                                                  local_58 = (int *******)0x0;
                                                  local_60 = (int *******)
                                                             FUN_000269c4/*=__Pyx_PyObject_Call*/(pppppppiVar4,pppppppiVar8,
                                                                          0);
                                                  if (local_60 == (int *******)0x0) {
                                                    uVar23 = 0x5429;
                                                    uVar24 = 0x1de;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_a0 = pppppppiVar20;
                                                    local_60 = (int *******)(int ******)0x0;
                                                    goto LAB_000b9b14;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar8);
                                                  local_4c = (int *******)0x0;
                                                  }
                                                  else {
                                                    local_44 = local_48;
                                                    local_3c = DAT_0015eb3c/*=SUCCESS: Strain gauge dynamic detection passed.*/;
                                                    local_40 = pppppppiVar25;
                                                    local_60 = (int *******)
                                                               FUN_0002e684(pppppppiVar4,
                                                                            (int)&local_40 +
                                                                            iVar10 * -4,iVar18);
                                                    if (local_60 == (int *******)0x0) {
                                                      uVar23 = 0x540e;
                                                      uVar24 = 0x1de;
                                                      pppppppiVar4 = (int *******)0x0;
                                                      pppppppiVar25 = (int *******)0x0;
                                                      local_a0 = pppppppiVar20;
                                                      local_60 = (int *******)(int ******)0x0;
                                                      goto LAB_000b9b14;
                                                    }
LAB_000ba9d4:
                                                    FUN_00027104/*=Py_XDECREF*/(pppppppiVar7);
                                                    local_48 = (int *******)0x0;
                                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                                                    local_58 = (int *******)0x0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                  local_54 = (int *******)0x0;
                                                  FUN_00026bb0/*=Py_DECREF*/(local_60);
                                                  local_60 = (int *******)PyList_New(0);
                                                  if (local_60 == (int *******)0x0) {
                                                    uVar23 = 0x5437;
                                                    uVar24 = 0x1df;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_a0 = pppppppiVar20;
                                                  }
                                                  else {
                                                    pppppppiVar25 =
                                                         (int *******)
                                                         FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                                                    local_54 = pppppppiVar25;
                                                    if (pppppppiVar25 == (int *******)0x0) {
                                                      uVar23 = 0x5439;
                                                      uVar24 = 0x1df;
                                                      pppppppiVar4 = (int *******)0x0;
                                                      pppppppiVar25 = (int *******)0x0;
                                                      local_a0 = pppppppiVar20;
                                                    }
                                                    else {
                                                      pppppppiVar4 = (int *******)
                                                                     FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar25,
                                                                                  DAT_0015e040/*=pres*/);
                                                      local_4c = pppppppiVar4;
                                                      if (pppppppiVar4 == (int *******)0x0) {
                                                        uVar23 = 0x543b;
                                                        uVar24 = 0x1df;
                                                        pppppppiVar4 = (int *******)0x0;
                                                        pppppppiVar25 = (int *******)0x0;
                                                        local_a0 = pppppppiVar20;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                                                        pppppppiVar25 =
                                                             (int *******)
                                                             FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar4,DAT_0015e1b8/*=sen_cout*/)
                                                        ;
                                                        local_54 = pppppppiVar25;
                                                        if (pppppppiVar25 != (int *******)0x0) {
                                                          FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                          pppppppiVar4 = (int *******)
                                                                         FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,
                                                                                      pppppppiVar25)
                                                          ;
                                                          local_4c = pppppppiVar4;
                                                          if (pppppppiVar4 == (int *******)0x0) {
                                                            uVar23 = 0x5441;
                                                            uVar24 = 0x1df;
                                                            pppppppiVar4 = (int *******)0x0;
                                                            pppppppiVar25 = (int *******)0x0;
                                                            local_a0 = pppppppiVar20;
                                                            goto LAB_000b9b14;
                                                          }
                                                          FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                                                          local_54 = (int *******)0x0;
                                                          ppppppiVar5 = pppppppiVar4[1];
                                                          iVar10 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,
                                                                                &PyList_Type);
                                                          if ((iVar10 == 0) &&
                                                             (iVar10 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,
                                                                                    &PyTuple_Type),
                                                             iVar10 == 0)) {
                                                            local_54 = (int *******)
                                                                       PyObject_GetIter(pppppppiVar4
                                                                                       );
                                                            if (local_54 == (int *******)0x0) {
                                                              uVar23 = 0x5448;
                                                              uVar24 = 0x1df;
                                                              pppppppiVar4 = (int *******)0x0;
                                                              pppppppiVar25 = (int *******)0x0;
                                                              local_a0 = pppppppiVar20;
                                                              goto LAB_000b9b14;
                                                            }
                                                            local_a0 = (int *******)
                                                                       local_54[1][0x1c];
                                                            if (local_a0 == (int *******)0x0) {
                                                              uVar23 = 0x544a;
                                                              uVar24 = 0x1df;
                                                              pppppppiVar4 = (int *******)0x0;
                                                              pppppppiVar25 = (int *******)0x0;
                                                              local_a0 = pppppppiVar20;
                                                              goto LAB_000b9b14;
                                                            }
                                                            iVar10 = -1;
                                                          }
                                                          else {
                                                            local_54 = pppppppiVar4;
                                                            FUN_00027a8c/*=Py_INCREF*/(pppppppiVar4);
                                                            local_a0 = (int *******)0x0;
                                                            iVar10 = 0;
                                                          }
                                                          FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                          local_4c = (int *******)0x0;
                                                          do {
                                                            pppppppiVar7 = local_54;
                                                            pppppppiVar25 = local_bc;
                                                            if (local_a0 == (int *******)0x0) {
                                                              iVar11 = FUN_00027688/*=Py_IS_TYPE*/(local_54[1],
                                                                                    &PyList_Type);
                                                              if (iVar11 == 0) {
                                                                if ((int)pppppppiVar7[2] <= iVar10)
                                                                goto LAB_000bad1c;
                                                                local_4c = (int *******)
                                                                           pppppppiVar7[iVar10 + 3];
                                                              }
                                                              else {
                                                                if ((int)pppppppiVar7[2] <= iVar10)
                                                                goto LAB_000bad1c;
                                                                local_4c = (int *******)
                                                                           pppppppiVar7[3][iVar10];
                                                              }
                                                              iVar10 = iVar10 + 1;
                                                              FUN_00027a8c/*=Py_INCREF*/();
                                                            }
                                                            else {
                                                              pppppppiVar4 = (int *******)
                                                                             (*(code *)local_a0)(
                                                  local_54);
                                                  local_4c = pppppppiVar4;
                                                  if (pppppppiVar4 == (int *******)0x0)
                                                  goto code_r0x000bacf0;
                                                  }
                                                  local_bc = local_4c;
                                                  FUN_00027104/*=Py_XDECREF*/(pppppppiVar25);
                                                  pppppppiVar4 = (int *******)PyList_New(0);
                                                  pppppppiVar25 = local_60;
                                                  local_4c = pppppppiVar4;
                                                  if (pppppppiVar4 == (int *******)0x0) {
                                                    uVar23 = 0x546e;
                                                    uVar24 = 0x1df;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_a0 = pppppppiVar20;
                                                    goto LAB_000b9b14;
                                                  }
                                                  pppppppiVar7 = (int *******)PyList_New(7);
                                                  pppppiVar22 = DAT_0015dc40;
                                                  local_58 = pppppppiVar7;
                                                  if (pppppppiVar7 == (int *******)0x0) {
                                                    uVar23 = 0x5470;
                                                    uVar24 = 0x1df;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_a0 = pppppppiVar20;
                                                    goto LAB_000b9b14;
                                                  }
                                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015dc40);
                                                  *pppppppiVar7[3] = pppppiVar22;
                                                  pppppiVar22 = DAT_0015dc48;
                                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015dc48);
                                                  pppppppiVar7[3][1] = pppppiVar22;
                                                  pppppppiVar8 = DAT_0015cc98;
                                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                  pppppppiVar7[3][2] = (int *****)pppppppiVar8;
                                                  FUN_00027a8c/*=Py_INCREF*/();
                                                  pppppppiVar7[3][3] = (int *****)pppppppiVar8;
                                                  FUN_00027a8c/*=Py_INCREF*/();
                                                  pppppppiVar7[3][4] = (int *****)pppppppiVar8;
                                                  FUN_00027a8c/*=Py_INCREF*/(&_Py_FalseStruct);
                                                  ppppppiVar5 = pppppppiVar7[3];
                                                  ppppppiVar5[5] = (int *****)&_Py_FalseStruct;
                                                  ppppppiVar5[6] = (int *****)pppppppiVar4;
                                                  local_4c = (int *******)0x0;
                                                  iVar11 = FUN_00027f04(pppppppiVar25,pppppppiVar7);
                                                  if (iVar11 != 0) {
                                                    pppppppiVar25 = (int *******)0x0;
                                                    uVar23 = 0x5487;
                                                    uVar24 = 0x1df;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    local_a0 = pppppppiVar20;
                                                    goto LAB_000b9b14;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar7);
                                                  local_58 = (int *******)0x0;
                                                  } while( true );
                                                  }
                                                  uVar23 = 0x543e;
                                                  uVar24 = 0x1df;
                                                  pppppppiVar4 = (int *******)0x0;
                                                  pppppppiVar25 = (int *******)0x0;
                                                  local_a0 = pppppppiVar20;
                                                  }
                                                  }
                                                  }
                                                  goto LAB_000b9b14;
                                                  }
                                                  uVar23 = 0x53fd;
                                                  uVar24 = 0x1de;
                                                  pppppppiVar4 = (int *******)0x0;
                                                  pppppppiVar25 = (int *******)0x0;
                                                  local_a0 = pppppppiVar20;
                                                  }
                                                  }
                                                  goto LAB_000b9b14;
                                                  }
                                                  uVar23 = 0x53b1;
                                                  uVar24 = 0x1dd;
                                                  pppppppiVar25 = (int *******)0x0;
                                                  local_a0 = pppppppiVar20;
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  goto LAB_000b9b14;
                                                  }
                                                  uVar23 = 0x5360;
                                                  uVar24 = 0x1dc;
                                                  pppppppiVar25 = (int *******)0x0;
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                                else if ((int)ppppppiVar5 < 8) {
                                  if ((int)ppppppiVar5 < 0) {
                                    uVar23 = 0x52db;
                                    pppppppiVar25 = (int *******)0x0;
                                    local_b4 = local_90;
                                    uVar24 = 0x1da;
                                    local_b8 = local_94;
                                    local_c4 = local_98;
                                  }
                                  else {
                                    uVar23 = 0x52db;
                                    FUN_0002662c();
                                    pppppppiVar25 = (int *******)0x0;
                                    uVar24 = 0x1da;
                                    local_b4 = local_90;
                                    local_b8 = local_94;
                                    local_c4 = local_98;
                                  }
                                }
                                else {
                                  uVar23 = 0x52db;
                                  pppppppiVar25 = (int *******)0x0;
                                  FUN_000265fc(7);
                                  uVar24 = 0x1da;
                                  local_b4 = local_90;
                                  local_b8 = local_94;
                                  local_c4 = local_98;
                                }
                              }
                            }
                          }
                          goto LAB_000b9b14;
                        }
                        uVar23 = 0x529b;
                        uVar24 = 0x1d9;
                        pppppppiVar6 = (int *******)0x0;
                        pppppppiVar4 = (int *******)0x0;
                        local_a0 = (int *******)0x0;
                        local_9c = (int *******)0x0;
                        pppppppiVar25 = (int *******)0x0;
                        local_c4 = (int *******)0x0;
                        local_c0 = (int *******)0x0;
                        local_bc = (int *******)0x0;
                        local_b8 = (int *******)0x0;
                        local_b4 = (int *******)0x0;
                        local_b0 = (int ******)0x0;
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
      else {
        ppppppiVar5 = (int ******)PyList_New(0);
        local_60 = (int *******)ppppppiVar5;
        if (ppppppiVar5 == (int ******)0x0) {
          uVar23 = 0x5166;
          uVar24 = 0x1d4;
          pppppppiVar4 = (int *******)0x0;
          pppppppiVar9 = (int *******)0x0;
          pppppppiVar25 = (int *******)0x0;
          local_c4 = (int *******)0x0;
          local_c0 = (int *******)0x0;
          local_bc = (int *******)0x0;
          local_b8 = (int *******)0x0;
          local_b4 = (int *******)0x0;
          pppppppiVar6 = (int *******)0x0;
          local_a0 = (int *******)0x0;
          local_9c = (int *******)0x0;
          local_b0 = (int ******)0x0;
        }
        else {
          pppppppiVar4 = (int *******)PyList_New(0);
          if (pppppppiVar4 == (int *******)0x0) {
            uVar23 = 0x5168;
            uVar24 = 0x1d4;
            pppppppiVar9 = (int *******)0x0;
            pppppppiVar25 = (int *******)0x0;
            local_c4 = (int *******)0x0;
            local_c0 = (int *******)0x0;
            local_bc = (int *******)0x0;
            local_b8 = (int *******)0x0;
            local_b4 = (int *******)0x0;
            pppppppiVar6 = (int *******)0x0;
            local_a0 = (int *******)0x0;
            local_9c = (int *******)0x0;
            local_b0 = (int ******)0x0;
          }
          else {
            pppppppiVar25 = (int *******)PyList_New(0);
            local_5c = pppppppiVar25;
            if (pppppppiVar25 == (int *******)0x0) {
              uVar23 = 0x516a;
              uVar24 = 0x1d4;
              pppppppiVar9 = (int *******)0x0;
              pppppppiVar25 = (int *******)0x0;
              local_c4 = (int *******)0x0;
              local_c0 = (int *******)0x0;
              local_bc = (int *******)0x0;
              local_b8 = (int *******)0x0;
              local_b4 = (int *******)0x0;
              pppppppiVar6 = (int *******)0x0;
              local_a0 = (int *******)0x0;
              local_9c = (int *******)0x0;
              local_b0 = (int ******)0x0;
            }
            else {
              pppppppiVar6 = (int *******)PyList_New(0);
              local_58 = pppppppiVar6;
              if (pppppppiVar6 == (int *******)0x0) {
                uVar23 = 0x516c;
                uVar24 = 0x1d4;
                pppppppiVar9 = (int *******)0x0;
                pppppppiVar25 = (int *******)0x0;
                local_c4 = (int *******)0x0;
                local_c0 = (int *******)0x0;
                local_bc = (int *******)0x0;
                local_b8 = (int *******)0x0;
                local_b4 = (int *******)0x0;
                pppppppiVar6 = (int *******)0x0;
                local_a0 = (int *******)0x0;
                local_9c = (int *******)0x0;
                local_b0 = (int ******)0x0;
              }
              else {
                pppppppiVar7 = (int *******)PyList_New(4);
                local_54 = pppppppiVar7;
                if (pppppppiVar7 == (int *******)0x0) {
                  uVar23 = 0x516e;
                  uVar24 = 0x1d4;
                  pppppppiVar9 = (int *******)0x0;
                  pppppppiVar25 = (int *******)0x0;
                  local_c4 = (int *******)0x0;
                  local_c0 = (int *******)0x0;
                  local_bc = (int *******)0x0;
                  local_b8 = (int *******)0x0;
                  local_b4 = (int *******)0x0;
                  pppppppiVar6 = (int *******)0x0;
                  local_a0 = (int *******)0x0;
                  local_9c = (int *******)0x0;
                  local_b0 = (int ******)0x0;
                }
                else {
                  ppppppiVar16 = pppppppiVar7[3];
                  local_60 = (int *******)0x0;
                  ppppppiVar16[2] = (int *****)pppppppiVar25;
                  *ppppppiVar16 = (int *****)ppppppiVar5;
                  ppppppiVar16[1] = (int *****)pppppppiVar4;
                  ppppppiVar16[3] = (int *****)pppppppiVar6;
                  local_5c = (int *******)0x0;
                  pppppppiVar25 = (int *******)PyList_New(0);
                  local_58 = pppppppiVar25;
                  if (pppppppiVar25 == (int *******)0x0) {
                    pppppppiVar25 = (int *******)0x0;
                    uVar23 = 0x517c;
                    local_bc = (int *******)0x0;
                    pppppppiVar9 = (int *******)0x0;
                    local_b0 = (int ******)0x0;
                    pppppppiVar4 = (int *******)0x0;
                    local_b4 = (int *******)0x0;
                    local_b8 = (int *******)0x0;
                    local_c4 = (int *******)0x0;
                    uVar24 = 0x1d4;
                    local_c0 = (int *******)0x0;
                    pppppppiVar6 = (int *******)0x0;
                    local_a0 = (int *******)0x0;
                    local_9c = (int *******)0x0;
                  }
                  else {
                    pppppppiVar6 = (int *******)PyList_New(0);
                    local_5c = pppppppiVar6;
                    if (pppppppiVar6 == (int *******)0x0) {
                      uVar23 = 0x517e;
                      uVar24 = 0x1d4;
                      pppppppiVar4 = (int *******)0x0;
                      pppppppiVar9 = (int *******)0x0;
                      pppppppiVar25 = (int *******)0x0;
                      local_c4 = (int *******)0x0;
                      local_c0 = (int *******)0x0;
                      local_bc = (int *******)0x0;
                      local_b8 = (int *******)0x0;
                      local_b4 = (int *******)0x0;
                      pppppppiVar6 = (int *******)0x0;
                      local_a0 = (int *******)0x0;
                      local_9c = (int *******)0x0;
                      local_b0 = (int ******)0x0;
                    }
                    else {
                      pppppppiVar4 = (int *******)PyList_New(0);
                      if (pppppppiVar4 == (int *******)0x0) {
                        uVar23 = 0x5180;
                        uVar24 = 0x1d4;
                        pppppppiVar9 = (int *******)0x0;
                        pppppppiVar25 = (int *******)0x0;
                        local_c4 = (int *******)0x0;
                        local_c0 = (int *******)0x0;
                        local_bc = (int *******)0x0;
                        local_b8 = (int *******)0x0;
                        local_b4 = (int *******)0x0;
                        pppppppiVar6 = (int *******)0x0;
                        local_a0 = (int *******)0x0;
                        local_9c = (int *******)0x0;
                        local_b0 = (int ******)0x0;
                      }
                      else {
                        ppppppiVar5 = (int ******)PyList_New(0);
                        local_60 = (int *******)ppppppiVar5;
                        if (ppppppiVar5 == (int ******)0x0) {
                          uVar23 = 0x5182;
                          uVar24 = 0x1d4;
                          pppppppiVar9 = (int *******)0x0;
                          pppppppiVar25 = (int *******)0x0;
                          local_c4 = (int *******)0x0;
                          local_c0 = (int *******)0x0;
                          local_bc = (int *******)0x0;
                          local_b8 = (int *******)0x0;
                          local_b4 = (int *******)0x0;
                          pppppppiVar6 = (int *******)0x0;
                          local_a0 = (int *******)0x0;
                          local_9c = (int *******)0x0;
                          local_b0 = (int ******)0x0;
                        }
                        else {
                          pppppppiVar8 = (int *******)PyList_New(4);
                          local_50 = pppppppiVar8;
                          if (pppppppiVar8 == (int *******)0x0) {
                            uVar23 = 0x5184;
                            uVar24 = 0x1d4;
                            pppppppiVar9 = (int *******)0x0;
                            pppppppiVar25 = (int *******)0x0;
                            local_c4 = (int *******)0x0;
                            local_c0 = (int *******)0x0;
                            local_bc = (int *******)0x0;
                            local_b8 = (int *******)0x0;
                            local_b4 = (int *******)0x0;
                            pppppppiVar6 = (int *******)0x0;
                            local_a0 = (int *******)0x0;
                            local_9c = (int *******)0x0;
                            local_b0 = (int ******)0x0;
                          }
                          else {
                            ppppppiVar16 = pppppppiVar8[3];
                            local_58 = (int *******)0x0;
                            ppppppiVar16[3] = (int *****)ppppppiVar5;
                            *ppppppiVar16 = (int *****)pppppppiVar25;
                            ppppppiVar16[1] = (int *****)pppppppiVar6;
                            ppppppiVar16[2] = (int *****)pppppppiVar4;
                            local_5c = (int *******)0x0;
                            ppppppiVar5 = (int ******)PyList_New(0);
                            local_60 = (int *******)ppppppiVar5;
                            if (ppppppiVar5 == (int ******)0x0) {
                              uVar23 = 0x5192;
                              uVar24 = 0x1d4;
                              pppppppiVar4 = (int *******)0x0;
                              pppppppiVar9 = (int *******)0x0;
                              pppppppiVar25 = (int *******)0x0;
                              local_c4 = (int *******)0x0;
                              local_c0 = (int *******)0x0;
                              local_bc = (int *******)0x0;
                              local_b8 = (int *******)0x0;
                              local_b4 = (int *******)0x0;
                              pppppppiVar6 = (int *******)0x0;
                              local_a0 = (int *******)0x0;
                              local_9c = (int *******)0x0;
                              local_b0 = (int ******)0x0;
                            }
                            else {
                              pppppppiVar4 = (int *******)PyList_New(0);
                              if (pppppppiVar4 == (int *******)0x0) {
                                uVar23 = 0x5194;
                                uVar24 = 0x1d4;
                                pppppppiVar9 = (int *******)0x0;
                                pppppppiVar25 = (int *******)0x0;
                                local_c4 = (int *******)0x0;
                                local_c0 = (int *******)0x0;
                                local_bc = (int *******)0x0;
                                local_b8 = (int *******)0x0;
                                local_b4 = (int *******)0x0;
                                pppppppiVar6 = (int *******)0x0;
                                local_a0 = (int *******)0x0;
                                local_9c = (int *******)0x0;
                                local_b0 = (int ******)0x0;
                              }
                              else {
                                pppppppiVar25 = (int *******)PyList_New(0);
                                local_5c = pppppppiVar25;
                                if (pppppppiVar25 == (int *******)0x0) {
                                  uVar23 = 0x5196;
                                  uVar24 = 0x1d4;
                                  pppppppiVar9 = (int *******)0x0;
                                  pppppppiVar25 = (int *******)0x0;
                                  local_c4 = (int *******)0x0;
                                  local_c0 = (int *******)0x0;
                                  local_bc = (int *******)0x0;
                                  local_b8 = (int *******)0x0;
                                  local_b4 = (int *******)0x0;
                                  pppppppiVar6 = (int *******)0x0;
                                  local_a0 = (int *******)0x0;
                                  local_9c = (int *******)0x0;
                                  local_b0 = (int ******)0x0;
                                }
                                else {
                                  pppppppiVar6 = (int *******)PyList_New(0);
                                  local_58 = pppppppiVar6;
                                  if (pppppppiVar6 == (int *******)0x0) {
                                    uVar23 = 0x5198;
                                    uVar24 = 0x1d4;
                                    pppppppiVar9 = (int *******)0x0;
                                    pppppppiVar25 = (int *******)0x0;
                                    local_c4 = (int *******)0x0;
                                    local_c0 = (int *******)0x0;
                                    local_bc = (int *******)0x0;
                                    local_b8 = (int *******)0x0;
                                    local_b4 = (int *******)0x0;
                                    pppppppiVar6 = (int *******)0x0;
                                    local_a0 = (int *******)0x0;
                                    local_9c = (int *******)0x0;
                                    local_b0 = (int ******)0x0;
                                  }
                                  else {
                                    pppppppiVar9 = (int *******)PyList_New(4);
                                    if (pppppppiVar9 == (int *******)0x0) {
                                      uVar23 = 0x519a;
                                      uVar24 = 0x1d4;
                                      pppppppiVar25 = (int *******)0x0;
                                      local_c4 = (int *******)0x0;
                                      local_c0 = (int *******)0x0;
                                      local_bc = (int *******)0x0;
                                      local_b8 = (int *******)0x0;
                                      local_b4 = (int *******)0x0;
                                      pppppppiVar6 = (int *******)0x0;
                                      local_a0 = (int *******)0x0;
                                      local_9c = (int *******)0x0;
                                      local_b0 = (int ******)0x0;
                                    }
                                    else {
                                      ppppppiVar16 = pppppppiVar9[3];
                                      *ppppppiVar16 = (int *****)ppppppiVar5;
                                      ppppppiVar16[1] = (int *****)pppppppiVar4;
                                      ppppppiVar16[2] = (int *****)pppppppiVar25;
                                      ppppppiVar16[3] = (int *****)pppppppiVar6;
                                      local_60 = (int *******)0x0;
                                      local_5c = (int *******)0x0;
                                      local_58 = (int *******)0x0;
                                      iVar10 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e144/*=apax_time*/,pppppppiVar7);
                                      if (iVar10 < 0) {
                                        pppppppiVar25 = (int *******)0x0;
                                        uVar23 = 0x51a8;
                                        local_bc = (int *******)0x0;
                                        uVar24 = 0x1d4;
                                        local_b0 = (int ******)0x0;
                                        pppppppiVar4 = (int *******)0x0;
                                        local_b4 = (int *******)0x0;
                                        local_b8 = (int *******)0x0;
                                        local_c4 = (int *******)0x0;
                                        local_c0 = (int *******)0x0;
                                        pppppppiVar6 = (int *******)0x0;
                                        local_a0 = (int *******)0x0;
                                        local_9c = (int *******)0x0;
                                      }
                                      else {
                                        FUN_00026bb0/*=Py_DECREF*/(pppppppiVar7);
                                        local_54 = (int *******)0x0;
                                        iVar10 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e148/*=apax_data*/,pppppppiVar8);
                                        if (iVar10 < 0) {
                                          pppppppiVar25 = (int *******)0x0;
                                          uVar23 = 0x51aa;
                                          local_bc = (int *******)0x0;
                                          uVar24 = 0x1d4;
                                          local_b0 = (int ******)0x0;
                                          pppppppiVar4 = (int *******)0x0;
                                          local_b4 = (int *******)0x0;
                                          local_b8 = (int *******)0x0;
                                          local_c4 = (int *******)0x0;
                                          local_c0 = (int *******)0x0;
                                          pppppppiVar6 = (int *******)0x0;
                                          local_a0 = (int *******)0x0;
                                          local_9c = (int *******)0x0;
                                        }
                                        else {
                                          FUN_00026bb0/*=Py_DECREF*/(pppppppiVar8);
                                          local_50 = (int *******)0x0;
                                          iVar10 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e14c/*=apax_espd*/,pppppppiVar9);
                                          if (iVar10 < 0) {
                                            pppppppiVar25 = (int *******)0x0;
                                            uVar23 = 0x51ac;
                                            local_bc = (int *******)0x0;
                                            uVar24 = 0x1d4;
                                            local_b0 = (int ******)0x0;
                                            pppppppiVar4 = (int *******)0x0;
                                            local_b4 = (int *******)0x0;
                                            local_b8 = (int *******)0x0;
                                            local_c4 = (int *******)0x0;
                                            local_c0 = (int *******)0x0;
                                            pppppppiVar6 = (int *******)0x0;
                                            local_a0 = (int *******)0x0;
                                            local_9c = (int *******)0x0;
                                          }
                                          else {
                                            FUN_00026bb0/*=Py_DECREF*/(pppppppiVar9);
                                            pppppppiVar25 =
                                                 (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e200/*=cmd_start*/);
                                            local_50 = pppppppiVar25;
                                            if (pppppppiVar25 == (int *******)0x0) {
                                              uVar23 = 0x51b6;
                                              uVar24 = 0x1d5;
                                              pppppppiVar4 = (int *******)0x0;
                                              pppppppiVar9 = (int *******)0x0;
                                              pppppppiVar25 = (int *******)0x0;
                                              local_c4 = (int *******)0x0;
                                              local_c0 = (int *******)0x0;
                                              local_bc = (int *******)0x0;
                                              local_b8 = (int *******)0x0;
                                              local_b4 = (int *******)0x0;
                                              pppppppiVar6 = (int *******)0x0;
                                              local_a0 = (int *******)0x0;
                                              local_9c = (int *******)0x0;
                                              local_b0 = (int ******)0x0;
                                            }
                                            else {
                                              local_54 = (int *******)
                                                         FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar25,DAT_0015e014/*=send*/);
                                              if (local_54 == (int *******)0x0) {
                                                uVar23 = 0x51b8;
                                                uVar24 = 0x1d5;
                                                pppppppiVar4 = (int *******)0x0;
                                                pppppppiVar9 = (int *******)0x0;
                                                pppppppiVar25 = (int *******)0x0;
                                                local_c4 = (int *******)0x0;
                                                local_c0 = (int *******)0x0;
                                                local_bc = (int *******)0x0;
                                                local_b8 = (int *******)0x0;
                                                local_b4 = (int *******)0x0;
                                                pppppppiVar6 = (int *******)0x0;
                                                local_a0 = (int *******)0x0;
                                                local_9c = (int *******)0x0;
                                                local_b0 = (int ******)0x0;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                                                local_50 = (int *******)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e048/*=oid*/);
                                                if (local_50 == (int *******)0x0) {
                                                  uVar23 = 0x51bb;
                                                  uVar24 = 0x1d5;
                                                  pppppppiVar4 = (int *******)0x0;
                                                  pppppppiVar9 = (int *******)0x0;
                                                  pppppppiVar25 = (int *******)0x0;
                                                  local_c4 = (int *******)0x0;
                                                  local_c0 = (int *******)0x0;
                                                  local_bc = (int *******)0x0;
                                                  local_b8 = (int *******)0x0;
                                                  local_b4 = (int *******)0x0;
                                                  pppppppiVar6 = (int *******)0x0;
                                                  local_a0 = (int *******)0x0;
                                                  local_9c = (int *******)0x0;
                                                  local_b0 = (int ******)0x0;
                                                }
                                                else {
                                                  local_58 = (int *******)
                                                             FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e184/*=cfg_regs*/);
                                                  if (local_58 == (int *******)0x0) {
                                                    uVar23 = 0x51bd;
                                                    uVar24 = 0x1d5;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar9 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_c4 = (int *******)0x0;
                                                    local_c0 = (int *******)0x0;
                                                    local_bc = (int *******)0x0;
                                                    local_b8 = (int *******)0x0;
                                                    local_b4 = (int *******)0x0;
                                                    pppppppiVar6 = (int *******)0x0;
                                                    local_a0 = (int *******)0x0;
                                                    local_9c = (int *******)0x0;
                                                    local_b0 = (int ******)0x0;
                                                  }
                                                  else {
                                                    iVar10 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_a4);
                                                    pppppppiVar25 = DAT_0015cc98;
                                                    if (iVar10 < 0) {
                                                      pppppppiVar9 = (int *******)0x0;
                                                      uVar23 = 0x51bf;
                                                      local_bc = (int *******)0x0;
                                                      uVar24 = 0x1d5;
                                                      local_b0 = (int ******)0x0;
                                                      pppppppiVar25 = (int *******)0x0;
                                                      local_b4 = (int *******)0x0;
                                                      pppppppiVar4 = (int *******)0x0;
                                                      local_b8 = (int *******)0x0;
                                                      local_c4 = (int *******)0x0;
                                                      local_c0 = (int *******)0x0;
                                                      pppppppiVar6 = (int *******)0x0;
                                                      local_a0 = (int *******)0x0;
                                                      local_9c = (int *******)0x0;
                                                    }
                                                    else {
                                                      if (iVar10 == 0) {
                                                        FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                      }
                                                      else {
                                                        ppppppiVar5 = (int ******)
                                                                      FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,
                                                  DAT_0015dcfc/*=mcu*/);
                                                  local_60 = (int *******)ppppppiVar5;
                                                  if (ppppppiVar5 == (int ******)0x0) {
                                                    uVar23 = 0x51c1;
                                                    uVar24 = 0x1d5;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar9 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_c4 = (int *******)0x0;
                                                    local_c0 = (int *******)0x0;
                                                    local_bc = (int *******)0x0;
                                                    local_b8 = (int *******)0x0;
                                                    local_b4 = (int *******)0x0;
                                                    pppppppiVar6 = (int *******)0x0;
                                                    local_a0 = (int *******)0x0;
                                                    local_9c = (int *******)0x0;
                                                    local_b0 = (int ******)0x0;
                                                    goto LAB_000b9b14;
                                                  }
                                                  pppppppiVar25 =
                                                       (int *******)
                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(ppppppiVar5,DAT_0015ea84/*=seconds_to_clock*/);
                                                  local_4c = pppppppiVar25;
                                                  if (pppppppiVar25 == (int *******)0x0) {
                                                    pppppppiVar25 = (int *******)0x0;
                                                    uVar23 = 0x51c3;
                                                    local_bc = (int *******)0x0;
                                                    pppppppiVar9 = (int *******)0x0;
                                                    local_b0 = (int ******)0x0;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    local_b4 = (int *******)0x0;
                                                    local_b8 = (int *******)0x0;
                                                    local_c4 = (int *******)0x0;
                                                    uVar24 = 0x1d5;
                                                    local_c0 = (int *******)0x0;
                                                    pppppppiVar6 = (int *******)0x0;
                                                    local_a0 = (int *******)0x0;
                                                    local_9c = (int *******)0x0;
                                                    goto LAB_000b9b14;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(ppppppiVar5);
                                                  ppppppiVar5 = (int ******)
                                                                FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e150/*=acq_tkms*/);
                                                  local_60 = (int *******)ppppppiVar5;
                                                  if (ppppppiVar5 == (int ******)0x0) {
                                                    uVar23 = 0x51c6;
                                                    uVar24 = 0x1d5;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar9 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_c4 = (int *******)0x0;
                                                    local_c0 = (int *******)0x0;
                                                    local_bc = (int *******)0x0;
                                                    local_b8 = (int *******)0x0;
                                                    local_b4 = (int *******)0x0;
                                                    pppppppiVar6 = (int *******)0x0;
                                                    local_a0 = (int *******)0x0;
                                                    local_9c = (int *******)0x0;
                                                    local_b0 = (int ******)0x0;
                                                    goto LAB_000b9b14;
                                                  }
                                                  ppppppiVar16 = (int ******)
                                                                 FUN_000abbb0(0,ppppppiVar5,
                                                                              DAT_0015db8c);
                                                  if (ppppppiVar16 == (int ******)0x0) {
                                                    uVar23 = 0x51c8;
                                                    uVar24 = 0x1d5;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar9 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_c4 = (int *******)0x0;
                                                    local_c0 = (int *******)0x0;
                                                    local_bc = (int *******)0x0;
                                                    local_b8 = (int *******)0x0;
                                                    local_b4 = (int *******)0x0;
                                                    pppppppiVar6 = (int *******)0x0;
                                                    local_a0 = (int *******)0x0;
                                                    local_9c = (int *******)0x0;
                                                    local_b0 = (int ******)0x0;
                                                    local_48 = (int *******)0x0;
                                                    goto LAB_000b9b14;
                                                  }
                                                  local_48 = (int *******)ppppppiVar16;
                                                  FUN_00026bb0/*=Py_DECREF*/(ppppppiVar5);
                                                  local_60 = (int *******)0x0;
                                                  iVar10 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar25[1],
                                                                        &PyMethod_Type);
                                                  if ((iVar10 != 0) &&
                                                     (local_60 = (int *******)pppppppiVar25[3],
                                                     local_60 != (int *******)0x0)) {
                                                    pppppppiVar4 = (int *******)pppppppiVar25[2];
                                                    FUN_00027a8c/*=Py_INCREF*/();
                                                    FUN_00027a8c/*=Py_INCREF*/(pppppppiVar4);
                                                    local_4c = pppppppiVar4;
                                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                                                  }
                                                  pppppppiVar6 = local_4c;
                                                  pppppppiVar4 = local_60;
                                                  if (local_60 == (int *******)0x0) {
                                                    pppppppiVar25 =
                                                         (int *******)
                                                         FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_4c,ppppppiVar16);
                                                  }
                                                  else {
                                                    pppppppiVar25 =
                                                         (int *******)
                                                         FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_4c,local_60,ppppppiVar16
                                                                     );
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(pppppppiVar4);
                                                  local_60 = (int *******)0x0;
                                                  FUN_00026bb0/*=Py_DECREF*/(ppppppiVar16);
                                                  local_48 = (int *******)0x0;
                                                  if (pppppppiVar25 == (int *******)0x0) {
                                                    uVar23 = 0x51d8;
                                                    uVar24 = 0x1d5;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar9 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_c4 = (int *******)0x0;
                                                    local_c0 = (int *******)0x0;
                                                    local_bc = (int *******)0x0;
                                                    local_b8 = (int *******)0x0;
                                                    local_b4 = (int *******)0x0;
                                                    pppppppiVar6 = (int *******)0x0;
                                                    local_a0 = (int *******)0x0;
                                                    local_9c = (int *******)0x0;
                                                    local_b0 = (int ******)0x0;
                                                    goto LAB_000b9b14;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar6);
                                                  local_4c = (int *******)0x0;
                                                  }
                                                  local_5c = pppppppiVar25;
                                                  iVar10 = PyList_New(3);
                                                  pppppppiVar25 = local_54;
                                                  if (iVar10 == 0) {
                                                    uVar23 = 0x51e1;
                                                    uVar24 = 0x1d5;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar9 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_c4 = (int *******)0x0;
                                                    local_c0 = (int *******)0x0;
                                                    local_bc = (int *******)0x0;
                                                    local_b8 = (int *******)0x0;
                                                    local_b4 = (int *******)0x0;
                                                    pppppppiVar6 = (int *******)0x0;
                                                    local_a0 = (int *******)0x0;
                                                    local_9c = (int *******)0x0;
                                                    local_b0 = (int ******)0x0;
                                                  }
                                                  else {
                                                    piVar17 = *(int **)(iVar10 + 0xc);
                                                    ppppppiVar5 = local_54[1];
                                                    piVar17[1] = (int)local_58;
                                                    piVar17[2] = (int)local_5c;
                                                    *piVar17 = (int)local_50;
                                                    local_50 = (int *******)0x0;
                                                    local_58 = (int *******)0x0;
                                                    local_5c = (int *******)0x0;
                                                    iVar11 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,&PyMethod_Type
                                                                         );
                                                    if ((iVar11 != 0) &&
                                                       (local_5c = (int *******)pppppppiVar25[3],
                                                       local_5c != (int *******)0x0)) {
                                                      pppppppiVar4 = (int *******)pppppppiVar25[2];
                                                      FUN_00027a8c/*=Py_INCREF*/();
                                                      FUN_00027a8c/*=Py_INCREF*/(pppppppiVar4);
                                                      local_54 = pppppppiVar4;
                                                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                                                    }
                                                    pppppppiVar4 = local_54;
                                                    pppppppiVar25 = local_5c;
                                                    if (local_5c == (int *******)0x0) {
                                                      iVar11 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_54,iVar10);
                                                    }
                                                    else {
                                                      iVar11 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_54,local_5c,iVar10
                                                                           );
                                                    }
                                                    FUN_00027104/*=Py_XDECREF*/(pppppppiVar25);
                                                    local_5c = (int *******)0x0;
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar10);
                                                    if (iVar11 == 0) {
                                                      uVar23 = 0x51f9;
                                                      uVar24 = 0x1d5;
                                                      pppppppiVar4 = (int *******)0x0;
                                                      pppppppiVar9 = (int *******)0x0;
                                                      pppppppiVar25 = (int *******)0x0;
                                                      local_c4 = (int *******)0x0;
                                                      local_c0 = (int *******)0x0;
                                                      local_bc = (int *******)0x0;
                                                      local_b8 = (int *******)0x0;
                                                      local_b4 = (int *******)0x0;
                                                      pppppppiVar6 = (int *******)0x0;
                                                      local_a0 = (int *******)0x0;
                                                      local_9c = (int *******)0x0;
                                                      local_b0 = (int ******)0x0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                      local_54 = (int *******)0x0;
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar11);
                                                      pppppppiVar9 = (int *******)PyList_New(0);
                                                      if (pppppppiVar9 == (int *******)0x0) {
                                                        uVar23 = 0x5205;
                                                        uVar24 = 0x1d6;
                                                        pppppppiVar4 = (int *******)0x0;
                                                        pppppppiVar25 = (int *******)0x0;
                                                        local_c4 = (int *******)0x0;
                                                        local_c0 = (int *******)0x0;
                                                        local_bc = (int *******)0x0;
                                                        local_b8 = (int *******)0x0;
                                                        local_b4 = (int *******)0x0;
                                                        pppppppiVar6 = (int *******)0x0;
                                                        local_a0 = (int *******)0x0;
                                                        local_9c = (int *******)0x0;
                                                        local_b0 = (int ******)0x0;
                                                      }
                                                      else {
                                                        pppppppiVar25 =
                                                             (int *******)
                                                             FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d30c/*=prtouch*/);
                                                        local_54 = pppppppiVar25;
                                                        if (pppppppiVar25 == (int *******)0x0) {
                                                          uVar23 = 20999;
                                                          uVar24 = 0x1d6;
                                                          pppppppiVar4 = (int *******)0x0;
                                                          pppppppiVar25 = (int *******)0x0;
                                                          local_c4 = (int *******)0x0;
                                                          local_c0 = (int *******)0x0;
                                                          local_bc = (int *******)0x0;
                                                          local_b8 = (int *******)0x0;
                                                          local_b4 = (int *******)0x0;
                                                          pppppppiVar6 = (int *******)0x0;
                                                          local_a0 = (int *******)0x0;
                                                          local_9c = (int *******)0x0;
                                                          local_b0 = (int ******)0x0;
                                                        }
                                                        else {
                                                          pppppppiVar4 = (int *******)
                                                                         FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar25,
                                                                                      DAT_0015e040/*=pres*/);
                                                          if (pppppppiVar4 == (int *******)0x0) {
                                                            uVar23 = 0x5209;
                                                            uVar24 = 0x1d6;
                                                            pppppppiVar25 = (int *******)0x0;
                                                            local_c4 = (int *******)0x0;
                                                            local_c0 = (int *******)0x0;
                                                            local_bc = (int *******)0x0;
                                                            local_b8 = (int *******)0x0;
                                                            local_b4 = (int *******)0x0;
                                                            pppppppiVar6 = (int *******)0x0;
                                                            local_a0 = (int *******)0x0;
                                                            local_9c = (int *******)0x0;
                                                            local_b0 = (int ******)0x0;
                                                          }
                                                          else {
                                                            FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                                                            pppppppiVar25 =
                                                                 (int *******)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar4,
                                                                              DAT_0015e1b8/*=sen_cout*/);
                                                            local_54 = pppppppiVar25;
                                                            if (pppppppiVar25 == (int *******)0x0) {
                                                              uVar23 = 0x520c;
                                                              uVar24 = 0x1d6;
                                                              pppppppiVar25 = (int *******)0x0;
                                                              local_c4 = (int *******)0x0;
                                                              local_c0 = (int *******)0x0;
                                                              local_bc = (int *******)0x0;
                                                              local_b8 = (int *******)0x0;
                                                              local_b4 = (int *******)0x0;
                                                              pppppppiVar6 = (int *******)0x0;
                                                              local_a0 = (int *******)0x0;
                                                              local_9c = (int *******)0x0;
                                                              local_b0 = (int ******)0x0;
                                                            }
                                                            else {
                                                              FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                              pppppppiVar4 = (int *******)
                                                                             FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(
                                                  DAT_0015cc04,pppppppiVar25);
                                                  if (pppppppiVar4 != (int *******)0x0) {
                                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                                                    local_54 = (int *******)0x0;
                                                    ppppppiVar5 = pppppppiVar4[1];
                                                    iVar10 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,&PyList_Type);
                                                    if ((iVar10 == 0) &&
                                                       (iVar10 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar5,
                                                                              &PyTuple_Type),
                                                       iVar10 == 0)) {
                                                      local_54 = (int *******)
                                                                 PyObject_GetIter(pppppppiVar4);
                                                      if (local_54 == (int *******)0x0) {
                                                        uVar23 = 0x5216;
                                                        uVar24 = 0x1d6;
                                                        pppppppiVar25 = (int *******)0x0;
                                                        local_c4 = (int *******)0x0;
                                                        local_c0 = (int *******)0x0;
                                                        local_bc = (int *******)0x0;
                                                        local_b8 = (int *******)0x0;
                                                        local_b4 = (int *******)0x0;
                                                        pppppppiVar6 = (int *******)0x0;
                                                        local_a0 = (int *******)0x0;
                                                        local_9c = (int *******)0x0;
                                                        local_b0 = (int ******)0x0;
                                                        goto LAB_000b9b14;
                                                      }
                                                      pppppiVar22 = local_54[1][0x1c];
                                                      if (pppppiVar22 == (int *****)0x0) {
                                                        pppppppiVar25 = (int *******)0x0;
                                                        uVar23 = 0x5218;
                                                        local_bc = (int *******)0x0;
                                                        uVar24 = 0x1d6;
                                                        local_b0 = (int ******)0x0;
                                                        local_b4 = (int *******)0x0;
                                                        local_b8 = (int *******)0x0;
                                                        local_c4 = (int *******)0x0;
                                                        local_c0 = (int *******)0x0;
                                                        pppppppiVar6 = (int *******)0x0;
                                                        local_a0 = (int *******)0x0;
                                                        local_9c = (int *******)0x0;
                                                        goto LAB_000b9b14;
                                                      }
                                                      iVar10 = -1;
                                                    }
                                                    else {
                                                      pppppiVar22 = (int *****)0x0;
                                                      iVar10 = 0;
                                                      local_54 = pppppppiVar4;
                                                      FUN_00027a8c/*=Py_INCREF*/(pppppppiVar4);
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                    pppppppiVar7 = (int *******)0x0;
LAB_000b9438:
                                                    pppppppiVar4 = local_54;
                                                    if (pppppiVar22 == (int *****)0x0) {
                                                      iVar11 = FUN_00027688/*=Py_IS_TYPE*/(local_54[1],&PyList_Type
                                                                           );
                                                      if (iVar11 == 0) {
                                                        if ((int)pppppppiVar4[2] <= iVar10)
                                                        goto LAB_000b9694;
                                                        local_bc = (int *******)
                                                                   pppppppiVar4[iVar10 + 3];
                                                      }
                                                      else {
                                                        if ((int)pppppppiVar4[2] <= iVar10)
                                                        goto LAB_000b9694;
                                                        local_bc = (int *******)
                                                                   pppppppiVar4[3][iVar10];
                                                      }
                                                      iVar10 = iVar10 + 1;
                                                      FUN_00027a8c/*=Py_INCREF*/(local_bc);
                                                    }
                                                    else {
                                                      local_bc = (int *******)
                                                                 (*(code *)pppppiVar22)(local_54);
                                                      if (local_bc == (int *******)0x0) {
                                                        iVar10 = PyErr_Occurred();
                                                        if (iVar10 == 0) goto LAB_000b9694;
                                                        iVar10 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar10,
                                                  PyExc_StopIteration);
                                                  if (iVar10 == 0) {
                                                    uVar23 = 0x5234;
                                                    uVar24 = 0x1d6;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_c4 = (int *******)0x0;
                                                    local_c0 = (int *******)0x0;
                                                    local_b8 = (int *******)0x0;
                                                    local_b4 = (int *******)0x0;
                                                    pppppppiVar6 = (int *******)0x0;
                                                    local_a0 = (int *******)0x0;
                                                    local_9c = (int *******)0x0;
                                                    local_bc = pppppppiVar7;
                                                    local_b0 = (int ******)0x0;
                                                    goto LAB_000b9b14;
                                                  }
                                                  PyErr_Clear();
LAB_000b9694:
                                                  pppppppiVar25 = (int *******)0x0;
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
                                                  local_54 = (int *******)0x0;
                                                  iVar10 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/,
                                                                        pppppppiVar9);
                                                  if (iVar10 < 0) {
                                                    uVar23 = 0x5259;
                                                    local_b0 = (int ******)0x0;
                                                    uVar24 = 0x1d6;
                                                    local_b4 = (int *******)0x0;
                                                    pppppppiVar4 = (int *******)0x0;
                                                    local_b8 = (int *******)0x0;
                                                    local_c4 = (int *******)0x0;
                                                    local_c0 = (int *******)0x0;
                                                    pppppppiVar6 = (int *******)0x0;
                                                    local_a0 = (int *******)0x0;
                                                    local_9c = (int *******)0x0;
                                                    local_bc = pppppppiVar7;
                                                    goto LAB_000b9b14;
                                                  }
                                                  pppppppiVar8 = (int *******)0x0;
                                                  pppppppiVar6 = (int *******)0x0;
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar9);
                                                  local_90 = (int *******)0x0;
                                                  local_94 = (int *******)0x0;
                                                  local_98 = (int *******)0x0;
                                                  local_c0 = (int *******)0x0;
                                                  local_9c = (int *******)0x0;
                                                  local_a0 = (int *******)0x0;
                                                  local_bc = pppppppiVar7;
                                                  goto LAB_000b96ec;
                                                  }
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(pppppppiVar7);
                                                  pppppppiVar4 = (int *******)PyList_New(0);
                                                  if (pppppppiVar4 == (int *******)0x0) {
                                                    uVar23 = 0x523c;
                                                    uVar24 = 0x1d6;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_c4 = (int *******)0x0;
                                                    local_c0 = (int *******)0x0;
                                                    local_b8 = (int *******)0x0;
                                                    local_b4 = (int *******)0x0;
                                                    pppppppiVar6 = (int *******)0x0;
                                                    local_a0 = (int *******)0x0;
                                                    local_9c = (int *******)0x0;
                                                    local_b0 = (int ******)0x0;
                                                    goto LAB_000b9b14;
                                                  }
                                                  pppppppiVar25 = (int *******)PyList_New(7);
                                                  pppppiVar14 = DAT_0015dc40;
                                                  local_5c = pppppppiVar25;
                                                  if (pppppppiVar25 == (int *******)0x0) {
                                                    uVar23 = 0x523e;
                                                    uVar24 = 0x1d6;
                                                    pppppppiVar25 = (int *******)0x0;
                                                    local_c4 = (int *******)0x0;
                                                    local_c0 = (int *******)0x0;
                                                    local_b8 = (int *******)0x0;
                                                    local_b4 = (int *******)0x0;
                                                    pppppppiVar6 = (int *******)0x0;
                                                    local_a0 = (int *******)0x0;
                                                    local_9c = (int *******)0x0;
                                                    local_b0 = (int ******)0x0;
                                                    goto LAB_000b9b14;
                                                  }
                                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015dc40);
                                                  *pppppppiVar25[3] = pppppiVar14;
                                                  pppppiVar14 = DAT_0015dc48;
                                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015dc48);
                                                  pppppppiVar25[3][1] = pppppiVar14;
                                                  pppppppiVar6 = DAT_0015cc98;
                                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                  pppppppiVar25[3][2] = (int *****)pppppppiVar6;
                                                  FUN_00027a8c/*=Py_INCREF*/();
                                                  pppppppiVar25[3][3] = (int *****)pppppppiVar6;
                                                  FUN_00027a8c/*=Py_INCREF*/();
                                                  pppppppiVar25[3][4] = (int *****)pppppppiVar6;
                                                  FUN_00027a8c/*=Py_INCREF*/(&_Py_TrueStruct);
                                                  ppppppiVar5 = pppppppiVar25[3];
                                                  ppppppiVar5[6] = (int *****)pppppppiVar4;
                                                  ppppppiVar5[5] = (int *****)&_Py_TrueStruct;
                                                  iVar11 = FUN_00027f04(pppppppiVar9,pppppppiVar25);
                                                  if (iVar11 != 0) goto LAB_000bb6e4;
                                                  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar25);
                                                  local_5c = (int *******)0x0;
                                                  pppppppiVar7 = local_bc;
                                                  goto LAB_000b9438;
                                                  }
                                                  uVar23 = 0x520f;
                                                  uVar24 = 0x1d6;
                                                  pppppppiVar25 = (int *******)0x0;
                                                  local_c4 = (int *******)0x0;
                                                  local_c0 = (int *******)0x0;
                                                  local_bc = (int *******)0x0;
                                                  local_b8 = (int *******)0x0;
                                                  local_b4 = (int *******)0x0;
                                                  pppppppiVar6 = (int *******)0x0;
                                                  local_a0 = (int *******)0x0;
                                                  local_9c = (int *******)0x0;
                                                  local_b0 = (int ******)0x0;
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
                }
              }
            }
          }
        }
      }
    }
  }
  goto LAB_000b9b14;
LAB_000bb6e4:
  pppppppiVar4 = (int *******)0x0;
  uVar23 = 0x5255;
  local_b0 = (int ******)0x0;
  uVar24 = 0x1d6;
  local_b4 = (int *******)0x0;
  local_b8 = (int *******)0x0;
  local_c4 = (int *******)0x0;
  local_c0 = (int *******)0x0;
  pppppppiVar6 = pppppppiVar4;
  local_a0 = pppppppiVar4;
  local_9c = pppppppiVar4;
  pppppppiVar25 = pppppppiVar4;
  goto LAB_000b9b14;
code_r0x000bacf0:
  iVar10 = PyErr_Occurred();
  if (iVar10 != 0) {
    iVar10 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar10,PyExc_StopIteration);
    if (iVar10 == 0) {
      uVar23 = 0x5466;
      uVar24 = 0x1df;
      pppppppiVar25 = (int *******)0x0;
      local_a0 = pppppppiVar20;
      goto LAB_000b9b14;
    }
    PyErr_Clear();
  }
LAB_000bad1c:
  pppppppiVar25 = (int *******)0x0;
  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar7);
  pppppppiVar4 = local_60;
  local_54 = (int *******)0x0;
  iVar10 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e13c/*=chk_info*/,local_60);
  if (iVar10 < 0) goto LAB_000bbcec;
  FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
  local_90 = pppppppiVar3;
  local_60 = (int *******)0x0;
  local_94 = pppppppiVar2;
  local_98 = pppppppiVar1;
  pppppppiVar8 = pppppppiVar13;
  local_a0 = pppppppiVar20;
  local_9c = pppppppiVar21;
  goto LAB_000b99f8;
LAB_000bbcec:
  uVar23 = 0x548b;
  uVar24 = 0x1df;
  pppppppiVar4 = (int *******)0x0;
  local_a0 = pppppppiVar20;
LAB_000b9b14:
  puVar19 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar4);
  FUN_00027104/*=Py_XDECREF*/(local_60);
  FUN_00027104/*=Py_XDECREF*/(local_5c);
  FUN_00027104/*=Py_XDECREF*/(local_58);
  FUN_00027104/*=Py_XDECREF*/(local_54);
  FUN_00027104/*=Py_XDECREF*/(local_50);
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar9);
  FUN_00027104/*=Py_XDECREF*/(local_4c);
  FUN_00027104/*=Py_XDECREF*/(local_48);
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar25);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PrtouchApax.cmd_PRES_CHECK",uVar23,uVar24,
               "klippy/extras/prtouch_v3_wrapper.py");
LAB_000b9734:
  FUN_00027104/*=Py_XDECREF*/(local_a4);
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar6);
  FUN_00027104/*=Py_XDECREF*/(local_a0);
  FUN_00027104/*=Py_XDECREF*/(local_9c);
  FUN_00027104/*=Py_XDECREF*/(local_c0);
  FUN_00027104/*=Py_XDECREF*/(local_c4);
  FUN_00027104/*=Py_XDECREF*/(local_b8);
  FUN_00027104/*=Py_XDECREF*/(local_b4);
  FUN_00027104/*=Py_XDECREF*/(local_b0);
  FUN_00027104/*=Py_XDECREF*/(local_bc);
  return puVar19;
}


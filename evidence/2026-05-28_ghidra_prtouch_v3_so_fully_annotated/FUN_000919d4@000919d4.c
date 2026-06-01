/* FUN_000919d4 @ 000919d4 */

undefined * FUN_000919d4(undefined4 param_1,undefined *param_2)

{
  undefined *puVar1;
  int iVar2;
  undefined *puVar3;
  int iVar4;
  undefined *puVar5;
  undefined4 uVar6;
  undefined *puVar7;
  code *pcVar8;
  undefined *puVar9;
  int iVar10;
  undefined *puVar11;
  undefined4 uVar12;
  undefined *puVar13;
  undefined *local_4c;
  undefined *local_44;
  undefined *local_34 [4];
  
  puVar1 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
  if (puVar1 == (undefined *)0x0) {
    uVar6 = 0x8ad9;
  }
  else {
    iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar1,DAT_0015d0c0,0);
    if (iVar2 != 0) {
      FUN_00026bb0/*=Py_DECREF*/(puVar1);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      puVar3 = (undefined *)PyList_New(0);
      if (puVar3 != (undefined *)0x0) {
        uVar6 = *(undefined4 *)(param_2 + 4);
        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar6,&PyList_Type);
        if ((iVar2 == 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar6,&PyTuple_Type), iVar2 == 0)) {
          puVar1 = (undefined *)PyObject_GetIter(param_2);
          if (puVar1 == (undefined *)0x0) {
            uVar6 = 0x8aed;
            local_44 = (undefined *)0x0;
            puVar9 = (undefined *)0x0;
            local_4c = (undefined *)0x0;
            goto LAB_000927c8;
          }
          pcVar8 = *(code **)(*(int *)(puVar1 + 4) + 0x70);
          if (pcVar8 == (code *)0x0) {
            uVar6 = 0x8aef;
            uVar12 = 0x3b0;
            local_4c = (undefined *)0x0;
            puVar9 = (undefined *)0x0;
            puVar5 = (undefined *)0x0;
            local_44 = (undefined *)0x0;
            puVar13 = (undefined *)0x0;
            goto LAB_0009273c;
          }
          iVar2 = -1;
        }
        else {
          pcVar8 = (code *)0x0;
          iVar2 = 0;
          FUN_00027a8c/*=Py_INCREF*/(param_2);
          puVar1 = param_2;
        }
        local_4c = (undefined *)0x0;
LAB_00091aa8:
        if (pcVar8 == (code *)0x0) {
          iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar1 + 4),&PyList_Type);
          if (iVar4 == 0) {
            if (*(int *)(puVar1 + 8) <= iVar2) goto LAB_00091c10;
            puVar9 = *(undefined **)(puVar1 + iVar2 * 4 + 0xc);
          }
          else {
            if (*(int *)(puVar1 + 8) <= iVar2) goto LAB_00091c10;
            puVar9 = *(undefined **)(*(int *)(puVar1 + 0xc) + iVar2 * 4);
          }
          iVar2 = iVar2 + 1;
          FUN_00027a8c/*=Py_INCREF*/(puVar9);
        }
        else {
          puVar9 = (undefined *)(*pcVar8)(puVar1);
          if (puVar9 == (undefined *)0x0) {
            iVar2 = PyErr_Occurred();
            if (iVar2 == 0) goto LAB_00091c10;
            iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
            if (iVar2 == 0) {
              uVar6 = 0x8b0a;
              local_44 = (undefined *)0x0;
              puVar9 = (undefined *)0x0;
              goto LAB_000927c8;
            }
            PyErr_Clear();
LAB_00091c10:
            FUN_00026bb0/*=Py_DECREF*/(puVar1);
            iVar2 = FUN_00026b50(DAT_0015e500/*=stepper_z*/,puVar3,3);
            if (iVar2 < 0) {
              uVar6 = 0x8b27;
              uVar12 = 0x3b0;
              local_44 = (undefined *)0x0;
              puVar9 = (undefined *)0x0;
              goto LAB_00092880;
            }
            FUN_00026bb0/*=Py_DECREF*/(puVar3);
            if (iVar2 != 0) {
              FUN_00027104/*=Py_XDECREF*/(0);
              puVar11 = &_Py_NoneStruct;
              FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
              goto LAB_00091c68;
            }
            puVar1 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
            if (puVar1 == (undefined *)0x0) {
              uVar6 = 0x8b47;
            }
            else {
              iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar1 + 4),&PyMethod_Type);
              if ((iVar2 == 0) || (iVar2 = *(int *)(puVar1 + 0xc), iVar2 == 0)) {
                iVar2 = 0;
                iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar1,DAT_0015e214/*=BED_MESH_CLEAR*/);
              }
              else {
                puVar3 = *(undefined **)(puVar1 + 8);
                FUN_00027a8c/*=Py_INCREF*/(iVar2);
                FUN_00027a8c/*=Py_INCREF*/(puVar3);
                FUN_00026bb0/*=Py_DECREF*/(puVar1);
                iVar4 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar3,iVar2,DAT_0015e214/*=BED_MESH_CLEAR*/);
                puVar1 = puVar3;
              }
              FUN_00027104/*=Py_XDECREF*/(iVar2);
              if (iVar4 != 0) {
                FUN_00026bb0/*=Py_DECREF*/(puVar1);
                FUN_00026bb0/*=Py_DECREF*/(iVar4);
                puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
                if (puVar3 == (undefined *)0x0) {
                  uVar6 = 0x8b61;
                  puVar1 = (undefined *)0x0;
                  puVar9 = (undefined *)0x0;
                  local_44 = (undefined *)0x0;
                }
                else {
                  puVar1 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar3,DAT_0015e4f0/*=kin*/);
                  if (puVar1 == (undefined *)0x0) {
                    uVar6 = 0x8b63;
                    puVar9 = (undefined *)0x0;
                    local_44 = (undefined *)0x0;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(puVar3);
                    puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar1,DAT_0015d534/*=rails*/);
                    if (puVar3 == (undefined *)0x0) {
                      uVar6 = 0x8b66;
                      puVar9 = (undefined *)0x0;
                      local_44 = (undefined *)0x0;
                    }
                    else {
                      FUN_00026bb0/*=Py_DECREF*/(puVar1);
                      puVar1 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar3,2,0);
                      if (puVar1 == (undefined *)0x0) {
                        uVar6 = 0x8b69;
                        puVar9 = (undefined *)0x0;
                        local_44 = (undefined *)0x0;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(puVar3);
                        puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar1,DAT_0015e8c4/*=homing_speed*/);
                        if (puVar3 == (undefined *)0x0) {
                          uVar6 = 0x8b6c;
                          puVar9 = (undefined *)0x0;
                          local_44 = (undefined *)0x0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(puVar1);
                          puVar1 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
                          if (puVar1 == (undefined *)0x0) {
                            uVar6 = 0x8b6f;
                            puVar9 = (undefined *)0x0;
                            local_44 = (undefined *)0x0;
                          }
                          else {
                            puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar1,DAT_0015cd60/*=speed*/);
                            if (puVar9 == (undefined *)0x0) {
                              uVar6 = 0x8b71;
                              local_44 = (undefined *)0x0;
                            }
                            else {
                              FUN_00026bb0/*=Py_DECREF*/(puVar1);
                              local_44 = (undefined *)PyObject_RichCompare(puVar3,puVar9,4);
                              if (local_44 == (undefined *)0x0) {
                                uVar6 = 0x8b74;
                                puVar1 = (undefined *)0x0;
                              }
                              else {
                                iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
                                if (iVar2 < 0) {
                                  uVar6 = 0x8b75;
                                  uVar12 = 0x3b3;
LAB_00092880:
                                  puVar1 = (undefined *)0x0;
                                  puVar5 = puVar1;
                                  puVar13 = (undefined *)0x0;
                                  goto LAB_0009273c;
                                }
                                FUN_00026bb0/*=Py_DECREF*/(local_44);
                                if (iVar2 == 0) {
                                  FUN_00027a8c/*=Py_INCREF*/(puVar9);
                                  puVar5 = puVar9;
                                }
                                else {
                                  FUN_00027a8c/*=Py_INCREF*/(puVar3);
                                  puVar5 = puVar3;
                                }
                                FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                FUN_00027a8c/*=Py_INCREF*/(puVar5);
                                FUN_00026bb0/*=Py_DECREF*/();
                                puVar1 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
                                puVar3 = puVar5;
                                if (puVar1 == (undefined *)0x0) {
                                  uVar6 = 0x8b83;
                                  puVar9 = (undefined *)0x0;
                                  local_44 = (undefined *)0x0;
                                }
                                else {
                                  puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar1,DAT_0015e4f0/*=kin*/);
                                  if (puVar9 == (undefined *)0x0) {
                                    uVar6 = 0x8b85;
                                    local_44 = (undefined *)0x0;
                                  }
                                  else {
                                    FUN_00026bb0/*=Py_DECREF*/(puVar1);
                                    puVar1 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015d534/*=rails*/);
                                    if (puVar1 == (undefined *)0x0) {
                                      uVar6 = 0x8b88;
                                      local_44 = (undefined *)0x0;
                                    }
                                    else {
                                      FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                      puVar9 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar1,2,0);
                                      if (puVar9 != (undefined *)0x0) {
                                        FUN_00026bb0/*=Py_DECREF*/(puVar1);
                                        iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(puVar9,DAT_0015e8c4/*=homing_speed*/,puVar5);
                                        if (iVar2 < 0) {
                                          uVar12 = 0x3b3;
                                          uVar6 = 0x8b8e;
LAB_00092a98:
                                          local_44 = (undefined *)0x0;
                                          goto LAB_00092880;
                                        }
                                        FUN_00026bb0/*=Py_DECREF*/(puVar5);
                                        FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                        puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
                                        if (puVar9 == (undefined *)0x0) {
                                          uVar6 = 0x8b99;
                                          puVar1 = (undefined *)0x0;
                                          puVar3 = (undefined *)0x0;
                                        }
                                        else {
                                          puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015cd60/*=speed*/);
                                          if (puVar3 == (undefined *)0x0) {
                                            uVar6 = 0x8b9b;
                                            puVar1 = (undefined *)0x0;
                                          }
                                          else {
                                            FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                            puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/)
                                            ;
                                            if (puVar9 == (undefined *)0x0) {
                                              uVar6 = 0x8b9e;
                                              puVar1 = (undefined *)0x0;
                                            }
                                            else {
                                              puVar1 = (undefined *)
                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e4f0/*=kin*/);
                                              if (puVar1 == (undefined *)0x0) {
                                                uVar6 = 0x8ba0;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                puVar9 = (undefined *)
                                                         FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar1,DAT_0015d534/*=rails*/);
                                                if (puVar9 == (undefined *)0x0) {
                                                  uVar6 = 0x8ba3;
                                                }
                                                else {
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar1);
                                                  puVar1 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar9,2,0);
                                                  if (puVar1 != (undefined *)0x0) {
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                    iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(puVar1,DAT_0015e8c8/*=second_homing_speed*/,puVar3)
                                                    ;
                                                    if (iVar2 < 0) {
                                                      uVar6 = 0x8ba9;
                                                      uVar12 = 0x3b4;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar5 = (undefined *)0x0;
                                                      local_44 = (undefined *)0x0;
                                                      puVar13 = (undefined *)0x0;
                                                      goto LAB_0009273c;
                                                    }
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar1);
                                                    puVar1 = (undefined *)
                                                             FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
                                                    if (puVar1 == (undefined *)0x0) {
                                                      uVar6 = 0x8bb4;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar3 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      puVar3 = (undefined *)
                                                               FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar1,DAT_0015e4a0/*=lift_speed*/);
                                                      if (puVar3 == (undefined *)0x0) {
                                                        uVar6 = 0x8bb6;
                                                        puVar9 = (undefined *)0x0;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(puVar1);
                                                        puVar1 = (undefined *)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
                                                        if (puVar1 == (undefined *)0x0) {
                                                          uVar6 = 0x8bb9;
                                                          puVar9 = (undefined *)0x0;
                                                        }
                                                        else {
                                                          puVar9 = (undefined *)
                                                                   FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar1,DAT_0015e4f0/*=kin*/)
                                                          ;
                                                          if (puVar9 == (undefined *)0x0) {
                                                            uVar6 = 0x8bbb;
                                                          }
                                                          else {
                                                            FUN_00026bb0/*=Py_DECREF*/(puVar1);
                                                            puVar1 = (undefined *)
                                                                     FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,
                                                  DAT_0015d534/*=rails*/);
                                                  if (puVar1 == (undefined *)0x0) {
                                                    uVar6 = 0x8bbe;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                    puVar9 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar1,2,0);
                                                    if (puVar9 != (undefined *)0x0) {
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar1);
                                                      iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(puVar9,DAT_0015e8cc/*=homing_retract_speed*/,
                                                                           puVar3);
                                                      if (iVar2 < 0) {
                                                        uVar6 = 0x8bc4;
                                                        uVar12 = 0x3b5;
                                                        goto LAB_00092a98;
                                                      }
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                      puVar9 = (undefined *)
                                                               FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e4d0/*=g2x_ahig*/);
                                                      if (puVar9 == (undefined *)0x0) {
                                                        uVar6 = 0x8bcf;
                                                        puVar3 = (undefined *)0x0;
                                                        puVar1 = (undefined *)0x0;
                                                      }
                                                      else {
                                                        puVar3 = (undefined *)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
                                                        if (puVar3 == (undefined *)0x0) {
                                                          uVar6 = 0x8bd1;
                                                          puVar1 = (undefined *)0x0;
                                                        }
                                                        else {
                                                          puVar1 = (undefined *)
                                                                   FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar3,DAT_0015e4f0/*=kin*/)
                                                          ;
                                                          if (puVar1 == (undefined *)0x0) {
                                                            uVar6 = 0x8bd3;
                                                          }
                                                          else {
                                                            FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                                            puVar3 = (undefined *)
                                                                     FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar1,
                                                  DAT_0015d534/*=rails*/);
                                                  if (puVar3 == (undefined *)0x0) {
                                                    uVar6 = 0x8bd6;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar1);
                                                    puVar1 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar3,2,0);
                                                    if (puVar1 != (undefined *)0x0) {
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                                      iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(puVar1,DAT_0015e8d0/*=homing_retract_dist*/,
                                                                           puVar9);
                                                      if (iVar2 < 0) {
                                                        uVar6 = 0x8bdc;
                                                        uVar12 = 0x3b6;
                                                        puVar5 = (undefined *)0x0;
                                                        puVar3 = (undefined *)0x0;
                                                        local_44 = (undefined *)0x0;
                                                        puVar13 = (undefined *)0x0;
                                                        goto LAB_0009273c;
                                                      }
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar1);
                                                      puVar9 = (undefined *)
                                                               FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
                                                      if (puVar9 == (undefined *)0x0) {
                                                        uVar6 = 0x8be7;
                                                      }
                                                      else {
                                                        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                              (puVar9 + 4),
                                                                             &PyMethod_Type);
                                                        if ((iVar2 == 0) ||
                                                           (iVar2 = *(int *)(puVar9 + 0xc),
                                                           iVar2 == 0)) {
                                                          iVar2 = 0;
                                                          iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,DAT_0015e58c/*=M106 S0*/);
                                                        }
                                                        else {
                                                          puVar1 = *(undefined **)(puVar9 + 8);
                                                          FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                                          FUN_00027a8c/*=Py_INCREF*/(puVar1);
                                                          FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                          iVar4 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar1,iVar2,
                                                                               DAT_0015e58c/*=M106 S0*/);
                                                          puVar9 = puVar1;
                                                        }
                                                        FUN_00027104/*=Py_XDECREF*/(iVar2);
                                                        if (iVar4 != 0) {
                                                          FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                          FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                          puVar9 = (undefined *)
                                                                   FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/
                                                                               );
                                                          if (puVar9 == (undefined *)0x0) {
                                                            uVar6 = 0x8c01;
                                                          }
                                                          else {
                                                            iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                                  (puVar9 + 4),
                                                                                 &PyMethod_Type);
                                                            if ((iVar2 == 0) ||
                                                               (iVar2 = *(int *)(puVar9 + 0xc),
                                                               iVar2 == 0)) {
                                                              iVar2 = 0;
                                                              iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,
                                                  DAT_0015e590/*=M106 P2 S0*/);
                                                  }
                                                  else {
                                                    puVar1 = *(undefined **)(puVar9 + 8);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                                    FUN_00027a8c/*=Py_INCREF*/(puVar1);
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                    iVar4 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar1,iVar2,DAT_0015e590/*=M106 P2 S0*/);
                                                    puVar9 = puVar1;
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(iVar2);
                                                  if (iVar4 != 0) {
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                    puVar9 = (undefined *)
                                                             FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d618/*=disturb_ctl*/);
                                                    if (puVar9 == (undefined *)0x0) {
                                                      uVar6 = 0x8c1b;
                                                    }
                                                    else {
                                                      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                            (puVar9 + 4),
                                                                           &PyMethod_Type);
                                                      puVar1 = &_Py_TrueStruct;
                                                      if ((iVar2 == 0) ||
                                                         (iVar2 = *(int *)(puVar9 + 0xc), iVar2 == 0
                                                         )) {
                                                        iVar4 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,&_Py_TrueStruct)
                                                        ;
                                                        iVar2 = 0;
                                                      }
                                                      else {
                                                        puVar3 = *(undefined **)(puVar9 + 8);
                                                        FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                                        FUN_00027a8c/*=Py_INCREF*/(puVar3);
                                                        FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                        iVar4 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar3,iVar2,
                                                                             &_Py_TrueStruct);
                                                        puVar9 = puVar3;
                                                      }
                                                      FUN_00027104/*=Py_XDECREF*/(iVar2);
                                                      if (iVar4 != 0) {
                                                        FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                        puVar9 = (undefined *)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6c0/*=check_reise*/);
                                                        if (puVar9 == (undefined *)0x0) {
                                                          uVar6 = 0x8c35;
                                                          puVar5 = (undefined *)0x0;
                                                          puVar3 = (undefined *)0x0;
                                                          local_44 = (undefined *)0x0;
                                                          puVar13 = (undefined *)0x0;
                                                        }
                                                        else {
                                                          local_44 = (undefined *)
                                                                     FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,
                                                  DAT_0015d79c/*=cmd_TEST_SWAP*/);
                                                  if (local_44 == (undefined *)0x0) {
                                                    uVar6 = 0x8c37;
                                                    puVar5 = (undefined *)0x0;
                                                    puVar3 = (undefined *)0x0;
                                                    puVar13 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                          (local_44 + 4),
                                                                         &PyMethod_Type);
                                                    puVar11 = &_Py_NoneStruct;
                                                    if ((iVar2 == 0) ||
                                                       (iVar2 = *(int *)(local_44 + 0xc), iVar2 == 0
                                                       )) {
                                                      puVar3 = (undefined *)
                                                               FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_44,&_Py_NoneStruct
                                                                           );
                                                      iVar2 = 0;
                                                    }
                                                    else {
                                                      puVar5 = *(undefined **)(local_44 + 8);
                                                      FUN_00027a8c/*=Py_INCREF*/(iVar2);
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar5);
                                                      FUN_00026bb0/*=Py_DECREF*/(local_44);
                                                      puVar3 = (undefined *)
                                                               FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar5,iVar2,
                                                                            &_Py_NoneStruct);
                                                      local_44 = puVar5;
                                                    }
                                                    FUN_00027104/*=Py_XDECREF*/(iVar2);
                                                    if (puVar3 == (undefined *)0x0) {
                                                      uVar6 = 0x8c45;
                                                      puVar5 = (undefined *)0x0;
                                                      puVar13 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(local_44);
                                                      iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar3);
                                                      if (iVar2 < 0) {
                                                        uVar6 = 0x8c48;
                                                        uVar12 = 0x3ba;
                                                        puVar1 = (undefined *)0x0;
                                                        puVar5 = (undefined *)0x0;
                                                        local_44 = (undefined *)0x0;
                                                        puVar13 = (undefined *)0x0;
                                                        goto LAB_0009273c;
                                                      }
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                                      puVar3 = (undefined *)FUN_00027d2c(iVar2 == 0)
                                                      ;
                                                      if (puVar3 == (undefined *)0x0) {
                                                        uVar6 = 0x8c4a;
                                                        puVar5 = (undefined *)0x0;
                                                        local_44 = (undefined *)0x0;
                                                        puVar13 = (undefined *)0x0;
                                                      }
                                                      else {
                                                        if (*(int *)(DAT_0015da8c + 0x14) ==
                                                            DAT_0015e8dc &&
                                                            *(int *)(DAT_0015da8c + 0x10) ==
                                                            DAT_0015e8d8) {
                                                          if (DAT_0015e8e0 == (undefined *)0x0) {
                                                            local_44 = (undefined *)
                                                                       FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd24/*=PR_ERR_CODE_SWAP_PIN_DETECTI*/);
                                                          }
                                                          else {
                                                            FUN_00027a8c/*=Py_INCREF*/();
                                                            local_44 = DAT_0015e8e0;
                                                          }
                                                        }
                                                        else {
                                                          local_44 = (undefined *)
                                                                     FUN_000283f4(DAT_0015dd24/*=PR_ERR_CODE_SWAP_PIN_DETECTI*/,
                                                                                  &DAT_0015e8d8,
                                                                                  &DAT_0015e8e0);
                                                        }
                                                        if (local_44 == (undefined *)0x0) {
                                                          uVar6 = 0x8c4c;
                                                          puVar5 = (undefined *)0x0;
                                                          puVar13 = (undefined *)0x0;
                                                        }
                                                        else {
                                                          iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                                (puVar9 + 4),
                                                                               &PyMethod_Type);
                                                          puVar7 = puVar9;
                                                          if (iVar2 == 0) {
                                                            iVar2 = 0;
                                                            puVar13 = (undefined *)0x0;
                                                          }
                                                          else {
                                                            puVar13 = *(undefined **)(puVar9 + 0xc);
                                                            if (puVar13 == (undefined *)0x0) {
                                                              iVar2 = 0;
                                                            }
                                                            else {
                                                              puVar7 = *(undefined **)(puVar9 + 8);
                                                              FUN_00027a8c/*=Py_INCREF*/(puVar13);
                                                              FUN_00027a8c/*=Py_INCREF*/(puVar7);
                                                              iVar2 = 1;
                                                              FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                            }
                                                          }
                                                          iVar10 = iVar2 + 3;
                                                          uVar6 = *(undefined4 *)(puVar7 + 4);
                                                          iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar6,&
                                                  PyFunction_Type);
                                                  puVar9 = puVar7;
                                                  if (iVar4 == 0) {
                                                    iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar6,&PyCFunction_Type);
                                                    if (((iVar4 == 0) &&
                                                        (iVar4 = PyType_IsSubtype(uVar6,&
                                                  PyCFunction_Type), iVar4 == 0)) ||
                                                  ((*(uint *)(*(int *)(puVar7 + 8) + 8) & 0xffffff8d
                                                   ) != 0x80)) {
                                                    puVar5 = (undefined *)PyTuple_New(iVar10);
                                                    if (puVar5 == (undefined *)0x0) {
                                                      uVar6 = 0x8c6f;
                                                    }
                                                    else {
                                                      if (puVar13 != (undefined *)0x0) {
                                                        *(undefined **)(puVar5 + 0xc) = puVar13;
                                                      }
                                                      *(undefined **)(puVar5 + iVar2 * 4 + 0xc) =
                                                           puVar3;
                                                      FUN_00027a8c/*=Py_INCREF*/(DAT_0015e070/*=TEST_SWAP*/);
                                                      uVar6 = DAT_0015e070/*=TEST_SWAP*/;
                                                      *(undefined **)(puVar5 + iVar2 * 4 + 0x14) =
                                                           local_44;
                                                      *(undefined4 *)(puVar5 + iVar2 * 4 + 0x10) =
                                                           uVar6;
                                                      iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar7,puVar5,0);
                                                      if (iVar2 != 0) goto LAB_000924cc;
                                                      uVar6 = 0x8c7d;
                                                      puVar3 = (undefined *)0x0;
                                                      local_44 = (undefined *)0x0;
                                                      puVar13 = (undefined *)0x0;
                                                    }
                                                  }
                                                  else {
                                                    local_34[1] = (undefined *)DAT_0015e070/*=TEST_SWAP*/;
                                                    local_34[0] = puVar3;
                                                    local_34[2] = local_44;
                                                    iVar2 = FUN_000260b8(puVar7,local_34 + -iVar2,
                                                                         iVar10);
                                                    if (iVar2 != 0) goto LAB_000924b8;
                                                    uVar6 = 0x8c67;
                                                    puVar5 = (undefined *)0x0;
                                                  }
                                                  }
                                                  else {
                                                    local_34[1] = (undefined *)DAT_0015e070/*=TEST_SWAP*/;
                                                    local_34[0] = puVar3;
                                                    local_34[2] = local_44;
                                                    iVar2 = FUN_0002e684(puVar7,local_34 + -iVar2,
                                                                         iVar10);
                                                    if (iVar2 != 0) {
LAB_000924b8:
                                                      FUN_00027104/*=Py_XDECREF*/(puVar13);
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar3);
                                                      puVar5 = local_44;
LAB_000924cc:
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar5);
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                      FUN_00027a8c/*=Py_INCREF*/(&_Py_TrueStruct);
                                                      puVar9 = &_Py_FalseStruct;
                                                      FUN_00027a8c/*=Py_INCREF*/(&_Py_FalseStruct);
                                                      iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e0ec/*=g28_stat*/,
                                                                           &_Py_TrueStruct);
                                                      if (iVar2 < 0) {
                                                        uVar6 = 0x8c8f;
                                                        uVar12 = 0x3bb;
                                                        puVar5 = (undefined *)0x0;
                                                        puVar3 = (undefined *)0x0;
                                                        local_44 = (undefined *)0x0;
                                                        puVar13 = (undefined *)0x0;
                                                        goto LAB_0009273c;
                                                      }
                                                      FUN_00026bb0/*=Py_DECREF*/(&_Py_TrueStruct);
                                                      iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e0f0/*=g29_stat*/,
                                                                           &_Py_FalseStruct);
                                                      if (iVar2 < 0) {
                                                        puVar3 = (undefined *)0x0;
                                                        uVar6 = 0x8c91;
                                                        uVar12 = 0x3bb;
                                                        local_44 = puVar3;
                                                        goto LAB_00092880;
                                                      }
                                                      FUN_00026bb0/*=Py_DECREF*/(&_Py_FalseStruct);
                                                      FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                                                      goto LAB_00091c68;
                                                    }
                                                    uVar6 = 0x8c5d;
                                                    puVar5 = (undefined *)0x0;
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  puVar1 = (undefined *)0x0;
                                                  uVar12 = 0x3ba;
                                                  goto LAB_0009273c;
                                                  }
                                                  uVar6 = 0x8c29;
                                                  }
                                                  puVar1 = (undefined *)0x0;
                                                  uVar12 = 0x3b9;
                                                  puVar5 = puVar1;
                                                  puVar3 = puVar1;
                                                  local_44 = puVar1;
                                                  puVar13 = puVar1;
                                                  goto LAB_0009273c;
                                                  }
                                                  uVar6 = 0x8c0f;
                                                  }
                                                  puVar1 = (undefined *)0x0;
                                                  uVar12 = 0x3b8;
                                                  puVar5 = puVar1;
                                                  puVar3 = puVar1;
                                                  local_44 = puVar1;
                                                  puVar13 = puVar1;
                                                  goto LAB_0009273c;
                                                  }
                                                  uVar6 = 0x8bf5;
                                                  }
                                                  puVar1 = (undefined *)0x0;
                                                  uVar12 = 0x3b7;
                                                  puVar5 = puVar1;
                                                  puVar3 = puVar1;
                                                  local_44 = puVar1;
                                                  puVar13 = puVar1;
                                                  goto LAB_0009273c;
                                                  }
                                                  uVar6 = 0x8bd9;
                                                  }
                                                  }
                                                  }
                                                  }
                                                  puVar5 = (undefined *)0x0;
                                                  uVar12 = 0x3b6;
                                                  local_44 = puVar5;
                                                  puVar13 = puVar5;
                                                  goto LAB_0009273c;
                                                  }
                                                  uVar6 = 0x8bc1;
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  puVar5 = (undefined *)0x0;
                                                  uVar12 = 0x3b5;
                                                  local_44 = puVar5;
                                                  puVar13 = puVar5;
                                                  goto LAB_0009273c;
                                                  }
                                                  uVar6 = 0x8ba6;
                                                }
                                              }
                                            }
                                          }
                                        }
                                        puVar5 = (undefined *)0x0;
                                        uVar12 = 0x3b4;
                                        local_44 = puVar5;
                                        puVar13 = puVar5;
                                        goto LAB_0009273c;
                                      }
                                      uVar6 = 0x8b8b;
                                      local_44 = (undefined *)0x0;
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
                uVar12 = 0x3b3;
                puVar5 = local_44;
                puVar13 = local_44;
                goto LAB_0009273c;
              }
              uVar6 = 0x8b55;
            }
            puVar9 = (undefined *)0x0;
            uVar12 = 0x3b2;
            puVar5 = puVar9;
            puVar3 = puVar9;
            local_44 = puVar9;
            puVar13 = puVar9;
            goto LAB_0009273c;
          }
        }
        FUN_00027104/*=Py_XDECREF*/(local_4c);
        local_44 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e4fc/*=get_name*/);
        local_4c = puVar9;
        if (local_44 == (undefined *)0x0) {
          uVar6 = 0x8b12;
          puVar9 = (undefined *)0x0;
          goto LAB_000927c8;
        }
        iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_44 + 4),&PyMethod_Type);
        if ((iVar4 == 0) || (iVar4 = *(int *)(local_44 + 0xc), iVar4 == 0)) {
          iVar4 = 0;
          puVar9 = (undefined *)FUN_0004adcc(local_44);
        }
        else {
          puVar5 = *(undefined **)(local_44 + 8);
          FUN_00027a8c/*=Py_INCREF*/(iVar4);
          FUN_00027a8c/*=Py_INCREF*/(puVar5);
          FUN_00026bb0/*=Py_DECREF*/(local_44);
          puVar9 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar5,iVar4);
          local_44 = puVar5;
        }
        FUN_00027104/*=Py_XDECREF*/(iVar4);
        if (puVar9 == (undefined *)0x0) {
          uVar6 = 0x8b20;
          goto LAB_000927c8;
        }
        FUN_00026bb0/*=Py_DECREF*/(local_44);
        iVar4 = FUN_00027f04(puVar3,puVar9);
        if (iVar4 != 0) goto LAB_0009284c;
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        goto LAB_00091aa8;
      }
      uVar6 = 0x8ae7;
      puVar1 = (undefined *)0x0;
      local_44 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_4c = (undefined *)0x0;
LAB_000927c8:
      uVar12 = 0x3b0;
      puVar5 = puVar9;
      puVar13 = puVar9;
      goto LAB_0009273c;
    }
    uVar6 = 0x8adb;
  }
  local_4c = (undefined *)0x0;
  uVar12 = 0x3af;
  puVar9 = local_4c;
  puVar5 = local_4c;
  puVar3 = local_4c;
  local_44 = local_4c;
  puVar13 = local_4c;
LAB_0009273c:
  FUN_00027104/*=Py_XDECREF*/(puVar1);
  FUN_00027104/*=Py_XDECREF*/(puVar3);
  FUN_00027104/*=Py_XDECREF*/(puVar9);
  FUN_00027104/*=Py_XDECREF*/(local_44);
  FUN_00027104/*=Py_XDECREF*/(puVar13);
  FUN_00027104/*=Py_XDECREF*/(puVar5);
  puVar11 = (undefined *)0x0;
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper._handle_home_rails_begin",uVar6,
               uVar12,"klippy/extras/prtouch_v3_wrapper.py");
LAB_00091c68:
  FUN_00027104/*=Py_XDECREF*/(local_4c);
  return puVar11;
LAB_0009284c:
  puVar5 = (undefined *)0x0;
  uVar6 = 0x8b23;
  uVar12 = 0x3b0;
  local_44 = puVar5;
  puVar13 = puVar5;
  goto LAB_0009273c;
}


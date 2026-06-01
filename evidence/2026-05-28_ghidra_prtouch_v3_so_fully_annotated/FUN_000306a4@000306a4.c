/* FUN_000306a4 @ 000306a4 */

undefined * FUN_000306a4(undefined4 param_1,undefined4 param_2)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined *puVar11;
  code *pcVar12;
  undefined *puVar13;
  undefined4 uVar14;
  undefined *local_48;
  undefined *local_44;
  undefined *local_40;
  word *local_3c;
  undefined *local_38;
  undefined *local_34;
  undefined *local_30;
  
  puVar1 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cfec/*=cumulative_heating_time*/);
  if (puVar1 == (undefined *)0x0) {
    local_3c = (word *)0x11f6c;
LAB_0003105c:
    puVar4 = (undefined *)0x0;
    uVar14 = 0x7e1;
    puVar10 = puVar4;
    puVar8 = puVar4;
    puVar1 = puVar4;
    puVar9 = puVar4;
    puVar13 = puVar4;
    local_30 = puVar4;
    local_48 = puVar4;
    local_44 = puVar4;
    local_40 = puVar4;
    local_38 = puVar4;
  }
  else {
    FUN_00026bb0/*=Py_DECREF*/();
    puVar11 = &_Py_NoneStruct;
    if (puVar1 == &_Py_NoneStruct) {
LAB_00030758:
      puVar1 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd00/*=gcode*/);
      if (puVar1 == (undefined *)0x0) {
        local_3c = (word *)0x11faa;
        local_40 = (undefined *)0x0;
      }
      else {
        local_40 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar1,DAT_0015e018/*=respond_info*/);
        if (local_40 == (undefined *)0x0) {
          local_3c = (word *)0x11fac;
        }
        else {
          FUN_00026bb0/*=Py_DECREF*/(puVar1);
          iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_40 + 4),&PyMethod_Type);
          if ((iVar2 == 0) || (iVar2 = *(int *)(local_40 + 0xc), iVar2 == 0)) {
            iVar2 = 0;
            iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_40,DAT_0015e01c/*=Configuration parameters are empty*/);
          }
          else {
            puVar1 = *(undefined **)(local_40 + 8);
            FUN_00027a8c/*=Py_INCREF*/(iVar2);
            FUN_00027a8c/*=Py_INCREF*/(puVar1);
            FUN_00026bb0/*=Py_DECREF*/(local_40);
            iVar3 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar1,iVar2,DAT_0015e01c/*=Configuration parameters are empty*/);
            local_40 = puVar1;
          }
          FUN_00027104/*=Py_XDECREF*/(iVar2);
          if (iVar3 != 0) {
LAB_000309c8:
            FUN_00026bb0/*=Py_DECREF*/(local_40);
            FUN_00026bb0/*=Py_DECREF*/(iVar3);
            FUN_00027104/*=Py_XDECREF*/(0);
            FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
            local_38 = (undefined *)0x0;
            local_30 = (undefined *)0x0;
            puVar13 = (undefined *)0x0;
            goto LAB_000309f8;
          }
          local_3c = (word *)0x11fbb;
          puVar1 = (undefined *)0x0;
        }
      }
      local_38 = (undefined *)0x0;
      uVar14 = 0x7e3;
      puVar4 = local_38;
      puVar10 = local_38;
      puVar8 = local_38;
      puVar9 = local_38;
      puVar13 = local_38;
      local_30 = local_38;
      local_48 = local_38;
      local_44 = local_38;
    }
    else {
      puVar1 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cff4/*=temp_non_linaer_a_list*/);
      if (puVar1 == (undefined *)0x0) {
        local_3c = (word *)0x11f76;
        goto LAB_0003105c;
      }
      FUN_00026bb0/*=Py_DECREF*/();
      if (puVar1 == &_Py_NoneStruct) goto LAB_00030758;
      puVar1 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cffc/*=temp_non_linaer_b_list*/);
      if (puVar1 == (undefined *)0x0) {
        local_3c = (word *)0x11f88;
LAB_00031124:
        puVar4 = (undefined *)0x0;
        uVar14 = 0x7e2;
        puVar10 = puVar4;
        puVar8 = puVar4;
        puVar1 = puVar4;
        puVar9 = puVar4;
        puVar13 = puVar4;
        local_30 = puVar4;
        local_48 = puVar4;
        local_44 = puVar4;
        local_40 = puVar4;
        local_38 = puVar4;
        goto LAB_00031064;
      }
      FUN_00026bb0/*=Py_DECREF*/();
      if (puVar1 == &_Py_NoneStruct) goto LAB_00030758;
      puVar1 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d004/*=temp_non_linaer_c_list*/);
      if (puVar1 == (undefined *)0x0) {
        local_3c = (word *)0x11f92;
        goto LAB_00031124;
      }
      FUN_00026bb0/*=Py_DECREF*/();
      if (puVar1 == &_Py_NoneStruct) goto LAB_00030758;
      puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cfec/*=cumulative_heating_time*/);
      if (puVar4 == (undefined *)0x0) {
        local_3c = (word *)0x11fdb;
        uVar14 = 0x7e5;
        puVar10 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar1 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar13 = (undefined *)0x0;
        local_30 = (undefined *)0x0;
        local_48 = (undefined *)0x0;
        local_44 = (undefined *)0x0;
        local_40 = (undefined *)0x0;
        local_38 = (undefined *)0x0;
      }
      else {
        iVar2 = PyObject_Size();
        if (iVar2 == -1) {
          uVar14 = 0x7e5;
          local_3c = (word *)0x11fdd;
LAB_00031208:
          puVar1 = (undefined *)0x0;
LAB_00031224:
          local_40 = (undefined *)0x0;
          local_44 = (undefined *)0x0;
          local_48 = (undefined *)0x0;
          local_38 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar13 = (undefined *)0x0;
          local_30 = (undefined *)0x0;
        }
        else {
          FUN_00026bb0/*=Py_DECREF*/(puVar4);
          puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cff4/*=temp_non_linaer_a_list*/);
          if (puVar4 == (undefined *)0x0) {
            local_3c = &WORD_00011fe8;
            uVar14 = 0x7e6;
            puVar10 = (undefined *)0x0;
            puVar8 = (undefined *)0x0;
            puVar1 = (undefined *)0x0;
            puVar9 = (undefined *)0x0;
            puVar13 = (undefined *)0x0;
            local_30 = (undefined *)0x0;
            local_48 = (undefined *)0x0;
            local_44 = (undefined *)0x0;
            local_40 = (undefined *)0x0;
            local_38 = (undefined *)0x0;
          }
          else {
            iVar3 = PyObject_Size();
            if (iVar3 == -1) {
              uVar14 = 0x7e6;
              local_3c = &WORD_00011fea;
              goto LAB_00031208;
            }
            FUN_00026bb0/*=Py_DECREF*/(puVar4);
            puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cffc/*=temp_non_linaer_b_list*/);
            if (puVar4 == (undefined *)0x0) {
              local_3c = (word *)0x11ff5;
              uVar14 = 0x7e7;
              puVar10 = (undefined *)0x0;
              puVar8 = (undefined *)0x0;
              puVar1 = (undefined *)0x0;
              puVar9 = (undefined *)0x0;
              puVar13 = (undefined *)0x0;
              local_30 = (undefined *)0x0;
              local_48 = (undefined *)0x0;
              local_44 = (undefined *)0x0;
              local_40 = (undefined *)0x0;
              local_38 = (undefined *)0x0;
              goto LAB_00031064;
            }
            iVar5 = PyObject_Size();
            if (iVar5 == -1) {
              uVar14 = 0x7e7;
              local_3c = (word *)0x11ff7;
              goto LAB_00031208;
            }
            FUN_00026bb0/*=Py_DECREF*/(puVar4);
            puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d004/*=temp_non_linaer_c_list*/);
            if (puVar4 == (undefined *)0x0) {
              local_3c = &WORD_00012002;
              uVar14 = 0x7e8;
              puVar10 = (undefined *)0x0;
              puVar8 = (undefined *)0x0;
              puVar1 = (undefined *)0x0;
              puVar9 = (undefined *)0x0;
              puVar13 = (undefined *)0x0;
              local_30 = (undefined *)0x0;
              local_48 = (undefined *)0x0;
              local_44 = (undefined *)0x0;
              local_40 = (undefined *)0x0;
              local_38 = (undefined *)0x0;
              goto LAB_00031064;
            }
            iVar6 = PyObject_Size();
            if (iVar6 == -1) {
              local_3c = &WORD_00012004;
              uVar14 = 0x7e8;
              goto LAB_00031208;
            }
            FUN_00026bb0/*=Py_DECREF*/(puVar4);
            if (((iVar2 == iVar3) && (iVar2 == iVar5)) && (iVar2 == iVar6)) {
              puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015e024/*=get_int*/);
              if (puVar4 == (undefined *)0x0) {
                local_3c = &WORD_00012058;
                puVar1 = (undefined *)0x0;
                local_38 = (undefined *)0x0;
              }
              else {
                puVar1 = (undefined *)PyDict_New();
                if (puVar1 == (undefined *)0x0) {
                  local_3c = &WORD_0001205a;
                  local_38 = (undefined *)0x0;
                }
                else {
                  iVar2 = PyDict_SetItem(puVar1,DAT_0015d13c/*=default*/,&_Py_NoneStruct);
                  if (iVar2 < 0) {
                    local_3c = &WORD_0001205c;
                    uVar14 = 0x7ed;
                    goto LAB_00031224;
                  }
                  puVar13 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar4,DAT_0015d2ec,puVar1);
                  if (puVar13 != (undefined *)0x0) {
                    FUN_00026bb0/*=Py_DECREF*/(puVar4);
                    FUN_00026bb0/*=Py_DECREF*/(puVar1);
                    if (puVar13 == &_Py_NoneStruct) {
                      puVar1 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd00/*=gcode*/);
                      if (puVar1 == (undefined *)0x0) {
                        local_3c = &WORD_00012076;
                        puVar4 = (undefined *)0x0;
                      }
                      else {
                        puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar1,DAT_0015e018/*=respond_info*/);
                        if (puVar4 == (undefined *)0x0) {
                          local_3c = &WORD_00012078;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(puVar1);
                          iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4),&PyMethod_Type);
                          if ((iVar2 == 0) || (iVar2 = *(int *)(puVar4 + 0xc), iVar2 == 0)) {
                            iVar2 = 0;
                            iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar4,DAT_0015e028/*=Missing HEATING_TIME parameter*/);
                          }
                          else {
                            puVar1 = *(undefined **)(puVar4 + 8);
                            FUN_00027a8c/*=Py_INCREF*/(iVar2);
                            FUN_00027a8c/*=Py_INCREF*/(puVar1);
                            FUN_00026bb0/*=Py_DECREF*/(puVar4);
                            iVar3 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar1,iVar2,DAT_0015e028/*=Missing HEATING_TIME parameter*/);
                            puVar4 = puVar1;
                          }
                          FUN_00027104/*=Py_XDECREF*/(iVar2);
                          if (iVar3 != 0) {
                            FUN_00026bb0/*=Py_DECREF*/(puVar4);
                            local_30 = (undefined *)0x0;
                            FUN_00026bb0/*=Py_DECREF*/(iVar3);
                            FUN_00027104/*=Py_XDECREF*/(0);
                            FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                            local_38 = (undefined *)0x0;
                            puVar11 = &_Py_NoneStruct;
                            goto LAB_000309f8;
                          }
                          local_3c = (word *)0x12087;
                          puVar1 = (undefined *)0x0;
                        }
                      }
                      local_38 = (undefined *)0x0;
                      uVar14 = 0x7ef;
                      puVar10 = local_38;
                      puVar8 = local_38;
                      puVar9 = local_38;
                      local_30 = local_38;
                      local_48 = local_38;
                      local_44 = local_38;
                      local_40 = local_38;
                      goto LAB_00031064;
                    }
                    local_40 = DAT_0015cc98;
                    FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                    puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cfec/*=cumulative_heating_time*/);
                    puVar1 = puVar4;
                    if (puVar4 == (undefined *)0x0) {
                      local_3c = (word *)0x120a9;
                      local_30 = (undefined *)0x0;
                      local_38 = (undefined *)0x0;
LAB_000314f8:
                      local_44 = (undefined *)0x0;
                      uVar14 = 0x7f2;
                      puVar10 = local_44;
                      puVar8 = local_44;
                      puVar9 = local_44;
                      local_48 = local_44;
                      goto LAB_00031064;
                    }
                    uVar14 = *(undefined4 *)(puVar4 + 4);
                    iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyList_Type);
                    if ((iVar2 == 0) && (iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyTuple_Type), iVar2 == 0)) {
                      puVar1 = (undefined *)PyObject_GetIter(puVar4);
                      if (puVar1 == (undefined *)0x0) {
                        local_3c = (word *)0x120af;
                        local_30 = (undefined *)0x0;
                        local_38 = (undefined *)0x0;
                        goto LAB_000314f8;
                      }
                      pcVar12 = *(code **)(*(int *)(puVar1 + 4) + 0x70);
                      if (pcVar12 == (code *)0x0) {
                        uVar14 = 0x7f2;
                        local_3c = (word *)0x120b1;
                        puVar10 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_30 = (undefined *)0x0;
                        local_48 = (undefined *)0x0;
                        local_44 = (undefined *)0x0;
                        local_38 = (undefined *)0x0;
                        goto LAB_00031064;
                      }
                      iVar2 = -1;
                    }
                    else {
                      pcVar12 = (code *)0x0;
                      iVar2 = 0;
                      FUN_00027a8c/*=Py_INCREF*/(puVar4);
                    }
                    FUN_00026bb0/*=Py_DECREF*/(puVar4);
                    local_34 = (undefined *)0x0;
                    local_30 = (undefined *)0x0;
                    puVar7 = local_40;
                    do {
                      local_40 = puVar7;
                      if (pcVar12 == (code *)0x0) {
                        iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar1 + 4),&PyList_Type);
                        if (iVar3 == 0) {
                          if (*(int *)(puVar1 + 8) <= iVar2) goto LAB_00030fe4;
                          local_38 = *(undefined **)(puVar1 + iVar2 * 4 + 0xc);
                        }
                        else {
                          if (*(int *)(puVar1 + 8) <= iVar2) goto LAB_00030fe4;
                          local_38 = *(undefined **)(*(int *)(puVar1 + 0xc) + iVar2 * 4);
                        }
                        iVar2 = iVar2 + 1;
                        FUN_00027a8c/*=Py_INCREF*/(local_38);
                      }
                      else {
                        local_38 = (undefined *)(*pcVar12)(puVar1);
                        if (local_38 == (undefined *)0x0) {
                          iVar2 = PyErr_Occurred();
                          if (iVar2 == 0) goto LAB_00030fe4;
                          iVar2 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar2,PyExc_StopIteration);
                          if (iVar2 != 0) {
                            PyErr_Clear();
                            goto LAB_00030fe4;
                          }
                          local_38 = local_34;
                          local_3c = (word *)0x120cd;
                          puVar4 = (undefined *)0x0;
                          goto LAB_000314f8;
                        }
                      }
                      FUN_00027104/*=Py_XDECREF*/(local_34);
                      FUN_00027a8c/*=Py_INCREF*/(local_40);
                      FUN_00027104/*=Py_XDECREF*/(local_30);
                      puVar7 = (undefined *)FUN_0002a030(local_40,DAT_0015ccc4,1,0);
                      if (puVar7 == (undefined *)0x0) {
                        local_3c = (word *)0x120d7;
                        puVar4 = (undefined *)0x0;
                        local_30 = local_40;
                        goto LAB_000314f8;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(local_40);
                      puVar4 = (undefined *)PyObject_RichCompare(local_38,puVar13,2);
                      if (puVar4 == (undefined *)0x0) {
                        local_3c = &WORD_000120e4;
                        uVar14 = 0x7f3;
                        puVar10 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_30 = local_40;
                        local_48 = (undefined *)0x0;
                        local_44 = (undefined *)0x0;
                        local_40 = puVar7;
                        goto LAB_00031064;
                      }
                      iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
                      if (iVar3 < 0) {
                        uVar14 = 0x7f3;
                        local_3c = (word *)0x120e5;
                        goto LAB_000315cc;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(puVar4);
                      local_34 = local_38;
                      local_30 = local_40;
                    } while (iVar3 == 0);
                    puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cff4/*=temp_non_linaer_a_list*/);
                    if (puVar4 == (undefined *)0x0) {
                      local_3c = &WORD_000120f0;
                      puVar8 = (undefined *)0x0;
                    }
                    else {
                      puVar8 = (undefined *)FUN_0002e468(puVar4,local_40);
                      if (puVar8 != (undefined *)0x0) {
                        FUN_00026bb0/*=Py_DECREF*/(puVar4);
                        iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015cfcc/*=temp_non_linaer_a*/,puVar8);
                        if (iVar2 < 0) {
                          uVar14 = 0x7f4;
                          local_3c = (word *)0x120f5;
LAB_0003162c:
                          puVar4 = (undefined *)0x0;
                          local_44 = (undefined *)0x0;
                          local_48 = (undefined *)0x0;
                          puVar10 = puVar4;
                          puVar9 = puVar4;
                          local_30 = local_40;
                          local_40 = puVar7;
                          goto LAB_00031064;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(puVar8);
                        puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cffc/*=temp_non_linaer_b_list*/);
                        if (puVar8 == (undefined *)0x0) {
                          local_3c = (word *)0x120ff;
                          puVar4 = (undefined *)0x0;
                        }
                        else {
                          puVar4 = (undefined *)FUN_0002e468(puVar8,local_40);
                          if (puVar4 != (undefined *)0x0) {
                            FUN_00026bb0/*=Py_DECREF*/(puVar8);
                            iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015cfd4/*=temp_non_linaer_b*/,puVar4);
                            if (iVar2 < 0) {
                              local_3c = &WORD_00012104;
                              uVar14 = 0x7f5;
LAB_000315cc:
                              local_44 = (undefined *)0x0;
                              local_48 = (undefined *)0x0;
                              puVar10 = (undefined *)0x0;
                              puVar8 = (undefined *)0x0;
                              puVar9 = (undefined *)0x0;
                              local_30 = local_40;
                              local_40 = puVar7;
                            }
                            else {
                              FUN_00026bb0/*=Py_DECREF*/(puVar4);
                              puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d004/*=temp_non_linaer_c_list*/);
                              if (puVar4 == (undefined *)0x0) {
                                local_3c = &WORD_0001210e;
                                puVar8 = (undefined *)0x0;
                              }
                              else {
                                puVar8 = (undefined *)FUN_0002e468(puVar4,local_40);
                                if (puVar8 != (undefined *)0x0) {
                                  FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                  iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015cfdc/*=temp_non_linaer_c*/,puVar8);
                                  if (iVar2 < 0) {
                                    local_3c = (word *)0x12113;
                                    uVar14 = 0x7f6;
                                    goto LAB_0003162c;
                                  }
                                  FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd00/*=gcode*/);
                                  if (puVar4 == (undefined *)0x0) {
                                    local_3c = (word *)0x1211d;
                                    puVar10 = (undefined *)0x0;
                                    local_48 = (undefined *)0x0;
                                  }
                                  else {
                                    local_48 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar4,DAT_0015e018/*=respond_info*/);
                                    if (local_48 != (undefined *)0x0) {
                                      FUN_00026bb0/*=Py_DECREF*/(puVar4);
                                      puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cfcc/*=temp_non_linaer_a*/);
                                      if (puVar4 == (undefined *)0x0) {
                                        local_3c = &WORD_0001212a;
                                        puVar10 = (undefined *)0x0;
                                        puVar9 = (undefined *)0x0;
                                        local_44 = (undefined *)0x0;
                                      }
                                      else {
                                        local_44 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cfd4/*=temp_non_linaer_b*/);
                                        if (local_44 == (undefined *)0x0) {
                                          local_3c = &WORD_0001212c;
                                          puVar10 = (undefined *)0x0;
                                          puVar9 = (undefined *)0x0;
                                        }
                                        else {
                                          puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015cfdc/*=temp_non_linaer_c*/);
                                          if (puVar9 == (undefined *)0x0) {
                                            local_3c = &WORD_0001212e;
                                            puVar10 = (undefined *)0x0;
                                          }
                                          else {
                                            puVar10 = (undefined *)PyTuple_New(3);
                                            uVar14 = DAT_0015e02c/*=revise temp_non_linaer; a=%s, b=%s, c=%s*/;
                                            if (puVar10 != (undefined *)0x0) {
                                              *(undefined **)(puVar10 + 0xc) = puVar4;
                                              *(undefined **)(puVar10 + 0x10) = local_44;
                                              *(undefined **)(puVar10 + 0x14) = puVar9;
                                              iVar2 = PyUnicode_Format(uVar14,puVar10);
                                              if (iVar2 == 0) {
                                                local_3c = (word *)&DAT_00012143;
                                                puVar4 = (undefined *)0x0;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(puVar10);
                                                iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_48 + 4),
                                                                     &PyMethod_Type);
                                                if ((iVar3 == 0) ||
                                                   (iVar3 = *(int *)(local_48 + 0xc), iVar3 == 0)) {
                                                  iVar3 = 0;
                                                  iVar5 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_48,iVar2);
                                                }
                                                else {
                                                  puVar4 = *(undefined **)(local_48 + 8);
                                                  FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                                  FUN_00027a8c/*=Py_INCREF*/(puVar4);
                                                  FUN_00026bb0/*=Py_DECREF*/(local_48);
                                                  iVar5 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar4,iVar3,iVar2);
                                                  local_48 = puVar4;
                                                }
                                                FUN_00027104/*=Py_XDECREF*/(iVar3);
                                                FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                if (iVar5 != 0) {
                                                  FUN_00026bb0/*=Py_DECREF*/(local_48);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                  local_40 = puVar7;
LAB_00030fe4:
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar1);
                                                  FUN_00026bb0/*=Py_DECREF*/(local_40);
                                                  FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                                                  local_38 = local_34;
                                                  goto LAB_000309f8;
                                                }
                                                local_3c = (word *)&DAT_00012153;
                                                puVar4 = (undefined *)0x0;
                                                puVar10 = (undefined *)0x0;
                                              }
                                              goto LAB_0003180c;
                                            }
                                            local_3c = &WORD_00012130;
                                          }
                                        }
                                      }
                                      uVar14 = 0x7f8;
                                      puVar8 = puVar10;
                                      local_30 = local_40;
                                      local_40 = puVar7;
                                      goto LAB_00031064;
                                    }
                                    local_3c = (word *)0x1211f;
                                    puVar10 = (undefined *)0x0;
                                  }
LAB_0003180c:
                                  local_44 = (undefined *)0x0;
                                  uVar14 = 0x7f7;
                                  puVar8 = (undefined *)0x0;
                                  puVar9 = local_44;
                                  local_30 = local_40;
                                  local_40 = puVar7;
                                  goto LAB_00031064;
                                }
                                local_3c = &WORD_00012110;
                              }
                              uVar14 = 0x7f6;
                              puVar10 = puVar8;
                              puVar9 = puVar8;
                              local_30 = local_40;
                              local_48 = puVar8;
                              local_44 = puVar8;
                              local_40 = puVar7;
                            }
                            goto LAB_00031064;
                          }
                          local_3c = (word *)0x12101;
                        }
                        uVar14 = 0x7f5;
                        puVar10 = puVar4;
                        puVar9 = puVar4;
                        local_30 = local_40;
                        local_48 = puVar4;
                        local_44 = puVar4;
                        local_40 = puVar7;
                        goto LAB_00031064;
                      }
                      local_3c = &WORD_000120f2;
                    }
                    uVar14 = 0x7f4;
                    puVar10 = puVar8;
                    puVar9 = puVar8;
                    local_30 = local_40;
                    local_48 = puVar8;
                    local_44 = puVar8;
                    local_40 = puVar7;
                    goto LAB_00031064;
                  }
                  local_3c = (word *)0x1205d;
                  local_38 = puVar13;
                }
              }
              uVar14 = 0x7ed;
              puVar10 = local_38;
              puVar8 = local_38;
              puVar9 = local_38;
              puVar13 = local_38;
              local_30 = local_38;
              local_48 = local_38;
              local_44 = local_38;
              local_40 = local_38;
              goto LAB_00031064;
            }
            puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd00/*=gcode*/);
            if (puVar4 == (undefined *)0x0) {
              local_3c = (word *)0x12027;
              puVar1 = (undefined *)0x0;
              local_40 = puVar4;
            }
            else {
              local_40 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar4,DAT_0015e018/*=respond_info*/);
              if (local_40 == (undefined *)0x0) {
                local_3c = (word *)0x12029;
                puVar1 = local_40;
                local_40 = puVar4;
              }
              else {
                FUN_00026bb0/*=Py_DECREF*/(puVar4);
                iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_40 + 4),&PyMethod_Type);
                if ((iVar2 == 0) || (iVar2 = *(int *)(local_40 + 0xc), iVar2 == 0)) {
                  iVar2 = 0;
                  iVar3 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_40,DAT_0015e020/*=The number of configuration parameters is not equal*/);
                }
                else {
                  puVar1 = *(undefined **)(local_40 + 8);
                  FUN_00027a8c/*=Py_INCREF*/(iVar2);
                  FUN_00027a8c/*=Py_INCREF*/(puVar1);
                  FUN_00026bb0/*=Py_DECREF*/(local_40);
                  iVar3 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar1,iVar2,DAT_0015e020/*=The number of configuration parameters is not equal*/);
                  local_40 = puVar1;
                }
                FUN_00027104/*=Py_XDECREF*/(iVar2);
                if (iVar3 != 0) goto LAB_000309c8;
                local_3c = &WORD_00012038;
                puVar1 = local_40;
                local_40 = (undefined *)0x0;
              }
            }
            local_38 = (undefined *)0x0;
            uVar14 = 0x7ea;
            puVar4 = local_38;
            puVar10 = local_38;
            puVar8 = local_38;
            puVar9 = local_38;
            puVar13 = local_38;
            local_30 = local_38;
            local_48 = local_38;
            local_44 = local_38;
          }
        }
      }
    }
  }
LAB_00031064:
  puVar11 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(puVar4);
  FUN_00027104/*=Py_XDECREF*/(puVar1);
  FUN_00027104/*=Py_XDECREF*/(local_40);
  FUN_00027104/*=Py_XDECREF*/(puVar8);
  FUN_00027104/*=Py_XDECREF*/(local_48);
  FUN_00027104/*=Py_XDECREF*/(local_44);
  FUN_00027104/*=Py_XDECREF*/(puVar9);
  FUN_00027104/*=Py_XDECREF*/(puVar10);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_SET_CUMULATIVE_HEATING_TIME",
               local_3c,uVar14,"klippy/extras/prtouch_v3_wrapper.py");
LAB_000309f8:
  FUN_00027104/*=Py_XDECREF*/(puVar13);
  FUN_00027104/*=Py_XDECREF*/(local_30);
  FUN_00027104/*=Py_XDECREF*/(local_38);
  return puVar11;
}


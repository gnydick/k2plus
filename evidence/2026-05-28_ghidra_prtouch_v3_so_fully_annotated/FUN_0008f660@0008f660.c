/* FUN_0008f660 @ 0008f660 */

/* WARNING: Type propagation algorithm not settling */

undefined * FUN_0008f660(undefined4 param_1)

{
  int ****ppppiVar1;
  int *******pppppppiVar2;
  int *******pppppppiVar3;
  int *******pppppppiVar4;
  int *******pppppppiVar5;
  int ******ppppppiVar6;
  int iVar7;
  int iVar8;
  int *******pppppppiVar9;
  int *******pppppppiVar10;
  int *******pppppppiVar11;
  int *******pppppppiVar12;
  int *******pppppppiVar13;
  int *******pppppppiVar14;
  int *******pppppppiVar15;
  int *******pppppppiVar16;
  int *****pppppiVar17;
  undefined *puVar18;
  int *****pppppiVar19;
  int *******pppppppiVar20;
  undefined4 uVar21;
  int iVar22;
  undefined4 uVar23;
  int *******local_8c;
  int *******local_88;
  int *******local_84;
  int *******local_80;
  int *******local_7c;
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
  
  local_54 = (int *******)0x0;
  local_4c = (int *******)0x0;
  local_48 = (int *******)0x0;
  local_44 = (int *******)0x0;
  local_40 = (int *******)0x0;
  pppppppiVar3 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e050/*=step*/);
  local_50 = pppppppiVar3;
  if (pppppppiVar3 == (int *******)0x0) {
    uVar21 = 0x910c;
LAB_00090a18:
    local_7c = (int *******)0x0;
    uVar23 = 0x3dd;
    pppppppiVar3 = local_7c;
    pppppppiVar5 = local_7c;
    pppppppiVar9 = local_7c;
    pppppppiVar4 = local_7c;
    pppppppiVar20 = local_7c;
    pppppppiVar10 = local_7c;
    local_8c = local_7c;
    local_88 = local_7c;
    local_84 = local_7c;
    local_80 = local_7c;
  }
  else {
    pppppppiVar4 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar3,DAT_0015e044/*=cmd_stop*/);
    local_4c = pppppppiVar4;
    if (pppppppiVar4 == (int *******)0x0) {
      uVar21 = 0x910e;
      goto LAB_00090a18;
    }
    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
    pppppppiVar3 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar4,DAT_0015e014/*=send*/);
    local_50 = pppppppiVar3;
    if (pppppppiVar3 == (int *******)0x0) {
      uVar21 = 0x9111;
      goto LAB_00090a18;
    }
    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
    pppppppiVar4 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e050/*=step*/);
    local_4c = pppppppiVar4;
    if (pppppppiVar4 == (int *******)0x0) {
      uVar21 = 0x9114;
      goto LAB_00090a18;
    }
    pppppppiVar5 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar4,DAT_0015e048/*=oid*/);
    local_48 = pppppppiVar5;
    if (pppppppiVar5 == (int *******)0x0) {
      uVar21 = 0x9116;
      goto LAB_00090a18;
    }
    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
    ppppppiVar6 = (int ******)PyList_New(1);
    if (ppppppiVar6 == (int ******)0x0) {
      uVar21 = 0x9119;
      local_4c = (int *******)0x0;
      goto LAB_00090a18;
    }
    *ppppppiVar6[3] = (int ****)pppppppiVar5;
    local_48 = (int *******)0x0;
    local_4c = (int *******)ppppppiVar6;
    iVar7 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar3[1],&PyMethod_Type);
    if ((iVar7 != 0) && (local_48 = (int *******)pppppppiVar3[3], local_48 != (int *******)0x0)) {
      pppppppiVar4 = (int *******)pppppppiVar3[2];
      FUN_00027a8c/*=Py_INCREF*/();
      FUN_00027a8c/*=Py_INCREF*/(pppppppiVar4);
      local_50 = pppppppiVar4;
      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
    }
    pppppppiVar4 = local_48;
    pppppppiVar3 = local_50;
    if (local_48 == (int *******)0x0) {
      pppppppiVar5 = (int *******)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_50,ppppppiVar6);
    }
    else {
      pppppppiVar5 = (int *******)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_50,local_48,ppppppiVar6);
    }
    local_54 = pppppppiVar5;
    FUN_00027104/*=Py_XDECREF*/(pppppppiVar4);
    local_48 = (int *******)0x0;
    FUN_00026bb0/*=Py_DECREF*/(ppppppiVar6);
    local_4c = (int *******)0x0;
    if (pppppppiVar5 == (int *******)0x0) {
      uVar21 = 0x912b;
      goto LAB_00090a18;
    }
    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar5);
    local_54 = (int *******)0x0;
    pppppppiVar3 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
    local_50 = pppppppiVar3;
    if (pppppppiVar3 == (int *******)0x0) {
      uVar21 = 0x9137;
LAB_00090b6c:
      local_7c = (int *******)0x0;
      uVar23 = 0x3de;
      pppppppiVar3 = local_7c;
      pppppppiVar5 = local_7c;
      pppppppiVar9 = local_7c;
      pppppppiVar4 = local_7c;
      pppppppiVar20 = local_7c;
      pppppppiVar10 = local_7c;
      local_8c = local_7c;
      local_88 = local_7c;
      local_84 = local_7c;
      local_80 = local_7c;
    }
    else {
      pppppppiVar4 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar3,DAT_0015e044/*=cmd_stop*/);
      local_4c = pppppppiVar4;
      if (pppppppiVar4 == (int *******)0x0) {
        uVar21 = 0x9139;
        goto LAB_00090b6c;
      }
      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
      pppppppiVar3 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar4,DAT_0015e014/*=send*/);
      local_50 = pppppppiVar3;
      if (pppppppiVar3 == (int *******)0x0) {
        uVar21 = 0x913c;
        goto LAB_00090b6c;
      }
      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
      pppppppiVar4 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
      local_4c = pppppppiVar4;
      if (pppppppiVar4 == (int *******)0x0) {
        uVar21 = 0x913f;
        goto LAB_00090b6c;
      }
      pppppppiVar5 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar4,DAT_0015e048/*=oid*/);
      local_48 = pppppppiVar5;
      if (pppppppiVar5 == (int *******)0x0) {
        uVar21 = 0x9141;
        goto LAB_00090b6c;
      }
      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
      ppppppiVar6 = (int ******)PyList_New(2);
      if (ppppppiVar6 == (int ******)0x0) {
        uVar21 = 0x9144;
        local_4c = (int *******)0x0;
        goto LAB_00090b6c;
      }
      *ppppppiVar6[3] = (int ****)pppppppiVar5;
      ppppiVar1 = DAT_0015ccc4;
      local_4c = (int *******)ppppppiVar6;
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015ccc4);
      ppppppiVar6[3][1] = ppppiVar1;
      local_48 = (int *******)0x0;
      iVar7 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar3[1],&PyMethod_Type);
      if ((iVar7 != 0) && (local_48 = (int *******)pppppppiVar3[3], local_48 != (int *******)0x0)) {
        pppppppiVar4 = (int *******)pppppppiVar3[2];
        FUN_00027a8c/*=Py_INCREF*/();
        FUN_00027a8c/*=Py_INCREF*/(pppppppiVar4);
        local_50 = pppppppiVar4;
        FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
      }
      pppppppiVar4 = local_48;
      pppppppiVar3 = local_50;
      if (local_48 == (int *******)0x0) {
        pppppppiVar5 = (int *******)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_50,ppppppiVar6);
      }
      else {
        pppppppiVar5 = (int *******)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_50,local_48,ppppppiVar6);
      }
      local_54 = pppppppiVar5;
      FUN_00027104/*=Py_XDECREF*/(pppppppiVar4);
      local_48 = (int *******)0x0;
      FUN_00026bb0/*=Py_DECREF*/(ppppppiVar6);
      local_4c = (int *******)0x0;
      if (pppppppiVar5 == (int *******)0x0) {
        uVar21 = 0x9159;
        goto LAB_00090b6c;
      }
      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar5);
      local_54 = (int *******)0x0;
      pppppppiVar3 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
      local_50 = pppppppiVar3;
      if (pppppppiVar3 == (int *******)0x0) {
        uVar21 = 0x9165;
LAB_00090cc0:
        local_7c = (int *******)0x0;
        uVar23 = 0x3e0;
        pppppppiVar3 = local_7c;
        pppppppiVar5 = local_7c;
        pppppppiVar9 = local_7c;
        pppppppiVar4 = local_7c;
        pppppppiVar20 = local_7c;
        pppppppiVar10 = local_7c;
        local_8c = local_7c;
        local_88 = local_7c;
        local_84 = local_7c;
        local_80 = local_7c;
      }
      else {
        pppppppiVar4 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar3,DAT_0015d3a4/*=get_bst_time*/);
        local_4c = pppppppiVar4;
        if (pppppppiVar4 == (int *******)0x0) {
          uVar21 = 0x9167;
          goto LAB_00090cc0;
        }
        FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
        local_50 = (int *******)0x0;
        iVar7 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar4[1],&PyMethod_Type);
        if ((iVar7 != 0) && (local_50 = (int *******)pppppppiVar4[3], local_50 != (int *******)0x0))
        {
          pppppppiVar3 = (int *******)pppppppiVar4[2];
          FUN_00027a8c/*=Py_INCREF*/();
          FUN_00027a8c/*=Py_INCREF*/(pppppppiVar3);
          local_4c = pppppppiVar3;
          FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
        }
        pppppppiVar4 = local_4c;
        pppppppiVar3 = local_50;
        if (local_50 == (int *******)0x0) {
          pppppppiVar5 = (int *******)FUN_0004adcc(local_4c);
        }
        else {
          pppppppiVar5 = (int *******)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_4c,local_50);
        }
        local_54 = pppppppiVar5;
        FUN_00027104/*=Py_XDECREF*/(pppppppiVar3);
        local_50 = (int *******)0x0;
        if (pppppppiVar5 == (int *******)0x0) {
          uVar21 = 0x9176;
          goto LAB_00090cc0;
        }
        FUN_00026bb0/*=Py_DECREF*/(pppppppiVar4);
        local_4c = (int *******)0x0;
        ppppppiVar6 = pppppppiVar5[1];
        iVar7 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar6,&PyTuple_Type);
        if ((iVar7 == 0) && (iVar8 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar6,&PyList_Type), iVar8 == 0)) {
          local_3c = (int *******)&local_4c;
          local_38 = (int *******)&local_50;
          local_34 = (int *******)&local_48;
          local_30 = (int *******)&local_44;
          pppppppiVar3 = (int *******)PyObject_GetIter(pppppppiVar5);
          local_40 = pppppppiVar3;
          if (pppppppiVar3 == (int *******)0x0) {
            uVar21 = 0x91a0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(pppppppiVar5);
            pppppiVar19 = pppppppiVar3[1][0x1c];
            iVar7 = 0;
            local_54 = (int *******)0x0;
            do {
              pppppppiVar4 = (int *******)(*(code *)pppppiVar19)(pppppppiVar3);
              if (pppppppiVar4 == (int *******)0x0) {
                FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
                local_40 = pppppppiVar4;
                iVar8 = FUN_00029ae4();
                if (iVar8 == 0) {
                  FUN_0002662c(iVar7);
                }
                uVar21 = 0x91b1;
                goto LAB_0008fff8;
              }
              pppppppiVar5 = (int *******)(&local_3c + iVar7);
              iVar7 = iVar7 + 1;
              **pppppppiVar5 = (int *****)pppppppiVar4;
            } while (iVar7 != 4);
            uVar21 = (*(code *)pppppiVar19)(pppppppiVar3);
            iVar7 = FUN_00029b70(uVar21,4);
            if (-1 < iVar7) {
              FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
              local_40 = (int *******)0x0;
              goto LAB_0008fb70;
            }
            uVar21 = 0x91a9;
          }
LAB_0008fff8:
          pppppppiVar3 = (int *******)0x0;
          uVar23 = 0x3e0;
          local_80 = (int *******)0x0;
          local_84 = (int *******)0x0;
          local_8c = (int *******)0x0;
          local_7c = (int *******)0x0;
          local_88 = (int *******)0x0;
          pppppppiVar5 = pppppppiVar3;
          pppppppiVar9 = pppppppiVar3;
          pppppppiVar4 = pppppppiVar3;
          pppppppiVar20 = pppppppiVar3;
          pppppppiVar10 = pppppppiVar3;
        }
        else {
          ppppppiVar6 = pppppppiVar5[2];
          if (ppppppiVar6 != (int ******)0x4) {
            if ((int)ppppppiVar6 < 5) {
              if (-1 < (int)ppppppiVar6) {
                FUN_0002662c();
              }
            }
            else {
              FUN_000265fc(4);
            }
            uVar21 = 0x917f;
            goto LAB_0008fff8;
          }
          pppppppiVar3 = (int *******)pppppppiVar5[3];
          if (iVar7 == 0) {
            local_4c = (int *******)*pppppppiVar3;
            local_50 = (int *******)pppppppiVar3[1];
            local_48 = (int *******)pppppppiVar3[2];
            local_44 = (int *******)pppppppiVar3[3];
          }
          else {
            local_50 = (int *******)pppppppiVar5[4];
            local_48 = (int *******)pppppppiVar5[5];
            local_44 = (int *******)pppppppiVar5[6];
            local_4c = pppppppiVar3;
          }
          FUN_00027a8c/*=Py_INCREF*/(local_4c);
          FUN_00027a8c/*=Py_INCREF*/(local_50);
          FUN_00027a8c/*=Py_INCREF*/(local_48);
          FUN_00027a8c/*=Py_INCREF*/(local_44);
          FUN_00026bb0/*=Py_DECREF*/(pppppppiVar5);
          local_54 = (int *******)0x0;
LAB_0008fb70:
          pppppppiVar20 = local_44;
          pppppppiVar5 = local_4c;
          pppppppiVar4 = local_50;
          local_4c = (int *******)0x0;
          local_50 = (int *******)0x0;
          local_88 = local_48;
          local_48 = (int *******)0x0;
          pppppppiVar3 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
          local_44 = pppppppiVar3;
          if (pppppppiVar3 == (int *******)0x0) {
            uVar21 = 0x91c4;
            local_7c = (int *******)0x0;
LAB_00090d44:
            uVar23 = 0x3e1;
            pppppppiVar3 = local_7c;
            pppppppiVar9 = local_7c;
            pppppppiVar10 = local_7c;
            local_8c = local_7c;
            local_84 = local_7c;
            local_80 = local_7c;
          }
          else {
            pppppppiVar9 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar3,DAT_0015e3ec/*=get_position*/);
            local_48 = pppppppiVar9;
            if (pppppppiVar9 == (int *******)0x0) {
              uVar21 = 0x91c6;
              local_7c = (int *******)0x0;
              goto LAB_00090d44;
            }
            FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
            local_44 = (int *******)0x0;
            iVar7 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar9[1],&PyMethod_Type);
            if ((iVar7 != 0) &&
               (local_44 = (int *******)pppppppiVar9[3], local_44 != (int *******)0x0)) {
              pppppppiVar3 = (int *******)pppppppiVar9[2];
              FUN_00027a8c/*=Py_INCREF*/();
              FUN_00027a8c/*=Py_INCREF*/(pppppppiVar3);
              local_48 = pppppppiVar3;
              FUN_00026bb0/*=Py_DECREF*/(pppppppiVar9);
            }
            pppppppiVar9 = local_44;
            pppppppiVar3 = local_48;
            if (local_44 == (int *******)0x0) {
              local_7c = (int *******)FUN_0004adcc(local_48);
            }
            else {
              local_7c = (int *******)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_48,local_44);
            }
            local_54 = local_7c;
            FUN_00027104/*=Py_XDECREF*/(pppppppiVar9);
            local_44 = (int *******)0x0;
            if (local_7c == (int *******)0x0) {
              uVar21 = 0x91d5;
              goto LAB_00090d44;
            }
            FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
            local_48 = (int *******)0x0;
            pppppppiVar3 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc6c/*=pro_idxs*/);
            local_54 = pppppppiVar3;
            if (pppppppiVar3 == (int *******)0x0) {
              uVar21 = 0x91e2;
LAB_00090da4:
              local_80 = (int *******)0x0;
              uVar23 = 0x3e2;
              pppppppiVar3 = local_80;
              pppppppiVar9 = local_80;
              pppppppiVar10 = local_80;
              local_8c = local_80;
              local_84 = local_80;
            }
            else {
              pppppppiVar9 = (int *******)FUN_0002a7b4(local_7c,0,2,0,0,&DAT_0015d0b8,0,1);
              local_48 = pppppppiVar9;
              if (pppppppiVar9 == (int *******)0x0) {
                uVar21 = 0x91e4;
                goto LAB_00090da4;
              }
              pppppppiVar10 = (int *******)PyNumber_Subtract(pppppppiVar20,pppppppiVar5);
              local_44 = pppppppiVar10;
              if (pppppppiVar10 == (int *******)0x0) {
                uVar21 = 0x91e6;
                goto LAB_00090da4;
              }
              pppppppiVar11 = (int *******)FUN_0002a26c(pppppppiVar10,DAT_0015ccc4,1,0);
              local_50 = pppppppiVar11;
              if (pppppppiVar11 == (int *******)0x0) {
                uVar21 = 0x91e8;
                goto LAB_00090da4;
              }
              FUN_00026bb0/*=Py_DECREF*/(pppppppiVar10);
              pppppppiVar10 = (int *******)PyList_New(1);
              local_44 = pppppppiVar10;
              if (pppppppiVar10 == (int *******)0x0) {
                uVar21 = 0x91eb;
                goto LAB_00090da4;
              }
              *pppppppiVar10[3] = (int *****)pppppppiVar11;
              pppppppiVar11 = (int *******)PyNumber_Add(pppppppiVar9,pppppppiVar10);
              local_50 = pppppppiVar11;
              if (pppppppiVar11 == (int *******)0x0) {
                uVar21 = 0x91f0;
                goto LAB_00090da4;
              }
              FUN_00026bb0/*=Py_DECREF*/(pppppppiVar9);
              local_48 = (int *******)0x0;
              FUN_00026bb0/*=Py_DECREF*/(pppppppiVar10);
              local_44 = (int *******)0x0;
              iVar7 = FUN_000304e0(pppppppiVar3,pppppppiVar11);
              if (iVar7 == -1) {
                uVar21 = 0x91f4;
                uVar23 = 0x3e2;
LAB_0008feec:
                local_80 = (int *******)0x0;
                local_84 = (int *******)0x0;
                local_8c = (int *******)0x0;
                pppppppiVar3 = (int *******)0x0;
                pppppppiVar9 = (int *******)0x0;
                pppppppiVar10 = (int *******)0x0;
              }
              else {
                FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
                FUN_00026bb0/*=Py_DECREF*/(pppppppiVar11);
                local_50 = (int *******)0x0;
                pppppppiVar3 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e050/*=step*/);
                local_54 = pppppppiVar3;
                if (pppppppiVar3 == (int *******)0x0) {
                  uVar21 = 0x91ff;
                }
                else {
                  pppppppiVar9 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(pppppppiVar3,DAT_0015d40c/*=get_bst_zoft*/);
                  local_44 = pppppppiVar9;
                  if (pppppppiVar9 == (int *******)0x0) {
                    uVar21 = 0x9201;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
                    local_54 = (int *******)0x0;
                    iVar7 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar9[1],&PyMethod_Type);
                    if ((iVar7 != 0) &&
                       (local_54 = (int *******)pppppppiVar9[3], local_54 != (int *******)0x0)) {
                      pppppppiVar3 = (int *******)pppppppiVar9[2];
                      FUN_00027a8c/*=Py_INCREF*/();
                      FUN_00027a8c/*=Py_INCREF*/(pppppppiVar3);
                      local_44 = pppppppiVar3;
                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar9);
                    }
                    pppppppiVar9 = local_44;
                    pppppppiVar3 = local_54;
                    if (local_54 == (int *******)0x0) {
                      pppppppiVar10 = (int *******)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_44,pppppppiVar4);
                    }
                    else {
                      pppppppiVar10 = (int *******)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_44,local_54,pppppppiVar4);
                    }
                    local_50 = pppppppiVar10;
                    FUN_00027104/*=Py_XDECREF*/(pppppppiVar3);
                    local_54 = (int *******)0x0;
                    if (pppppppiVar10 != (int *******)0x0) {
                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar9);
                      local_44 = (int *******)0x0;
                      ppppppiVar6 = pppppppiVar10[1];
                      iVar7 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar6,&PyTuple_Type);
                      if ((iVar7 == 0) &&
                         (iVar8 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar6,&PyList_Type), iVar8 == 0)) {
                        local_3c = (int *******)&local_44;
                        local_38 = (int *******)&local_54;
                        local_34 = (int *******)&local_48;
                        local_30 = (int *******)&local_4c;
                        local_2c = (int *******)&local_40;
                        pppppppiVar3 = (int *******)PyObject_GetIter(pppppppiVar10);
                        if (pppppppiVar3 == (int *******)0x0) {
                          uVar21 = 0x923d;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(pppppppiVar10);
                          pppppiVar19 = pppppppiVar3[1][0x1c];
                          iVar7 = 0;
                          local_50 = (int *******)0x0;
                          do {
                            pppppiVar17 = (int *****)(*(code *)pppppiVar19)(pppppppiVar3);
                            if (pppppiVar17 == (int *****)0x0) {
                              FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
                              iVar8 = FUN_00029ae4();
                              if (iVar8 == 0) {
                                FUN_0002662c(iVar7);
                              }
                              pppppppiVar3 = (int *******)0x0;
                              uVar21 = 0x924e;
                              goto LAB_000906c0;
                            }
                            pppppppiVar9 = (int *******)(&local_3c + iVar7);
                            iVar7 = iVar7 + 1;
                            **pppppppiVar9 = pppppiVar17;
                          } while (iVar7 != 5);
                          uVar21 = (*(code *)pppppiVar19)(pppppppiVar3);
                          iVar7 = FUN_00029b70(uVar21,5);
                          if (-1 < iVar7) {
                            FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
                            goto LAB_0009011c;
                          }
                          uVar21 = 0x9246;
                        }
LAB_000906c0:
                        uVar23 = 0x3e4;
                        local_80 = (int *******)0x0;
                        local_84 = (int *******)0x0;
                        local_8c = (int *******)0x0;
                        pppppppiVar9 = (int *******)0x0;
                        pppppppiVar10 = (int *******)0x0;
                        goto LAB_0008ff00;
                      }
                      ppppppiVar6 = pppppppiVar10[2];
                      if (ppppppiVar6 != (int ******)0x5) {
                        if ((int)ppppppiVar6 < 6) {
                          if (-1 < (int)ppppppiVar6) {
                            FUN_0002662c();
                          }
                        }
                        else {
                          FUN_000265fc(5);
                        }
                        uVar21 = 0x9219;
                        uVar23 = 0x3e4;
                        goto LAB_0008feec;
                      }
                      pppppppiVar3 = (int *******)pppppppiVar10[3];
                      if (iVar7 == 0) {
                        local_44 = (int *******)*pppppppiVar3;
                        local_54 = (int *******)pppppppiVar3[1];
                        local_48 = (int *******)pppppppiVar3[2];
                        local_4c = (int *******)pppppppiVar3[3];
                        local_40 = (int *******)pppppppiVar3[4];
                      }
                      else {
                        local_54 = (int *******)pppppppiVar10[4];
                        local_48 = (int *******)pppppppiVar10[5];
                        local_4c = (int *******)pppppppiVar10[6];
                        local_40 = (int *******)pppppppiVar10[7];
                        local_44 = pppppppiVar3;
                      }
                      FUN_00027a8c/*=Py_INCREF*/(local_44);
                      FUN_00027a8c/*=Py_INCREF*/(local_54);
                      FUN_00027a8c/*=Py_INCREF*/(local_48);
                      FUN_00027a8c/*=Py_INCREF*/(local_4c);
                      FUN_00027a8c/*=Py_INCREF*/(local_40);
                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar10);
                      local_50 = (int *******)0x0;
LAB_0009011c:
                      pppppppiVar10 = local_40;
                      pppppppiVar9 = local_44;
                      pppppppiVar2 = local_48;
                      pppppppiVar11 = local_4c;
                      pppppppiVar3 = local_54;
                      local_8c = local_54;
                      local_84 = local_48;
                      local_44 = (int *******)0x0;
                      local_80 = local_4c;
                      local_54 = (int *******)0x0;
                      local_48 = (int *******)0x0;
                      local_4c = (int *******)0x0;
                      pppppppiVar12 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
                      local_40 = pppppppiVar12;
                      if (pppppppiVar12 == (int *******)0x0) {
                        uVar21 = 0x9263;
                      }
                      else {
                        pppppppiVar13 = (int *******)PyTuple_New(2);
                        local_4c = pppppppiVar13;
                        if (pppppppiVar13 == (int *******)0x0) {
                          uVar21 = 0x9265;
                        }
                        else {
                          FUN_00027a8c/*=Py_INCREF*/(pppppppiVar5);
                          pppppppiVar13[3] = (int ******)pppppppiVar5;
                          FUN_00027a8c/*=Py_INCREF*/(pppppppiVar4);
                          pppppppiVar13[4] = (int ******)pppppppiVar4;
                          pppppppiVar14 = (int *******)PyUnicode_Format(DAT_0015e8a0/*=pres_bst_indx=%d pres_bst_time=%.3f*/,pppppppiVar13);
                          local_48 = pppppppiVar14;
                          if (pppppppiVar14 == (int *******)0x0) {
                            uVar21 = 0x926d;
                          }
                          else {
                            FUN_00026bb0/*=Py_DECREF*/(pppppppiVar13);
                            local_4c = (int *******)0x0;
                            iVar7 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar12[1],&PyMethod_Type);
                            if ((iVar7 == 0) ||
                               (local_4c = (int *******)pppppppiVar12[3],
                               local_4c == (int *******)0x0)) {
                              iVar7 = 0;
                            }
                            else {
                              pppppppiVar13 = (int *******)pppppppiVar12[2];
                              FUN_00027a8c/*=Py_INCREF*/();
                              FUN_00027a8c/*=Py_INCREF*/(pppppppiVar13);
                              local_40 = pppppppiVar13;
                              FUN_00026bb0/*=Py_DECREF*/(pppppppiVar12);
                              iVar7 = 1;
                            }
                            pppppppiVar13 = local_40;
                            ppppppiVar6 = local_40[1];
                            iVar8 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar6,&PyFunction_Type);
                            pppppppiVar12 = local_4c;
                            iVar22 = iVar7 + 2;
                            if (iVar8 == 0) {
                              iVar8 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar6,&PyCFunction_Type);
                              if (((iVar8 == 0) &&
                                  (iVar8 = PyType_IsSubtype(ppppppiVar6,&PyCFunction_Type),
                                  iVar8 == 0)) || (((uint)pppppppiVar13[2][2] & 0xffffff8d) != 0x80)
                                 ) {
                                pppppppiVar15 = (int *******)PyTuple_New(iVar22);
                                local_54 = pppppppiVar15;
                                if (pppppppiVar15 == (int *******)0x0) {
                                  uVar21 = 0x928f;
                                }
                                else {
                                  if (pppppppiVar12 != (int *******)0x0) {
                                    pppppppiVar15[3] = (int ******)pppppppiVar12;
                                    local_4c = (int *******)0x0;
                                  }
                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015e8a4/*=PROBE_PRES_INFO*/);
                                  local_48 = (int *******)0x0;
                                  pppppppiVar15[iVar7 + 3] = (int ******)DAT_0015e8a4/*=PROBE_PRES_INFO*/;
                                  pppppppiVar15[iVar7 + 4] = (int ******)pppppppiVar14;
                                  local_50 = (int *******)
                                             FUN_000269c4/*=__Pyx_PyObject_Call*/(pppppppiVar13,pppppppiVar15,0);
                                  if (local_50 != (int *******)0x0) {
                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar15);
                                    local_54 = (int *******)0x0;
                                    goto LAB_00090298;
                                  }
                                  uVar21 = 0x929a;
                                  local_50 = (int *******)0x0;
                                }
                              }
                              else {
                                local_3c = pppppppiVar12;
                                local_38 = DAT_0015e8a4/*=PROBE_PRES_INFO*/;
                                local_34 = pppppppiVar14;
                                local_50 = (int *******)
                                           FUN_000260b8(pppppppiVar13,(int)&local_38 + iVar7 * -4,
                                                        iVar22);
                                if (local_50 != (int *******)0x0) goto LAB_0009027c;
                                uVar21 = 0x9288;
                                local_50 = (int *******)0x0;
                              }
                            }
                            else {
                              local_3c = local_4c;
                              local_38 = DAT_0015e8a4/*=PROBE_PRES_INFO*/;
                              local_34 = pppppppiVar14;
                              local_50 = (int *******)
                                         FUN_0002e684(pppppppiVar13,(int)&local_38 + iVar7 * -4,
                                                      iVar22);
                              if (local_50 != (int *******)0x0) {
LAB_0009027c:
                                FUN_00027104/*=Py_XDECREF*/(pppppppiVar12);
                                local_4c = (int *******)0x0;
                                FUN_00026bb0/*=Py_DECREF*/(pppppppiVar14);
                                local_48 = (int *******)0x0;
LAB_00090298:
                                FUN_00026bb0/*=Py_DECREF*/(local_40);
                                FUN_00026bb0/*=Py_DECREF*/(local_50);
                                local_50 = (int *******)0x0;
                                pppppppiVar12 = (int *******)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
                                local_40 = pppppppiVar12;
                                if (pppppppiVar12 == (int *******)0x0) {
                                  uVar21 = 0x92a8;
                                }
                                else {
                                  pppppppiVar13 = (int *******)FUN_0002d990/*=__Pyx_GetItemInt*/(local_7c,0,0);
                                  local_54 = pppppppiVar13;
                                  if (pppppppiVar13 == (int *******)0x0) {
                                    uVar21 = 0x92aa;
                                  }
                                  else {
                                    pppppppiVar14 = (int *******)FUN_0002d990/*=__Pyx_GetItemInt*/(local_7c,1,0);
                                    local_48 = pppppppiVar14;
                                    if (pppppppiVar14 == (int *******)0x0) {
                                      uVar21 = 0x92ac;
                                    }
                                    else {
                                      pppppppiVar15 = (int *******)FUN_0002d990/*=__Pyx_GetItemInt*/(local_7c,2,0);
                                      local_4c = pppppppiVar15;
                                      if (pppppppiVar15 == (int *******)0x0) {
                                        uVar21 = 0x92ae;
                                      }
                                      else {
                                        pppppppiVar16 = (int *******)PyTuple_New(8);
                                        local_44 = pppppppiVar16;
                                        if (pppppppiVar16 == (int *******)0x0) {
                                          uVar21 = 0x92b0;
                                        }
                                        else {
                                          FUN_00027a8c/*=Py_INCREF*/(pppppppiVar9);
                                          pppppppiVar16[3] = (int ******)pppppppiVar9;
                                          FUN_00027a8c/*=Py_INCREF*/(pppppppiVar3);
                                          pppppppiVar16[4] = (int ******)pppppppiVar3;
                                          FUN_00027a8c/*=Py_INCREF*/(pppppppiVar2);
                                          pppppppiVar16[5] = (int ******)pppppppiVar2;
                                          FUN_00027a8c/*=Py_INCREF*/(pppppppiVar11);
                                          pppppppiVar16[6] = (int ******)pppppppiVar11;
                                          FUN_00027a8c/*=Py_INCREF*/(pppppppiVar10);
                                          pppppppiVar16[8] = (int ******)pppppppiVar13;
                                          pppppppiVar16[9] = (int ******)pppppppiVar14;
                                          pppppppiVar16[7] = (int ******)pppppppiVar10;
                                          pppppppiVar16[10] = (int ******)pppppppiVar15;
                                          local_54 = (int *******)0x0;
                                          local_48 = (int *******)0x0;
                                          pppppppiVar3 = (int *******)
                                                         PyUnicode_Format(DAT_0015e8a8/*=step_bst_indx=%d step_bst_time=%.3f tri_pose=%.3f bst_pos...*/,pppppppiVar16
                                                                         );
                                          local_4c = pppppppiVar3;
                                          if (pppppppiVar3 == (int *******)0x0) {
                                            uVar21 = 0x92ca;
                                          }
                                          else {
                                            FUN_00026bb0/*=Py_DECREF*/(pppppppiVar16);
                                            local_44 = (int *******)0x0;
                                            iVar7 = FUN_00027688/*=Py_IS_TYPE*/(pppppppiVar12[1],&PyMethod_Type);
                                            if ((iVar7 == 0) ||
                                               (local_44 = (int *******)pppppppiVar12[3],
                                               local_44 == (int *******)0x0)) {
                                              iVar7 = 0;
                                            }
                                            else {
                                              pppppppiVar11 = (int *******)pppppppiVar12[2];
                                              FUN_00027a8c/*=Py_INCREF*/();
                                              FUN_00027a8c/*=Py_INCREF*/(pppppppiVar11);
                                              local_40 = pppppppiVar11;
                                              FUN_00026bb0/*=Py_DECREF*/(pppppppiVar12);
                                              iVar7 = 1;
                                            }
                                            pppppppiVar2 = local_40;
                                            ppppppiVar6 = local_40[1];
                                            iVar8 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar6,&PyFunction_Type);
                                            pppppppiVar11 = local_44;
                                            iVar22 = iVar7 + 2;
                                            if (iVar8 == 0) {
                                              iVar8 = FUN_00027688/*=Py_IS_TYPE*/(ppppppiVar6,&PyCFunction_Type);
                                              if (((iVar8 == 0) &&
                                                  (iVar8 = PyType_IsSubtype(ppppppiVar6,
                                                                            &PyCFunction_Type),
                                                  iVar8 == 0)) ||
                                                 (((uint)pppppppiVar2[2][2] & 0xffffff8d) != 0x80))
                                              {
                                                pppppppiVar12 = (int *******)PyTuple_New(iVar22);
                                                local_48 = pppppppiVar12;
                                                if (pppppppiVar12 == (int *******)0x0) {
                                                  uVar21 = 0x92ec;
                                                }
                                                else {
                                                  if (pppppppiVar11 != (int *******)0x0) {
                                                    pppppppiVar12[3] = (int ******)pppppppiVar11;
                                                    local_44 = (int *******)0x0;
                                                  }
                                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015e8ac/*=PROBE_STEP_INFO*/);
                                                  pppppppiVar11 = DAT_0015e8ac/*=PROBE_STEP_INFO*/;
                                                  pppppppiVar12[iVar7 + 4] =
                                                       (int ******)pppppppiVar3;
                                                  pppppppiVar12[iVar7 + 3] =
                                                       (int ******)pppppppiVar11;
                                                  local_4c = (int *******)0x0;
                                                  local_50 = (int *******)
                                                             FUN_000269c4/*=__Pyx_PyObject_Call*/(pppppppiVar2,pppppppiVar12
                                                                          ,0);
                                                  if (local_50 != (int *******)0x0) {
                                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar12);
                                                    local_48 = (int *******)0x0;
                                                    goto LAB_00090498;
                                                  }
                                                  uVar21 = 0x92f7;
                                                  local_50 = (int *******)0x0;
                                                }
                                              }
                                              else {
                                                local_38 = DAT_0015e8ac/*=PROBE_STEP_INFO*/;
                                                local_3c = pppppppiVar11;
                                                local_34 = pppppppiVar3;
                                                local_50 = (int *******)
                                                           FUN_000260b8(pppppppiVar2,
                                                                        (int)&local_38 + iVar7 * -4,
                                                                        iVar22);
                                                if (local_50 != (int *******)0x0) goto LAB_00090480;
                                                uVar21 = 0x92e5;
                                                local_50 = (int *******)0x0;
                                              }
                                            }
                                            else {
                                              local_38 = DAT_0015e8ac/*=PROBE_STEP_INFO*/;
                                              local_3c = local_44;
                                              local_34 = pppppppiVar3;
                                              local_50 = (int *******)
                                                         FUN_0002e684(pppppppiVar2,
                                                                      (int)&local_38 + iVar7 * -4,
                                                                      iVar22);
                                              if (local_50 != (int *******)0x0) {
LAB_00090480:
                                                FUN_00027104/*=Py_XDECREF*/(pppppppiVar11);
                                                local_44 = (int *******)0x0;
                                                FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
                                                local_4c = (int *******)0x0;
LAB_00090498:
                                                FUN_00026bb0/*=Py_DECREF*/(local_40);
                                                local_40 = (int *******)0x0;
                                                FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                pppppppiVar3 = (int *******)
                                                               PyNumber_Negative(pppppppiVar10);
                                                local_50 = pppppppiVar3;
                                                if (pppppppiVar3 == (int *******)0x0) {
                                                  uVar21 = 0x9305;
                                                  uVar23 = 1000;
                                                  pppppppiVar3 = (int *******)0x0;
                                                }
                                                else {
                                                  local_40 = pppppppiVar10;
                                                  FUN_00027a8c/*=Py_INCREF*/(pppppppiVar10);
                                                  iVar7 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e8b0/*=g28_adjz*/,
                                                                       pppppppiVar3);
                                                  if (iVar7 < 0) {
                                                    uVar21 = 0x9309;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(pppppppiVar3);
                                                    local_50 = (int *******)0x0;
                                                    iVar7 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015dad8/*=g29_adjz*/,
                                                                         pppppppiVar10);
                                                    if (-1 < iVar7) {
                                                      FUN_00026bb0/*=Py_DECREF*/(pppppppiVar10);
                                                      puVar18 = &_Py_NoneStruct;
                                                      FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                                                      goto LAB_00090544;
                                                    }
                                                    uVar21 = 0x930b;
                                                  }
                                                  uVar23 = 1000;
                                                  pppppppiVar3 = (int *******)0x0;
                                                }
                                                goto LAB_0008ff00;
                                              }
                                              uVar21 = 0x92dc;
                                              local_50 = (int *******)0x0;
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                                uVar23 = 0x3e6;
                                pppppppiVar3 = (int *******)0x0;
                                goto LAB_0008ff00;
                              }
                              uVar21 = 0x927f;
                              local_50 = (int *******)0x0;
                            }
                          }
                        }
                      }
                      uVar23 = 0x3e5;
                      pppppppiVar3 = (int *******)0x0;
                      goto LAB_0008ff00;
                    }
                    uVar21 = 0x9210;
                  }
                }
                local_80 = (int *******)0x0;
                local_8c = (int *******)0x0;
                uVar23 = 0x3e4;
                pppppppiVar3 = local_80;
                pppppppiVar9 = local_80;
                pppppppiVar10 = local_80;
                local_84 = local_80;
              }
            }
          }
        }
      }
    }
  }
LAB_0008ff00:
  FUN_00027104/*=Py_XDECREF*/(local_54);
  FUN_00027104/*=Py_XDECREF*/(local_50);
  FUN_00027104/*=Py_XDECREF*/(local_4c);
  FUN_00027104/*=Py_XDECREF*/(local_48);
  FUN_00027104/*=Py_XDECREF*/(local_44);
  FUN_00027104/*=Py_XDECREF*/(local_40);
  puVar18 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar3);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.probe_finish",uVar21,uVar23,
               "klippy/extras/prtouch_v3_wrapper.py");
LAB_00090544:
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar5);
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar4);
  FUN_00027104/*=Py_XDECREF*/(local_88);
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar20);
  FUN_00027104/*=Py_XDECREF*/(local_7c);
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar9);
  FUN_00027104/*=Py_XDECREF*/(local_8c);
  FUN_00027104/*=Py_XDECREF*/(local_84);
  FUN_00027104/*=Py_XDECREF*/(local_80);
  FUN_00027104/*=Py_XDECREF*/(pppppppiVar10);
  return puVar18;
}


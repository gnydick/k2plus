/* FUN_0005e430 @ 0005e430 */

int FUN_0005e430(int param_1,int param_2,int param_3)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int *piVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  int local_90;
  int local_8c;
  int local_88;
  int local_84;
  int local_80;
  int local_7c;
  int local_78;
  int local_74;
  int local_70;
  int local_6c;
  undefined4 local_68;
  int local_50;
  int local_3c [4];
  int local_2c;
  
  iVar9 = *(int *)(param_1 + 0x34);
  local_6c = PyList_New(0);
  iVar2 = local_6c;
  if (local_6c == 0) {
    uVar14 = 0xf92c;
    uVar15 = 0x6e3;
    iVar7 = 0;
    iVar6 = 0;
    iVar5 = 0;
    iVar3 = 0;
    iVar4 = 0;
    local_90 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0;
    local_80 = 0;
    local_7c = 0;
    local_78 = 0;
    local_68 = 0;
  }
  else {
    local_90 = PyList_New(0);
    if (local_90 == 0) {
      uVar14 = 0xf92e;
      uVar15 = 0x6e3;
      iVar7 = 0;
      iVar6 = 0;
      iVar5 = 0;
      iVar3 = 0;
      iVar4 = 0;
      local_8c = 0;
      local_88 = 0;
      local_84 = 0;
      local_80 = 0;
      local_7c = 0;
      local_78 = 0;
      local_68 = 0;
      local_6c = 0;
    }
    else if (*(int *)(iVar9 + 0x10) == 0) {
      uVar14 = 0xf932;
      uVar15 = 0x6e3;
      FUN_00026728(&DAT_00141cf8);
      iVar7 = 0;
      iVar6 = 0;
      iVar5 = 0;
      iVar3 = 0;
      iVar4 = 0;
      local_84 = 0;
      local_7c = 0;
      local_78 = 0;
      local_68 = 0;
      iVar2 = 0;
      local_8c = 0;
      local_88 = 0;
      local_80 = 0;
    }
    else {
      iVar2 = FUN_000265b0/*=__Pyx_SetAttrStr*/(*(int *)(iVar9 + 0x10),DAT_0015dc6c/*=pro_idxs*/,local_90);
      if (iVar2 < 0) {
        iVar7 = 0;
        uVar14 = 0xf933;
        local_8c = 0;
        uVar15 = 0x6e3;
        local_80 = 0;
        iVar5 = 0;
        local_88 = 0;
        iVar4 = 0;
        local_84 = 0;
        iVar3 = 0;
        local_78 = 0;
        local_68 = 0;
        iVar6 = 0;
        local_7c = 0;
        iVar2 = 0;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(local_90);
        local_90 = DAT_0015cc98;
        FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
        iVar2 = PyList_New(2);
        uVar14 = DAT_0015dba4;
        if (iVar2 == 0) {
          uVar14 = 0xf93f;
          uVar15 = 0x6e4;
          iVar7 = 0;
          iVar6 = 0;
          iVar5 = 0;
          iVar3 = 0;
          iVar4 = 0;
          local_8c = 0;
          local_88 = 0;
          local_84 = 0;
          local_80 = 0;
          local_7c = 0;
          local_78 = 0;
          local_68 = 0;
        }
        else {
          FUN_00027a8c/*=Py_INCREF*/(DAT_0015dba4);
          **(undefined4 **)(iVar2 + 0xc) = uVar14;
          uVar14 = DAT_0015db34;
          FUN_00027a8c/*=Py_INCREF*/(DAT_0015db34);
          *(undefined4 *)(*(int *)(iVar2 + 0xc) + 4) = uVar14;
          iVar3 = PyList_New(2);
          uVar14 = DAT_0015db34;
          if (iVar3 == 0) {
            uVar14 = 0xf947;
            uVar15 = 0x6e4;
            iVar7 = 0;
            iVar6 = 0;
            iVar5 = 0;
            iVar4 = 0;
            local_8c = 0;
            local_88 = 0;
            local_84 = 0;
            local_80 = 0;
            local_7c = 0;
            local_78 = 0;
            local_68 = 0;
          }
          else {
            FUN_00027a8c/*=Py_INCREF*/(DAT_0015db34);
            **(undefined4 **)(iVar3 + 0xc) = uVar14;
            FUN_00027a8c/*=Py_INCREF*/();
            *(undefined4 *)(*(int *)(iVar3 + 0xc) + 4) = uVar14;
            iVar4 = PyList_New(2);
            uVar14 = DAT_0015db34;
            if (iVar4 == 0) {
              uVar14 = 0xf94f;
              uVar15 = 0x6e4;
              iVar7 = 0;
              iVar6 = 0;
              iVar5 = 0;
              local_8c = 0;
              local_88 = 0;
              local_84 = 0;
              local_80 = 0;
              local_7c = 0;
              local_78 = 0;
              local_68 = 0;
            }
            else {
              FUN_00027a8c/*=Py_INCREF*/(DAT_0015db34);
              **(undefined4 **)(iVar4 + 0xc) = uVar14;
              uVar14 = DAT_0015dba4;
              FUN_00027a8c/*=Py_INCREF*/(DAT_0015dba4);
              *(undefined4 *)(*(int *)(iVar4 + 0xc) + 4) = uVar14;
              iVar5 = PyList_New(2);
              uVar14 = DAT_0015dba4;
              if (iVar5 == 0) {
                uVar14 = 0xf957;
                uVar15 = 0x6e4;
                iVar7 = 0;
                iVar6 = 0;
                local_8c = 0;
                local_88 = 0;
                local_84 = 0;
                local_80 = 0;
                local_7c = 0;
                local_78 = 0;
                local_68 = 0;
              }
              else {
                FUN_00027a8c/*=Py_INCREF*/(DAT_0015dba4);
                **(undefined4 **)(iVar5 + 0xc) = uVar14;
                FUN_00027a8c/*=Py_INCREF*/();
                *(undefined4 *)(*(int *)(iVar5 + 0xc) + 4) = uVar14;
                local_8c = PyList_New(2);
                iVar7 = DAT_0015cc98;
                if (local_8c == 0) {
                  uVar14 = 0xf95f;
                  uVar15 = 0x6e4;
                  iVar7 = 0;
                  iVar6 = 0;
                  local_88 = 0;
                  local_84 = 0;
                  local_80 = 0;
                  local_7c = 0;
                  local_78 = 0;
                  local_68 = 0;
                }
                else {
                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                  **(int **)(local_8c + 0xc) = iVar7;
                  FUN_00027a8c/*=Py_INCREF*/();
                  *(int *)(*(int *)(local_8c + 0xc) + 4) = iVar7;
                  iVar6 = PyList_New(5);
                  if (iVar6 == 0) {
                    uVar14 = 0xf967;
                    uVar15 = 0x6e4;
                    iVar7 = 0;
                    iVar6 = 0;
                    local_88 = 0;
                    local_84 = 0;
                    local_80 = 0;
                    local_7c = 0;
                    local_78 = 0;
                    local_68 = 0;
                  }
                  else {
                    piVar10 = *(int **)(iVar6 + 0xc);
                    *piVar10 = iVar2;
                    piVar10[1] = iVar3;
                    piVar10[2] = iVar4;
                    piVar10[3] = iVar5;
                    piVar10[4] = local_8c;
                    FUN_00027a8c/*=Py_INCREF*/();
                    FUN_00026bb0/*=Py_DECREF*/(iVar6);
                    local_50 = 0;
                    local_80 = 0;
                    local_74 = 0;
                    local_70 = 0;
                    iVar2 = 0;
                    uVar14 = 0;
                    local_88 = 0;
                    iVar7 = local_90;
                    do {
                      local_7c = iVar7;
                      local_68 = *(undefined4 *)(*(int *)(iVar6 + 0xc) + local_50 * 4);
                      FUN_00027a8c/*=Py_INCREF*/(local_68);
                      FUN_00027104/*=Py_XDECREF*/(uVar14);
                      FUN_00027a8c/*=Py_INCREF*/(local_7c);
                      FUN_00027104/*=Py_XDECREF*/(iVar2);
                      local_90 = FUN_0002a030(local_7c,DAT_0015ccc4,1,0);
                      local_8c = iVar6;
                      if (local_90 == 0) {
                        uVar14 = 0xf986;
                        local_90 = local_7c;
                        local_84 = local_74;
                        uVar15 = 0x6e4;
                        local_78 = local_70;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(local_7c);
                      if (*(int *)(iVar9 + 0x10) == 0) {
                        FUN_00026728(&DAT_00141cf8);
                        uVar14 = 0xf993;
                        uVar15 = 0x6e5;
                        local_84 = local_74;
                        local_78 = local_70;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar9 + 0x10),DAT_0015dd00/*=gcode*/);
                      if (iVar5 == 0) {
                        local_84 = local_74;
                        uVar14 = 0xf994;
                        local_78 = local_70;
                        uVar15 = 0x6e5;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,DAT_0015e494/*=create_gcode_command*/);
                      if (iVar4 == 0) {
                        local_84 = local_74;
                        uVar14 = 0xf996;
                        uVar15 = 0x6e5;
                        local_78 = local_70;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar3 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar5);
                      iVar5 = PyDict_New();
                      if (iVar5 == 0) {
                        local_84 = local_74;
                        uVar14 = 0xf9a1;
                        uVar15 = 0x6e6;
                        local_78 = local_70;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar3 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      if (*(int *)(iVar9 + 0x10) == 0) {
                        uVar14 = 0xf9a3;
                        FUN_00026728(&DAT_00141cf8);
                        uVar15 = 0x6e6;
                        local_84 = local_74;
                        local_78 = local_70;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar3 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar9 + 0x10),DAT_0015d080/*=probe*/);
                      if (iVar3 == 0) {
                        local_84 = local_74;
                        uVar14 = 0xf9a4;
                        uVar15 = 0x6e6;
                        local_78 = local_70;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015cd60/*=speed*/);
                      if (iVar2 == 0) {
                        local_84 = local_74;
                        uVar14 = 0xf9a6;
                        uVar15 = 0x6e6;
                        local_78 = local_70;
                        iVar7 = 0;
                        iVar6 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                      puVar1 = DAT_0015e498/*=%.3f*/;
                      if (DAT_0015e498/*=%.3f*/ == &_Py_NoneStruct) {
LAB_0005e994:
                        iVar3 = PyNumber_Remainder(puVar1,iVar2);
                      }
                      else {
                        iVar3 = *(int *)(iVar2 + 4);
                        iVar7 = FUN_00029378(*(undefined4 *)(iVar3 + 0x54),0x10000000);
                        if ((iVar7 != 0) &&
                           (iVar7 = FUN_00027688/*=Py_IS_TYPE*/(iVar3,&PyUnicode_Type), iVar7 == 0))
                        goto LAB_0005e994;
                        iVar3 = PyUnicode_Format(puVar1,iVar2);
                      }
                      if (iVar3 == 0) {
                        local_84 = local_74;
                        uVar14 = 0xf9a9;
                        uVar15 = 0x6e6;
                        local_78 = local_70;
                        iVar7 = 0;
                        iVar6 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar2);
                      iVar2 = PyDict_SetItem(iVar5,DAT_0015e49c/*=PROBE_SPEED*/,iVar3);
                      if (iVar2 < 0) {
                        uVar14 = 0xf9ac;
                        local_84 = local_74;
                        uVar15 = 0x6e6;
                        iVar7 = 0;
                        iVar6 = 0;
                        local_78 = local_70;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                      if (*(int *)(iVar9 + 0x10) == 0) {
                        uVar14 = 0xf9b6;
                        FUN_00026728(&DAT_00141cf8);
                        uVar15 = 0x6e7;
                        local_84 = local_74;
                        local_78 = local_70;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar3 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar3 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar9 + 0x10),DAT_0015d080/*=probe*/);
                      if (iVar3 == 0) {
                        local_84 = local_74;
                        uVar14 = 0xf9b7;
                        uVar15 = 0x6e7;
                        local_78 = local_70;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar3,DAT_0015e4a0/*=lift_speed*/);
                      if (iVar2 == 0) {
                        local_84 = local_74;
                        uVar14 = 0xf9b9;
                        uVar15 = 0x6e7;
                        local_78 = local_70;
                        iVar7 = 0;
                        iVar6 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                      puVar1 = DAT_0015e498/*=%.3f*/;
                      if (DAT_0015e498/*=%.3f*/ == &_Py_NoneStruct) {
LAB_0005eb70:
                        iVar3 = PyNumber_Remainder(puVar1,iVar2);
                      }
                      else {
                        iVar3 = *(int *)(iVar2 + 4);
                        iVar7 = FUN_00029378(*(undefined4 *)(iVar3 + 0x54),0x10000000);
                        if ((iVar7 != 0) &&
                           (iVar7 = FUN_00027688/*=Py_IS_TYPE*/(iVar3,&PyUnicode_Type), iVar7 == 0))
                        goto LAB_0005eb70;
                        iVar3 = PyUnicode_Format(puVar1,iVar2);
                      }
                      if (iVar3 == 0) {
                        local_84 = local_74;
                        uVar14 = 0xf9bc;
                        uVar15 = 0x6e7;
                        local_78 = local_70;
                        iVar7 = 0;
                        iVar6 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar2);
                      iVar2 = PyDict_SetItem(iVar5,DAT_0015e4a4/*=LIFT_SPEED*/,iVar3);
                      if (iVar2 < 0) {
                        uVar14 = 0xf9bf;
                        local_84 = local_74;
                        uVar15 = 0x6e6;
                        iVar7 = 0;
                        iVar6 = 0;
                        local_78 = local_70;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                      iVar2 = PyDict_SetItem(iVar5,DAT_0015e4ac/*=SAMPLES*/,DAT_0015e4a8/*=1*/);
                      if (iVar2 < 0) {
                        iVar3 = 0;
                        uVar14 = 0xf9c1;
                        local_84 = local_74;
                        uVar15 = 0x6e6;
                        iVar7 = 0;
                        iVar6 = 0;
                        local_78 = local_70;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar4 + 4),&PyMethod_Type);
                      if (iVar2 == 0) {
                        iVar7 = 0;
                        iVar3 = 0;
                      }
                      else {
                        iVar3 = *(int *)(iVar4 + 0xc);
                        if (iVar3 == 0) {
                          iVar7 = 0;
                        }
                        else {
                          iVar2 = *(int *)(iVar4 + 8);
                          FUN_00027a8c/*=Py_INCREF*/(iVar3);
                          FUN_00027a8c/*=Py_INCREF*/(iVar2);
                          iVar7 = 1;
                          FUN_00026bb0/*=Py_DECREF*/(iVar4);
                          iVar4 = iVar2;
                        }
                      }
                      iVar11 = iVar7 + 3;
                      uVar14 = *(undefined4 *)(iVar4 + 4);
                      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyFunction_Type);
                      if (iVar2 == 0) {
                        iVar2 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyCFunction_Type);
                        if (((iVar2 != 0) ||
                            (iVar2 = PyType_IsSubtype(uVar14,&PyCFunction_Type), iVar2 != 0)) &&
                           ((*(uint *)(*(int *)(iVar4 + 8) + 8) & 0xffffff8d) == 0x80)) {
                          local_3c[0] = DAT_0015e4b0/*=PROBE*/;
                          local_3c[1] = local_3c[0];
                          local_3c[2] = iVar5;
                          local_78 = FUN_000260b8(iVar4,local_3c + -iVar7,iVar11);
                          if (local_78 != 0) goto LAB_0005ec98;
                          local_84 = local_74;
                          uVar14 = 0xf9da;
                          uVar15 = 0x6e5;
                          local_78 = local_70;
                          iVar7 = 0;
                          iVar6 = 0;
                          iVar2 = 0;
                          goto LAB_0005e4d4;
                        }
                        iVar2 = PyTuple_New(iVar11);
                        if (iVar2 == 0) {
                          local_84 = local_74;
                          uVar14 = 0xf9e1;
                          uVar15 = 0x6e5;
                          local_78 = local_70;
                          iVar7 = 0;
                          iVar6 = 0;
                          goto LAB_0005e4d4;
                        }
                        if (iVar3 != 0) {
                          *(int *)(iVar2 + 0xc) = iVar3;
                        }
                        iVar3 = iVar2 + iVar7 * 4;
                        FUN_00027a8c/*=Py_INCREF*/(DAT_0015e4b0/*=PROBE*/);
                        *(int *)(iVar3 + 0xc) = DAT_0015e4b0/*=PROBE*/;
                        FUN_00027a8c/*=Py_INCREF*/();
                        iVar7 = DAT_0015e4b0/*=PROBE*/;
                        *(int *)(iVar3 + 0x14) = iVar5;
                        *(int *)(iVar3 + 0x10) = iVar7;
                        local_78 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar4,iVar2,0);
                        if (local_78 == 0) {
                          local_84 = local_74;
                          uVar14 = 0xf9ef;
                          uVar15 = 0x6e5;
                          local_78 = local_70;
                          iVar7 = 0;
                          iVar6 = 0;
                          iVar5 = 0;
                          iVar3 = 0;
                          goto LAB_0005e4d4;
                        }
                      }
                      else {
                        local_3c[0] = DAT_0015e4b0/*=PROBE*/;
                        local_3c[1] = local_3c[0];
                        local_3c[2] = iVar5;
                        local_78 = FUN_0002e684(iVar4,local_3c + -iVar7,iVar11);
                        if (local_78 == 0) {
                          local_84 = local_74;
                          uVar14 = 0xf9d1;
                          uVar15 = 0x6e5;
                          local_78 = local_70;
                          iVar7 = 0;
                          iVar6 = 0;
                          iVar2 = 0;
                          goto LAB_0005e4d4;
                        }
LAB_0005ec98:
                        FUN_00027104/*=Py_XDECREF*/(iVar3);
                        iVar2 = iVar5;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar2);
                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                      FUN_00027104/*=Py_XDECREF*/(local_70);
                      if (*(int *)(iVar9 + 0x10) == 0) {
                        FUN_00026728(&DAT_00141cf8);
                        uVar14 = 0xf9fe;
                        uVar15 = 0x6e8;
                        local_84 = local_74;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar9 + 0x10),DAT_0015d080/*=probe*/);
                      if (iVar4 == 0) {
                        local_84 = local_74;
                        uVar14 = 63999;
                        uVar15 = 0x6e8;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar4,DAT_0015e4b4/*=run_probe*/);
                      if (iVar2 == 0) {
                        local_84 = local_74;
                        uVar14 = 0xfa01;
                        uVar15 = 0x6e8;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                      iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
                      if ((iVar7 == 0) || (iVar5 = *(int *)(iVar2 + 0xc), iVar5 == 0)) {
                        iVar7 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(iVar2,local_78);
                        iVar5 = 0;
                      }
                      else {
                        iVar3 = *(int *)(iVar2 + 8);
                        FUN_00027a8c/*=Py_INCREF*/(iVar5);
                        FUN_00027a8c/*=Py_INCREF*/(iVar3);
                        FUN_00026bb0/*=Py_DECREF*/(iVar2);
                        iVar7 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(iVar3,iVar5,local_78);
                        iVar2 = iVar3;
                      }
                      FUN_00027104/*=Py_XDECREF*/(iVar5);
                      if (iVar7 == 0) {
                        local_84 = local_74;
                        uVar14 = 0xfa10;
                        uVar15 = 0x6e8;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar2);
                      local_84 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar7,2,0);
                      if (local_84 == 0) {
                        uVar14 = 0xfa13;
                        local_84 = local_74;
                        uVar15 = 0x6e8;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar7);
                      FUN_00027104/*=Py_XDECREF*/(local_74);
                      iVar2 = FUN_00027ea4(local_6c,local_84);
                      if (iVar2 == -1) {
                        iVar7 = 0;
                        uVar14 = 0xfa20;
                        uVar15 = 0x6e9;
                        iVar5 = 0;
                        iVar4 = 0;
                        iVar3 = 0;
                        iVar6 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      if (*(int *)(iVar9 + 0x10) == 0) {
                        FUN_00026728(&DAT_00141cf8);
                        uVar14 = 0xfa29;
                        uVar15 = 0x6eb;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar9 + 0x10),DAT_0015dc6c/*=pro_idxs*/);
                      if (iVar2 == 0) {
                        uVar14 = 0xfa2a;
                        uVar15 = 0x6eb;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar7 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar2,0xffffffff,1);
                      if (iVar7 == 0) {
                        uVar14 = 0xfa2c;
                        uVar15 = 0x6eb;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar2);
                      iVar2 = FUN_0002d990/*=__Pyx_GetItemInt*/(iVar7,2,0);
                      if (iVar2 == 0) {
                        uVar14 = 0xfa2f;
                        uVar15 = 0x6eb;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar7);
                      if (*(int *)(iVar9 + 0x10) == 0) {
                        uVar14 = 0xfa32;
                        FUN_00026728(&DAT_00141cf8);
                        uVar15 = 0x6eb;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar7 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar9 + 0x10),DAT_0015e4b8/*=max_chps*/);
                      if (iVar7 == 0) {
                        uVar14 = 0xfa33;
                        uVar15 = 0x6eb;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar11 = PyObject_RichCompare(iVar2,iVar7,1);
                      if (iVar11 == 0) {
                        uVar14 = 0xfa35;
                        uVar15 = 0x6eb;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar2);
                      FUN_00026bb0/*=Py_DECREF*/(iVar7);
                      FUN_00027104/*=Py_XDECREF*/(local_88);
                      if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e4c4 &&
                          *(int *)(DAT_0015da8c + 0x10) == DAT_0015e4c0) {
                        if (DAT_0015e4c8 == 0) {
                          iVar7 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dcc4/*=logging*/);
                        }
                        else {
                          FUN_00027a8c/*=Py_INCREF*/();
                          iVar7 = DAT_0015e4c8;
                        }
                      }
                      else {
                        iVar7 = FUN_000283f4(DAT_0015dcc4/*=logging*/,&DAT_0015e4c0,&DAT_0015e4c8);
                      }
                      local_88 = iVar11;
                      if (iVar7 == 0) {
                        uVar14 = 0xfa42;
                        uVar15 = 0x6ec;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar7,DAT_0015e2fc/*=info*/);
                      if (iVar2 == 0) {
                        uVar14 = 0xfa44;
                        uVar15 = 0x6ec;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar7);
                      iVar7 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar2 + 4),&PyMethod_Type);
                      iVar3 = iVar2;
                      if (iVar7 == 0) {
                        iVar7 = 0;
                        iVar4 = 0;
                      }
                      else {
                        iVar7 = *(int *)(iVar2 + 0xc);
                        if (iVar7 == 0) {
                          iVar4 = 0;
                        }
                        else {
                          iVar3 = *(int *)(iVar2 + 8);
                          FUN_00027a8c/*=Py_INCREF*/(iVar7);
                          FUN_00027a8c/*=Py_INCREF*/(iVar3);
                          iVar4 = 1;
                          FUN_00026bb0/*=Py_DECREF*/(iVar2);
                        }
                      }
                      uVar14 = *(undefined4 *)(iVar3 + 4);
                      iVar12 = iVar4 + 3;
                      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyFunction_Type);
                      iVar2 = iVar3;
                      if (iVar5 == 0) {
                        iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyCFunction_Type);
                        if (((iVar5 != 0) ||
                            (iVar5 = PyType_IsSubtype(uVar14,&PyCFunction_Type), iVar5 != 0)) &&
                           ((*(uint *)(*(int *)(iVar3 + 8) + 8) & 0xffffff8d) == 0x80)) {
                          local_3c[0] = DAT_0015e4cc/*=probe_z is %f, can_brk is %s*/;
                          local_3c[1] = local_84;
                          local_3c[2] = iVar11;
                          iVar4 = FUN_000260b8(iVar3,local_3c + -iVar4,iVar12);
                          if (iVar4 != 0) goto LAB_0005f1a8;
                          uVar14 = 0xfa5e;
                          uVar15 = 0x6ec;
                          iVar6 = 0;
                          iVar5 = 0;
                          iVar3 = 0;
                          iVar4 = 0;
                          goto LAB_0005e4d4;
                        }
                        iVar5 = PyTuple_New(iVar12);
                        if (iVar5 == 0) {
                          uVar14 = 0xfa64;
                          uVar15 = 0x6ec;
                          iVar6 = 0;
                          iVar3 = 0;
                          iVar4 = 0;
                          goto LAB_0005e4d4;
                        }
                        iVar4 = iVar5 + iVar4 * 4;
                        if (iVar7 != 0) {
                          *(int *)(iVar5 + 0xc) = iVar7;
                        }
                        FUN_00027a8c/*=Py_INCREF*/(DAT_0015e4cc/*=probe_z is %f, can_brk is %s*/);
                        *(int *)(iVar4 + 0xc) = DAT_0015e4cc/*=probe_z is %f, can_brk is %s*/;
                        FUN_00027a8c/*=Py_INCREF*/(local_84);
                        *(int *)(iVar4 + 0x10) = local_84;
                        FUN_00027a8c/*=Py_INCREF*/(iVar11);
                        *(int *)(iVar4 + 0x14) = iVar11;
                        iVar4 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar3,iVar5,0);
                        if (iVar4 == 0) {
                          uVar14 = 0xfa72;
                          uVar15 = 0x6ec;
                          iVar7 = 0;
                          iVar6 = 0;
                          iVar3 = 0;
                          iVar4 = 0;
                          goto LAB_0005e4d4;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(iVar5);
                      }
                      else {
                        local_3c[0] = DAT_0015e4cc/*=probe_z is %f, can_brk is %s*/;
                        local_3c[1] = local_84;
                        local_3c[2] = iVar11;
                        iVar4 = FUN_0002e684(iVar3,local_3c + -iVar4,iVar12);
                        if (iVar4 == 0) {
                          uVar14 = 0xfa56;
                          uVar15 = 0x6ec;
                          iVar6 = 0;
                          iVar5 = 0;
                          iVar3 = 0;
                          iVar4 = 0;
                          goto LAB_0005e4d4;
                        }
LAB_0005f1a8:
                        FUN_00027104/*=Py_XDECREF*/(iVar7);
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                      iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar11);
                      iVar4 = DAT_0015cc98;
                      if (iVar2 < 0) {
                        iVar7 = 0;
                        uVar14 = 0xfa80;
                        uVar15 = 0x6ed;
                        iVar5 = 0;
                        iVar4 = 0;
                        iVar3 = 0;
                        iVar6 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      if (iVar2 == 0) {
                        iVar4 = FUN_0002d990/*=__Pyx_GetItemInt*/(local_68,0);
                        if (iVar4 == 0) {
                          uVar14 = 0xfa85;
                          uVar15 = 0x6ed;
                          iVar7 = 0;
                          iVar6 = 0;
                          iVar5 = 0;
                          iVar3 = 0;
                          iVar2 = 0;
                          goto LAB_0005e4d4;
                        }
                      }
                      else {
                        FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                      }
                      iVar2 = PyNumber_Add(param_2,iVar4);
                      if (iVar2 == 0) {
                        uVar14 = 0xfa8a;
                        uVar15 = 0x6ed;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                      iVar7 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar11);
                      iVar4 = DAT_0015cc98;
                      if (iVar7 < 0) {
                        iVar7 = 0;
                        uVar14 = 0xfa95;
                        uVar15 = 0x6ee;
                        iVar5 = 0;
                        iVar4 = 0;
                        iVar3 = 0;
                        iVar6 = 0;
                        goto LAB_0005e4d4;
                      }
                      if (iVar7 == 0) {
                        iVar4 = FUN_0002d990/*=__Pyx_GetItemInt*/(local_68,1);
                        if (iVar4 == 0) {
                          uVar14 = 0xfa9a;
                          uVar15 = 0x6ee;
                          iVar7 = 0;
                          iVar6 = 0;
                          iVar5 = 0;
                          iVar3 = 0;
                          goto LAB_0005e4d4;
                        }
                      }
                      else {
                        FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                      }
                      iVar5 = PyNumber_Add(param_3,iVar4);
                      if (iVar5 == 0) {
                        uVar14 = 0xfa9f;
                        uVar15 = 0x6ee;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar3 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                      iVar4 = PyList_New(2);
                      if (iVar4 == 0) {
                        uVar14 = 0xfaaa;
                        uVar15 = 0x6ed;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar3 = 0;
                        goto LAB_0005e4d4;
                      }
                      piVar10 = *(int **)(iVar4 + 0xc);
                      *piVar10 = iVar2;
                      piVar10[1] = iVar5;
                      iVar2 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar11);
                      if (iVar2 < 0) {
                        iVar7 = 0;
                        uVar14 = 0xfaba;
                        uVar15 = 0x6ee;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar6 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      if (iVar2 == 0) {
                        if (*(int *)(iVar9 + 0x10) == 0) {
                          uVar14 = 0xfac2;
                          FUN_00026728(&DAT_00141cf8);
                          uVar15 = 0x6ee;
                          iVar7 = 0;
                          iVar6 = 0;
                          iVar5 = 0;
                          iVar3 = 0;
                          iVar2 = 0;
                          goto LAB_0005e4d4;
                        }
                        iVar2 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar9 + 0x10),DAT_0015e4d0/*=g2x_ahig*/);
                        if (iVar2 == 0) {
                          uVar14 = 0xfac3;
                          uVar15 = 0x6ee;
                          iVar7 = 0;
                          iVar6 = 0;
                          iVar5 = 0;
                          iVar3 = 0;
                          goto LAB_0005e4d4;
                        }
                        iVar5 = PyNumber_Add(local_84,iVar2);
                        if (iVar5 == 0) {
                          uVar14 = 0xfac5;
                          uVar15 = 0x6ee;
                          iVar7 = 0;
                          iVar6 = 0;
                          iVar3 = 0;
                          goto LAB_0005e4d4;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(iVar2);
                      }
                      else {
                        if (*(int *)(iVar9 + 8) == 0) {
                          uVar14 = 0xfabc;
                          FUN_00026728("cal_bst_probe_z");
                          uVar15 = 0x6ee;
                          iVar7 = 0;
                          iVar6 = 0;
                          iVar5 = 0;
                          iVar3 = 0;
                          iVar2 = 0;
                          goto LAB_0005e4d4;
                        }
                        iVar5 = FUN_0004adcc(*(int *)(iVar9 + 8));
                        if (iVar5 == 0) {
                          uVar14 = 0xfabd;
                          uVar15 = 0x6ee;
                          iVar7 = 0;
                          iVar6 = 0;
                          iVar3 = 0;
                          iVar2 = 0;
                          goto LAB_0005e4d4;
                        }
                      }
                      iVar7 = PyList_New(1);
                      if (iVar7 == 0) {
                        uVar14 = 0xfacb;
                        uVar15 = 0x6ee;
                        iVar6 = 0;
                        iVar3 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      **(int **)(iVar7 + 0xc) = iVar5;
                      iVar12 = PyNumber_Add(iVar4,iVar7);
                      if (iVar12 == 0) {
                        uVar15 = 0x6ee;
                        uVar14 = 0xfad0;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar4);
                      FUN_00026bb0/*=Py_DECREF*/(iVar7);
                      FUN_00027104/*=Py_XDECREF*/(local_80);
                      local_80 = iVar12;
                      if (*(int *)(iVar9 + 0x10) == 0) {
                        FUN_00026728(&DAT_00141cf8);
                        uVar15 = 0x6ef;
                        uVar14 = 0xfade;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar7 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar9 + 0x10),DAT_0015d6d4/*=gcode_move*/);
                      if (iVar7 == 0) {
                        uVar14 = 0xfadf;
                        uVar15 = 0x6ef;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      if (*(int *)(iVar9 + 0x10) == 0) {
                        uVar15 = 0x6ef;
                        FUN_00026728(&DAT_00141cf8);
                        uVar14 = 0xfae1;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar4 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar9 + 0x10),DAT_0015cfc4/*=quick_lift_speed*/);
                      if (iVar4 == 0) {
                        uVar14 = 0xfae2;
                        uVar15 = 0x6ef;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(iVar7 + 4),&PyMethod_Type);
                      if (iVar2 == 0) {
                        iVar5 = 0;
                        iVar2 = 0;
                      }
                      else {
                        iVar2 = *(int *)(iVar7 + 0xc);
                        if (iVar2 == 0) {
                          iVar5 = 0;
                        }
                        else {
                          iVar3 = *(int *)(iVar7 + 8);
                          FUN_00027a8c/*=Py_INCREF*/(iVar2);
                          FUN_00027a8c/*=Py_INCREF*/(iVar3);
                          iVar5 = 1;
                          FUN_00026bb0/*=Py_DECREF*/(iVar7);
                          iVar7 = iVar3;
                        }
                      }
                      iVar13 = iVar5 + 2;
                      uVar14 = *(undefined4 *)(iVar7 + 4);
                      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyFunction_Type);
                      if (iVar3 == 0) {
                        iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyCFunction_Type);
                        if (((iVar3 != 0) ||
                            (iVar3 = PyType_IsSubtype(uVar14,&PyCFunction_Type), iVar3 != 0)) &&
                           ((*(uint *)(*(int *)(iVar7 + 8) + 8) & 0xffffff8d) == 0x80)) {
                          local_3c[0] = iVar12;
                          local_3c[1] = iVar4;
                          iVar5 = FUN_000260b8(iVar7,local_3c + -iVar5,iVar13);
                          if (iVar5 != 0) goto LAB_0005f730;
                          uVar14 = 0xfafc;
                          uVar15 = 0x6ef;
                          iVar6 = 0;
                          iVar5 = 0;
                          iVar3 = 0;
                          goto LAB_0005e4d4;
                        }
                        iVar3 = PyTuple_New(iVar13);
                        if (iVar3 == 0) {
                          uVar14 = 0xfb03;
                          uVar15 = 0x6ef;
                          iVar6 = 0;
                          iVar5 = 0;
                          goto LAB_0005e4d4;
                        }
                        iVar5 = iVar3 + iVar5 * 4;
                        if (iVar2 != 0) {
                          *(int *)(iVar3 + 0xc) = iVar2;
                        }
                        FUN_00027a8c/*=Py_INCREF*/(iVar12);
                        *(int *)(iVar5 + 0xc) = iVar12;
                        *(int *)(iVar5 + 0x10) = iVar4;
                        iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar7,iVar3,0);
                        if (iVar5 == 0) {
                          uVar14 = 0xfb0e;
                          uVar15 = 0x6ef;
                          iVar6 = 0;
                          iVar5 = 0;
                          iVar4 = 0;
                          iVar2 = 0;
                          goto LAB_0005e4d4;
                        }
                      }
                      else {
                        local_3c[0] = iVar12;
                        local_3c[1] = iVar4;
                        iVar5 = FUN_0002e684(iVar7,local_3c + -iVar5,iVar13);
                        if (iVar5 == 0) {
                          uVar14 = 0xfaf3;
                          uVar15 = 0x6ef;
                          iVar6 = 0;
                          iVar5 = 0;
                          iVar3 = 0;
                          goto LAB_0005e4d4;
                        }
LAB_0005f730:
                        FUN_00027104/*=Py_XDECREF*/(iVar2);
                        iVar3 = iVar4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(iVar3);
                      FUN_00026bb0/*=Py_DECREF*/(iVar7);
                      FUN_00026bb0/*=Py_DECREF*/(iVar5);
                      uVar8 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar11);
                      if ((int)uVar8 < 0) {
                        iVar7 = 0;
                        uVar14 = 0xfb1c;
                        uVar15 = 0x6f0;
                        iVar5 = 0;
                        iVar4 = 0;
                        iVar3 = 0;
                        iVar6 = 0;
                        iVar2 = 0;
                        goto LAB_0005e4d4;
                      }
                      local_50 = local_50 + 1;
                      if (uVar8 != 0) {
                        uVar8 = 1;
                      }
                      if (local_50 == 5) {
                        uVar8 = uVar8 | 1;
                      }
                      iVar2 = local_7c;
                      uVar14 = local_68;
                      iVar7 = local_90;
                      local_74 = local_84;
                      local_70 = local_78;
                    } while (uVar8 == 0);
                    FUN_00026bb0/*=Py_DECREF*/(iVar6);
                    FUN_00026bb0/*=Py_DECREF*/(local_90);
                    if (*(int *)(iVar9 + 0x10) == 0) {
                      FUN_00026728(&DAT_00141cf8);
                      uVar14 = 0xfb44;
                      uVar15 = 0x6f3;
                      iVar7 = 0;
                      iVar6 = 0;
                      iVar5 = 0;
                      iVar3 = 0;
                      iVar4 = 0;
                      local_90 = 0;
                      iVar2 = 0;
                      local_8c = 0;
                    }
                    else {
                      local_90 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar9 + 0x10),DAT_0015dc6c/*=pro_idxs*/);
                      if (local_90 == 0) {
                        uVar14 = 0xfb45;
                        uVar15 = 0x6f3;
                        iVar7 = 0;
                        iVar6 = 0;
                        iVar5 = 0;
                        iVar3 = 0;
                        iVar4 = 0;
                        iVar2 = 0;
                        local_8c = 0;
                      }
                      else {
                        iVar2 = PyObject_Size();
                        if (iVar2 == -1) {
                          iVar7 = 0;
                          uVar14 = 0xfb47;
                          local_8c = 0;
                          uVar15 = 0x6f3;
                          iVar5 = 0;
                          iVar4 = 0;
                          iVar3 = 0;
                          iVar6 = 0;
                          iVar2 = 0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(local_90);
                          local_90 = PyLong_FromSsize_t(iVar2);
                          if (local_90 == 0) {
                            uVar14 = 0xfb49;
                            uVar15 = 0x6f3;
                            iVar7 = 0;
                            iVar6 = 0;
                            iVar5 = 0;
                            iVar3 = 0;
                            iVar4 = 0;
                            iVar2 = 0;
                            local_8c = 0;
                          }
                          else {
                            local_8c = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,local_90);
                            if (local_8c == 0) {
                              uVar14 = 0xfb4b;
                              uVar15 = 0x6f3;
                              iVar7 = 0;
                              iVar6 = 0;
                              iVar5 = 0;
                              iVar3 = 0;
                              iVar4 = 0;
                              iVar2 = 0;
                            }
                            else {
                              FUN_00026bb0/*=Py_DECREF*/(local_90);
                              local_90 = PyTuple_New(1);
                              if (local_90 == 0) {
                                uVar14 = 0xfb4e;
                                uVar15 = 0x6f3;
                                iVar7 = 0;
                                iVar6 = 0;
                                iVar5 = 0;
                                iVar3 = 0;
                                iVar4 = 0;
                                iVar2 = 0;
                              }
                              else {
                                *(int *)(local_90 + 0xc) = local_8c;
                                local_8c = PyDict_New();
                                if (local_8c == 0) {
                                  uVar14 = 0xfb53;
                                  uVar15 = 0x6f3;
                                  iVar7 = 0;
                                  iVar6 = 0;
                                  iVar5 = 0;
                                  iVar3 = 0;
                                  iVar4 = 0;
                                  iVar2 = 0;
                                }
                                else {
                                  iVar5 = FUN_0002d54c(&DAT_00155e3c,DAT_0015e4d4/*=PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.<locals>.pro...*/,iVar9,DAT_0015dc60/*=extras.prtouch_v3_wrapper*/
                                                       ,DAT_0015da8c,0);
                                  if (iVar5 == 0) {
                                    iVar7 = 0;
                                    iVar4 = 0;
                                    iVar3 = 0;
                                    iVar6 = 0;
                                    uVar14 = 0xfb55;
                                    uVar15 = 0x6f3;
                                    iVar2 = 0;
                                  }
                                  else {
                                    iVar2 = PyDict_SetItem(local_8c,DAT_0015e178/*=key*/,iVar5);
                                    if (iVar2 < 0) {
                                      iVar7 = 0;
                                      uVar14 = 0xfb57;
                                      uVar15 = 0x6f3;
                                      iVar4 = 0;
                                      iVar3 = 0;
                                      iVar6 = 0;
                                      iVar2 = 0;
                                    }
                                    else {
                                      FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                      iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc1c,local_90,local_8c);
                                      if (iVar5 == 0) {
                                        uVar14 = 0xfb59;
                                        uVar15 = 0x6f3;
                                        iVar7 = 0;
                                        iVar6 = 0;
                                        iVar3 = 0;
                                        iVar4 = 0;
                                        iVar2 = 0;
                                      }
                                      else {
                                        FUN_00026bb0/*=Py_DECREF*/(local_90);
                                        FUN_00026bb0/*=Py_DECREF*/(local_8c);
                                        iVar6 = FUN_0002e468(local_6c,iVar5);
                                        if (iVar6 == 0) {
                                          uVar14 = 0xfb5d;
                                          uVar15 = 0x6f3;
                                          iVar7 = 0;
                                          iVar3 = 0;
                                          iVar4 = 0;
                                          local_90 = 0;
                                          iVar2 = 0;
                                          local_8c = 0;
                                        }
                                        else {
                                          FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                          if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e4dc &&
                                              *(int *)(DAT_0015da8c + 0x10) == DAT_0015e4d8) {
                                            if (DAT_0015e4e0 == 0) {
                                              iVar5 = FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dcc4/*=logging*/);
                                            }
                                            else {
                                              FUN_00027a8c/*=Py_INCREF*/();
                                              iVar5 = DAT_0015e4e0;
                                            }
                                          }
                                          else {
                                            iVar5 = FUN_000283f4(DAT_0015dcc4/*=logging*/,&DAT_0015e4d8);
                                          }
                                          if (iVar5 == 0) {
                                            uVar14 = 0xfb6a;
                                            uVar15 = 0x6f4;
                                            iVar7 = 0;
                                            iVar3 = 0;
                                            iVar4 = 0;
                                            local_90 = 0;
                                            iVar2 = 0;
                                            local_8c = 0;
                                          }
                                          else {
                                            local_90 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(iVar5,DAT_0015e2fc/*=info*/);
                                            if (local_90 == 0) {
                                              uVar15 = 0x6f4;
                                              uVar14 = 0xfb6c;
                                              iVar7 = 0;
                                              iVar3 = 0;
                                              iVar4 = 0;
                                              iVar2 = 0;
                                              local_8c = 0;
                                            }
                                            else {
                                              FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                              if (*(int *)(iVar9 + 0x10) == 0) {
                                                uVar15 = 0x6f5;
                                                FUN_00026728(&DAT_00141cf8);
                                                uVar14 = 0xfb77;
                                                iVar7 = 0;
                                                iVar5 = 0;
                                                iVar3 = 0;
                                                iVar4 = 0;
                                                iVar2 = 0;
                                                local_8c = 0;
                                              }
                                              else {
                                                iVar5 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar9 + 0x10),
                                                                     DAT_0015dc6c/*=pro_idxs*/);
                                                if (iVar5 == 0) {
                                                  uVar14 = 0xfb78;
                                                  uVar15 = 0x6f5;
                                                  iVar7 = 0;
                                                  iVar3 = 0;
                                                  iVar4 = 0;
                                                  iVar2 = 0;
                                                  local_8c = 0;
                                                }
                                                else {
                                                  iVar2 = PyObject_Size();
                                                  if (iVar2 == -1) {
                                                    iVar7 = 0;
                                                    local_8c = 0;
                                                    uVar14 = 0xfb7a;
                                                    uVar15 = 0x6f5;
                                                    iVar4 = 0;
                                                    iVar3 = 0;
                                                    iVar2 = 0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                    iVar5 = PyLong_FromSsize_t(iVar2);
                                                    if (iVar5 == 0) {
                                                      uVar14 = 0xfb7c;
                                                      uVar15 = 0x6f5;
                                                      iVar7 = 0;
                                                      iVar3 = 0;
                                                      iVar4 = 0;
                                                      iVar2 = 0;
                                                      local_8c = 0;
                                                    }
                                                    else {
                                                      iVar7 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,iVar5);
                                                      if (iVar7 == 0) {
                                                        uVar14 = 0xfb7e;
                                                        uVar15 = 0x6f5;
                                                        iVar3 = 0;
                                                        iVar4 = 0;
                                                        iVar2 = 0;
                                                        local_8c = 0;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                        iVar5 = PyTuple_New(1);
                                                        if (iVar5 == 0) {
                                                          uVar14 = 0xfb81;
                                                          uVar15 = 0x6f5;
                                                          iVar3 = 0;
                                                          iVar4 = 0;
                                                          iVar2 = 0;
                                                          local_8c = 0;
                                                        }
                                                        else {
                                                          *(int *)(iVar5 + 0xc) = iVar7;
                                                          iVar7 = PyDict_New();
                                                          if (iVar7 == 0) {
                                                            uVar14 = 0xfb86;
                                                            uVar15 = 0x6f5;
                                                            iVar3 = 0;
                                                            iVar4 = 0;
                                                            iVar2 = 0;
                                                            local_8c = 0;
                                                          }
                                                          else {
                                                            iVar3 = FUN_0002d54c(&DAT_00155e4c,
                                                                                 DAT_0015e4d4/*=PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.<locals>.pro...*/,iVar9,
                                                                                 DAT_0015dc60/*=extras.prtouch_v3_wrapper*/,
                                                                                 DAT_0015da8c,0);
                                                            if (iVar3 == 0) {
                                                              local_8c = 0;
                                                              iVar4 = 0;
                                                              uVar14 = 0xfb88;
                                                              uVar15 = 0x6f5;
                                                              iVar2 = 0;
                                                            }
                                                            else {
                                                              iVar2 = PyDict_SetItem(iVar7,
                                                  DAT_0015e178/*=key*/,iVar3);
                                                  if (iVar2 < 0) {
                                                    local_8c = 0;
                                                    uVar14 = 0xfb8a;
                                                    uVar15 = 0x6f5;
                                                    iVar4 = 0;
                                                    iVar2 = 0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                                    iVar3 = FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc1c,iVar5,iVar7);
                                                    if (iVar3 == 0) {
                                                      uVar14 = 0xfb8c;
                                                      uVar15 = 0x6f5;
                                                      iVar4 = 0;
                                                      iVar2 = 0;
                                                      local_8c = 0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar7);
                                                      iVar2 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                            (local_90 + 4),
                                                                           &PyMethod_Type);
                                                      if (iVar2 == 0) {
                                                        iVar7 = 0;
                                                        iVar2 = 0;
                                                      }
                                                      else {
                                                        iVar7 = *(int *)(local_90 + 0xc);
                                                        if (iVar7 == 0) {
                                                          iVar2 = 0;
                                                        }
                                                        else {
                                                          iVar9 = *(int *)(local_90 + 8);
                                                          FUN_00027a8c/*=Py_INCREF*/(iVar7);
                                                          FUN_00027a8c/*=Py_INCREF*/(iVar9);
                                                          FUN_00026bb0/*=Py_DECREF*/(local_90);
                                                          iVar2 = 1;
                                                          local_90 = iVar9;
                                                        }
                                                      }
                                                      iVar5 = iVar2 + 5;
                                                      uVar14 = *(undefined4 *)(local_90 + 4);
                                                      iVar9 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&PyFunction_Type);
                                                      if (iVar9 == 0) {
                                                        iVar9 = FUN_00027688/*=Py_IS_TYPE*/(uVar14,&
                                                  PyCFunction_Type);
                                                  if (((iVar9 == 0) &&
                                                      (iVar9 = PyType_IsSubtype(uVar14,&
                                                  PyCFunction_Type), iVar9 == 0)) ||
                                                  ((*(uint *)(*(int *)(local_90 + 8) + 8) &
                                                   0xffffff8d) != 0x80)) {
                                                    iVar5 = PyTuple_New(iVar5);
                                                    if (iVar5 == 0) {
                                                      uVar14 = 0xfbaf;
                                                      uVar15 = 0x6f4;
                                                      iVar4 = 0;
                                                      iVar2 = 0;
                                                      local_8c = 0;
                                                    }
                                                    else {
                                                      iVar2 = iVar5 + iVar2 * 4;
                                                      if (iVar7 != 0) {
                                                        *(int *)(iVar5 + 0xc) = iVar7;
                                                      }
                                                      FUN_00027a8c/*=Py_INCREF*/(DAT_0015e4e4/*=pos_x = %f ,pos_y = %f, min_idx: %s bst_z(bst_z): %s*/);
                                                      *(int *)(iVar2 + 0xc) = DAT_0015e4e4/*=pos_x = %f ,pos_y = %f, min_idx: %s bst_z(bst_z): %s*/;
                                                      FUN_00027a8c/*=Py_INCREF*/(param_2);
                                                      *(int *)(iVar2 + 0x10) = param_2;
                                                      FUN_00027a8c/*=Py_INCREF*/(param_3);
                                                      *(int *)(iVar2 + 0x18) = iVar3;
                                                      *(int *)(iVar2 + 0x14) = param_3;
                                                      FUN_00027a8c/*=Py_INCREF*/(iVar6);
                                                      *(int *)(iVar2 + 0x1c) = iVar6;
                                                      iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_90,iVar5,0);
                                                      if (iVar2 != 0) goto LAB_0005fd24;
                                                      uVar14 = 0xfbc3;
                                                      uVar15 = 0x6f4;
                                                      iVar7 = 0;
                                                      iVar3 = 0;
                                                      iVar4 = 0;
                                                      iVar2 = 0;
                                                      local_8c = 0;
                                                    }
                                                  }
                                                  else {
                                                    local_3c[0] = DAT_0015e4e4/*=pos_x = %f ,pos_y = %f, min_idx: %s bst_z(bst_z): %s*/;
                                                    local_3c[1] = param_2;
                                                    local_3c[2] = param_3;
                                                    local_3c[3] = iVar3;
                                                    local_2c = iVar6;
                                                    iVar2 = FUN_000260b8(local_90,local_3c + -iVar2,
                                                                         iVar5);
                                                    if (iVar2 != 0) goto LAB_0005fd18;
                                                    uVar14 = 0xfba8;
                                                    uVar15 = 0x6f4;
                                                    iVar5 = 0;
                                                    iVar4 = 0;
                                                    iVar2 = 0;
                                                    local_8c = 0;
                                                  }
                                                  }
                                                  else {
                                                    local_3c[0] = DAT_0015e4e4/*=pos_x = %f ,pos_y = %f, min_idx: %s bst_z(bst_z): %s*/;
                                                    local_3c[1] = param_2;
                                                    local_3c[2] = param_3;
                                                    local_3c[3] = iVar3;
                                                    local_2c = iVar6;
                                                    iVar2 = FUN_0002e684(local_90,local_3c + -iVar2,
                                                                         iVar5);
                                                    if (iVar2 == 0) {
                                                      uVar14 = 0xfb9f;
                                                      uVar15 = 0x6f4;
                                                      iVar5 = 0;
                                                      iVar4 = 0;
                                                      iVar2 = 0;
                                                      local_8c = 0;
                                                    }
                                                    else {
LAB_0005fd18:
                                                      FUN_00027104/*=Py_XDECREF*/(iVar7);
                                                      iVar5 = iVar3;
LAB_0005fd24:
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar5);
                                                      FUN_00026bb0/*=Py_DECREF*/(local_90);
                                                      FUN_00026bb0/*=Py_DECREF*/(iVar2);
                                                      FUN_00027104/*=Py_XDECREF*/(0);
                                                      local_8c = PyTuple_New(2);
                                                      if (local_8c == 0) {
                                                        uVar15 = 0x6fa;
                                                        uVar14 = 0xfbd2;
                                                        iVar7 = 0;
                                                        iVar5 = 0;
                                                        iVar3 = 0;
                                                        iVar4 = 0;
                                                        local_90 = 0;
                                                        iVar2 = 0;
                                                      }
                                                      else {
                                                        FUN_00027a8c/*=Py_INCREF*/(iVar6);
                                                        uVar15 = DAT_0015cca0;
                                                        *(int *)(local_8c + 0xc) = iVar6;
                                                        FUN_00027a8c/*=Py_INCREF*/(uVar15);
                                                        uVar14 = DAT_0015cc2c;
                                                        *(undefined4 *)(local_8c + 0x10) = uVar15;
                                                        iVar9 = FUN_000269c4/*=__Pyx_PyObject_Call*/(uVar14,local_8c,0);
                                                        if (iVar9 != 0) {
                                                          FUN_00026bb0/*=Py_DECREF*/(local_8c);
                                                          goto LAB_0005fda0;
                                                        }
                                                        uVar14 = 0xfbda;
                                                        uVar15 = 0x6fa;
                                                        iVar7 = 0;
                                                        iVar5 = 0;
                                                        iVar3 = 0;
                                                        iVar4 = 0;
                                                        local_90 = 0;
                                                        iVar2 = 0;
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
      }
    }
  }
LAB_0005e4d4:
  iVar9 = 0;
  FUN_00027104/*=Py_XDECREF*/(iVar2);
  FUN_00027104/*=Py_XDECREF*/(local_90);
  FUN_00027104/*=Py_XDECREF*/(iVar3);
  FUN_00027104/*=Py_XDECREF*/(iVar4);
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00027104/*=Py_XDECREF*/(local_8c);
  FUN_00027104/*=Py_XDECREF*/(iVar7);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.probe_abnormal_retry"
               ,uVar14,uVar15,"klippy/extras/prtouch_v3_wrapper.py");
  iVar12 = local_80;
LAB_0005fda0:
  FUN_00027104/*=Py_XDECREF*/(local_6c);
  FUN_00027104/*=Py_XDECREF*/(local_7c);
  FUN_00027104/*=Py_XDECREF*/(local_68);
  FUN_00027104/*=Py_XDECREF*/(local_78);
  FUN_00027104/*=Py_XDECREF*/(local_84);
  FUN_00027104/*=Py_XDECREF*/(local_88);
  FUN_00027104/*=Py_XDECREF*/(iVar12);
  FUN_00027104/*=Py_XDECREF*/(iVar6);
  return iVar9;
}


/* FUN_000570c0 @ 000570c0 */

undefined * FUN_000570c0(int param_1,undefined *param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  int iVar10;
  undefined *puVar11;
  undefined *puVar12;
  int iVar13;
  undefined4 uVar14;
  code *pcVar15;
  undefined *puVar16;
  dword *pdVar17;
  undefined *puVar18;
  undefined *puVar19;
  undefined *puVar20;
  undefined4 uVar21;
  undefined *puVar22;
  undefined *local_b4;
  code *local_b0;
  undefined *local_ac;
  undefined *local_a8;
  undefined *local_a4;
  undefined *local_a0;
  undefined *local_9c;
  undefined *local_98;
  undefined *local_94;
  undefined *local_90;
  undefined *local_8c;
  undefined *local_88;
  undefined *local_84;
  undefined *local_80;
  int local_7c;
  undefined *local_78;
  undefined *local_74;
  undefined *local_70;
  undefined *local_6c;
  undefined *local_68;
  undefined *local_60;
  undefined *local_58;
  undefined *local_54;
  undefined *local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  int local_38;
  undefined *local_34;
  undefined *local_30 [3];
  
  iVar10 = *(int *)(param_1 + 0x34);
  local_58 = (undefined *)0x0;
  local_54 = (undefined *)0x0;
  local_50 = (undefined *)0x0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  local_3c = 0;
  local_38 = 0;
  FUN_00027a8c/*=Py_INCREF*/(param_2);
  local_60 = param_2;
  if (*(int *)(iVar10 + 0x10) == 0) {
    uVar21 = 0x6fc;
    FUN_00026728(&DAT_00141cf8);
    pdVar17 = (dword *)0xfc5c;
    local_b4 = (undefined *)0x0;
    local_a8 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = 0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_b0 = (code *)(undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a4 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_68 = (undefined *)0x0;
  }
  else {
    puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar10 + 0x10),DAT_0015e098/*=printer*/);
    if (puVar12 == (undefined *)0x0) {
      pdVar17 = (dword *)0xfc5d;
      uVar21 = 0x6fc;
      puVar11 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      local_b0 = (code *)0x0;
      local_ac = (undefined *)0x0;
      local_a8 = (undefined *)0x0;
      local_a4 = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = 0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      local_68 = (undefined *)0x0;
    }
    else {
      local_58 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar12,DAT_0015e108/*=lookup_object*/);
      if (local_58 == (undefined *)0x0) {
        uVar21 = 0x6fc;
        pdVar17 = (dword *)0xfc5f;
        puVar11 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        local_b0 = (code *)0x0;
        local_ac = (undefined *)0x0;
        local_a8 = (undefined *)0x0;
        local_a4 = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        local_7c = 0;
        local_78 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        local_6c = (undefined *)0x0;
        local_68 = (undefined *)0x0;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(puVar12);
        local_7c = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_58,DAT_0015d08c,0);
        if (local_7c == 0) {
          uVar21 = 0x6fc;
          pdVar17 = (dword *)0xfc62;
          puVar11 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          local_b4 = (undefined *)0x0;
          local_b0 = (code *)0x0;
          local_ac = (undefined *)0x0;
          local_a8 = (undefined *)0x0;
          local_a4 = (undefined *)0x0;
          local_a0 = (undefined *)0x0;
          local_9c = (undefined *)0x0;
          local_98 = (undefined *)0x0;
          local_94 = (undefined *)0x0;
          local_90 = (undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          local_78 = (undefined *)0x0;
          local_74 = (undefined *)0x0;
          local_70 = (undefined *)0x0;
          local_6c = (undefined *)0x0;
          local_68 = (undefined *)0x0;
        }
        else {
          FUN_00026bb0/*=Py_DECREF*/(local_58);
          local_58 = (undefined *)0x0;
          if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e414 &&
              *(int *)(DAT_0015da8c + 0x10) == DAT_0015e410) {
            if (DAT_0015e418 == (undefined *)0x0) {
              local_b4 = (undefined *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015e41c/*=os*/);
            }
            else {
              FUN_00027a8c/*=Py_INCREF*/();
              local_b4 = DAT_0015e418;
            }
          }
          else {
            local_b4 = (undefined *)FUN_000283f4(DAT_0015e41c/*=os*/,&DAT_0015e410,&DAT_0015e418);
          }
          local_58 = local_b4;
          if (local_b4 == (undefined *)0x0) {
            uVar21 = 0x6fd;
            pdVar17 = (dword *)0xfc6f;
            local_a8 = local_b4;
            local_a0 = local_b4;
            local_80 = local_b4;
            local_b0 = (code *)local_b4;
            local_ac = local_b4;
            local_a4 = local_b4;
            local_9c = local_b4;
            local_98 = local_b4;
            local_90 = local_b4;
            local_94 = local_b4;
            local_88 = local_b4;
            local_78 = local_b4;
            local_74 = local_b4;
            local_6c = local_b4;
            local_68 = local_b4;
            local_70 = local_b4;
            local_84 = local_b4;
            local_8c = local_b4;
            puVar11 = (undefined *)0x0;
            puVar9 = (undefined *)0x0;
            puVar8 = (undefined *)0x0;
            puVar16 = (undefined *)0x0;
            puVar12 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
          }
          else {
            local_54 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_b4,DAT_0015dcbc/*=path*/);
            if (local_54 == (undefined *)0x0) {
              uVar21 = 0x6fd;
              pdVar17 = (dword *)0xfc71;
              puVar11 = (undefined *)0x0;
              puVar9 = (undefined *)0x0;
              puVar8 = (undefined *)0x0;
              puVar16 = (undefined *)0x0;
              puVar12 = (undefined *)0x0;
              puVar7 = (undefined *)0x0;
              local_b4 = (undefined *)0x0;
              local_b0 = (code *)0x0;
              local_ac = (undefined *)0x0;
              local_a8 = (undefined *)0x0;
              local_a4 = (undefined *)0x0;
              local_a0 = (undefined *)0x0;
              local_9c = (undefined *)0x0;
              local_98 = (undefined *)0x0;
              local_94 = (undefined *)0x0;
              local_90 = (undefined *)0x0;
              local_8c = (undefined *)0x0;
              local_88 = (undefined *)0x0;
              local_84 = (undefined *)0x0;
              local_80 = (undefined *)0x0;
              local_78 = (undefined *)0x0;
              local_74 = (undefined *)0x0;
              local_70 = (undefined *)0x0;
              local_6c = (undefined *)0x0;
              local_68 = (undefined *)0x0;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(local_58);
              local_58 = (undefined *)0x0;
              local_58 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,DAT_0015e420/*=join*/);
              if (local_58 == (undefined *)0x0) {
                uVar21 = 0x6fd;
                pdVar17 = (dword *)0xfc74;
                puVar11 = (undefined *)0x0;
                puVar9 = (undefined *)0x0;
                puVar8 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                puVar12 = (undefined *)0x0;
                puVar7 = (undefined *)0x0;
                local_b4 = (undefined *)0x0;
                local_b0 = (code *)0x0;
                local_ac = (undefined *)0x0;
                local_a8 = (undefined *)0x0;
                local_a4 = (undefined *)0x0;
                local_a0 = (undefined *)0x0;
                local_9c = (undefined *)0x0;
                local_98 = (undefined *)0x0;
                local_94 = (undefined *)0x0;
                local_90 = (undefined *)0x0;
                local_8c = (undefined *)0x0;
                local_88 = (undefined *)0x0;
                local_84 = (undefined *)0x0;
                local_80 = (undefined *)0x0;
                local_78 = (undefined *)0x0;
                local_74 = (undefined *)0x0;
                local_70 = (undefined *)0x0;
                local_6c = (undefined *)0x0;
                local_68 = (undefined *)0x0;
              }
              else {
                FUN_00026bb0/*=Py_DECREF*/(local_54);
                local_54 = (undefined *)0x0;
                local_54 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_7c,DAT_0015e424/*=sdcard_dirname*/);
                puVar12 = local_58;
                if (local_54 == (undefined *)0x0) {
                  uVar21 = 0x6fd;
                  pdVar17 = (dword *)0xfc77;
                  puVar11 = (undefined *)0x0;
                  puVar9 = (undefined *)0x0;
                  puVar8 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar12 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_b4 = (undefined *)0x0;
                  local_b0 = (code *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a8 = (undefined *)0x0;
                  local_a4 = (undefined *)0x0;
                  local_a0 = (undefined *)0x0;
                  local_9c = (undefined *)0x0;
                  local_98 = (undefined *)0x0;
                  local_94 = (undefined *)0x0;
                  local_90 = (undefined *)0x0;
                  local_8c = (undefined *)0x0;
                  local_88 = (undefined *)0x0;
                  local_84 = (undefined *)0x0;
                  local_80 = (undefined *)0x0;
                  local_78 = (undefined *)0x0;
                  local_74 = (undefined *)0x0;
                  local_70 = (undefined *)0x0;
                  local_6c = (undefined *)0x0;
                  local_68 = (undefined *)0x0;
                }
                else {
                  iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_58 + 4),&PyMethod_Type);
                  if (iVar3 == 0) {
                    iVar3 = 0;
                    puVar16 = (undefined *)0x0;
                  }
                  else {
                    puVar16 = *(undefined **)(puVar12 + 0xc);
                    if (puVar16 == (undefined *)0x0) {
                      iVar3 = 0;
                    }
                    else {
                      puVar11 = *(undefined **)(puVar12 + 8);
                      FUN_00027a8c/*=Py_INCREF*/(puVar16);
                      FUN_00027a8c/*=Py_INCREF*/(puVar11);
                      puVar12 = local_58;
                      iVar3 = 1;
                      local_58 = puVar11;
                      FUN_00026bb0/*=Py_DECREF*/(puVar12);
                    }
                  }
                  puVar12 = local_58;
                  iVar13 = iVar3 + 2;
                  uVar21 = *(undefined4 *)(local_58 + 4);
                  iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar21,&PyFunction_Type);
                  if (iVar4 == 0) {
                    iVar4 = FUN_00027688/*=Py_IS_TYPE*/(uVar21,&PyCFunction_Type);
                    if (((iVar4 == 0) &&
                        (iVar4 = PyType_IsSubtype(uVar21,&PyCFunction_Type), iVar4 == 0)) ||
                       ((*(uint *)(*(int *)(local_58 + 8) + 8) & 0xffffff8d) != 0x80)) {
                      local_50 = (undefined *)PyTuple_New(iVar13);
                      if (local_50 == (undefined *)0x0) {
                        uVar21 = 0x6fd;
                        pdVar17 = (dword *)0xfc98;
                        puVar11 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar7 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        local_b0 = (code *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a8 = (undefined *)0x0;
                        local_a4 = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_90 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        local_88 = (undefined *)0x0;
                        local_84 = (undefined *)0x0;
                        local_80 = (undefined *)0x0;
                        local_78 = (undefined *)0x0;
                        local_74 = (undefined *)0x0;
                        local_70 = (undefined *)0x0;
                        local_6c = (undefined *)0x0;
                        local_68 = (undefined *)0x0;
                      }
                      else {
                        if (puVar16 != (undefined *)0x0) {
                          *(undefined **)(local_50 + 0xc) = puVar16;
                        }
                        *(undefined **)(local_50 + iVar13 * 4 + 4) = local_54;
                        FUN_00027a8c/*=Py_INCREF*/(param_2);
                        *(undefined **)(local_50 + iVar3 * 4 + 0x10) = param_2;
                        local_54 = (undefined *)0x0;
                        local_b4 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(local_58,local_50,0);
                        if (local_b4 != (undefined *)0x0) {
                          FUN_00026bb0/*=Py_DECREF*/(local_50);
                          local_50 = (undefined *)0x0;
                          goto LAB_00057604;
                        }
                        uVar21 = 0x6fd;
                        pdVar17 = (dword *)0xfca3;
                        puVar11 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar16 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar7 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        local_b0 = (code *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a8 = (undefined *)0x0;
                        local_a4 = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_90 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        local_88 = (undefined *)0x0;
                        local_84 = (undefined *)0x0;
                        local_80 = (undefined *)0x0;
                        local_78 = (undefined *)0x0;
                        local_74 = (undefined *)0x0;
                        local_70 = (undefined *)0x0;
                        local_6c = (undefined *)0x0;
                        local_68 = (undefined *)0x0;
                      }
                    }
                    else {
                      local_30[0] = local_54;
                      local_34 = puVar16;
                      local_30[1] = param_2;
                      local_b4 = (undefined *)FUN_000260b8(local_58,local_30 + -iVar3,iVar13);
                      if (local_b4 != (undefined *)0x0) goto LAB_000575ec;
                      pdVar17 = (dword *)0xfc91;
                      uVar21 = 0x6fd;
                      puVar11 = (undefined *)0x0;
                      puVar9 = (undefined *)0x0;
                      puVar8 = (undefined *)0x0;
                      puVar12 = (undefined *)0x0;
                      puVar7 = (undefined *)0x0;
                      local_b4 = (undefined *)0x0;
                      local_b0 = (code *)0x0;
                      local_ac = (undefined *)0x0;
                      local_a8 = (undefined *)0x0;
                      local_a4 = (undefined *)0x0;
                      local_a0 = (undefined *)0x0;
                      local_9c = (undefined *)0x0;
                      local_98 = (undefined *)0x0;
                      local_94 = (undefined *)0x0;
                      local_90 = (undefined *)0x0;
                      local_8c = (undefined *)0x0;
                      local_88 = (undefined *)0x0;
                      local_84 = (undefined *)0x0;
                      local_80 = (undefined *)0x0;
                      local_78 = (undefined *)0x0;
                      local_74 = (undefined *)0x0;
                      local_70 = (undefined *)0x0;
                      local_6c = (undefined *)0x0;
                      local_68 = (undefined *)0x0;
                    }
                  }
                  else {
                    local_30[0] = local_54;
                    local_34 = puVar16;
                    local_30[1] = param_2;
                    local_b4 = (undefined *)FUN_0002e684(puVar12,local_30 + -iVar3,iVar13);
                    if (local_b4 == (undefined *)0x0) {
                      pdVar17 = (dword *)0xfc88;
                      uVar21 = 0x6fd;
                      local_b4 = (undefined *)0x0;
                      local_a8 = (undefined *)0x0;
                      local_94 = (undefined *)0x0;
                      local_90 = (undefined *)0x0;
                      local_8c = (undefined *)0x0;
                      local_84 = (undefined *)0x0;
                      local_80 = (undefined *)0x0;
                      local_78 = (undefined *)0x0;
                      local_74 = (undefined *)0x0;
                      local_70 = (undefined *)0x0;
                      local_6c = (undefined *)0x0;
                      puVar11 = (undefined *)0x0;
                      puVar9 = (undefined *)0x0;
                      puVar8 = (undefined *)0x0;
                      puVar12 = (undefined *)0x0;
                      puVar7 = (undefined *)0x0;
                      local_b0 = (code *)(undefined *)0x0;
                      local_ac = (undefined *)0x0;
                      local_a4 = (undefined *)0x0;
                      local_a0 = (undefined *)0x0;
                      local_9c = (undefined *)0x0;
                      local_98 = (undefined *)0x0;
                      local_88 = (undefined *)0x0;
                      local_68 = (undefined *)0x0;
                    }
                    else {
LAB_000575ec:
                      FUN_00027104/*=Py_XDECREF*/(puVar16);
                      FUN_00026bb0/*=Py_DECREF*/(local_54);
                      local_54 = (undefined *)0x0;
LAB_00057604:
                      local_60 = local_b4;
                      FUN_00026bb0/*=Py_DECREF*/(local_58);
                      local_58 = (undefined *)0x0;
                      FUN_00026bb0/*=Py_DECREF*/(param_2);
                      iVar4 = _PyThreadState_UncheckedGet();
                      FUN_00029e44(iVar4,&local_4c,&local_48,&local_44);
                      iVar3 = PyTuple_New(2);
                      if (iVar3 == 0) {
                        pdVar17 = (dword *)0xfcc3;
                        local_b4 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        local_84 = (undefined *)0x0;
                        local_70 = (undefined *)0x0;
                      }
                      else {
                        FUN_00027a8c/*=Py_INCREF*/(local_b4);
                        uVar21 = DAT_0015d1f8/*=r*/;
                        *(undefined **)(iVar3 + 0xc) = local_b4;
                        FUN_00027a8c/*=Py_INCREF*/(uVar21);
                        uVar21 = DAT_0015cc34;
                        *(undefined4 *)(iVar3 + 0x10) = DAT_0015d1f8/*=r*/;
                        local_58 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(uVar21,iVar3,0);
                        if (local_58 == (undefined *)0x0) {
                          pdVar17 = (dword *)0xfccb;
                          local_b4 = (undefined *)0x0;
                          local_8c = (undefined *)0x0;
                          local_84 = (undefined *)0x0;
                          local_70 = (undefined *)0x0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(iVar3);
                          iVar13 = FUN_00027f4c(local_58,DAT_0015e238/*=__exit__*/);
                          if (iVar13 == 0) {
                            pdVar17 = (dword *)0xfcce;
                            iVar3 = 0;
                            local_b4 = (undefined *)0x0;
                            local_8c = (undefined *)0x0;
                            local_84 = (undefined *)0x0;
                            local_70 = (undefined *)0x0;
                          }
                          else {
                            puVar12 = (undefined *)FUN_00027f4c(local_58,DAT_0015e23c/*=__enter__*/);
                            local_50 = puVar12;
                            if (puVar12 == (undefined *)0x0) {
                              pdVar17 = (dword *)0xfcd0;
                            }
                            else {
                              local_54 = (undefined *)0x0;
                              iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar12 + 4),&PyMethod_Type);
                              if ((iVar3 != 0) &&
                                 (local_54 = *(undefined **)(puVar12 + 0xc),
                                 local_54 != (undefined *)0x0)) {
                                puVar11 = *(undefined **)(puVar12 + 8);
                                FUN_00027a8c/*=Py_INCREF*/();
                                FUN_00027a8c/*=Py_INCREF*/(puVar11);
                                puVar12 = local_50;
                                local_50 = puVar11;
                                FUN_00026bb0/*=Py_DECREF*/(puVar12);
                              }
                              if (local_54 == (undefined *)0x0) {
                                puVar12 = (undefined *)FUN_0004adcc(local_50);
                              }
                              else {
                                puVar12 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/();
                              }
                              FUN_00027104/*=Py_XDECREF*/(local_54);
                              local_54 = (undefined *)0x0;
                              if (puVar12 != (undefined *)0x0) {
                                FUN_00026bb0/*=Py_DECREF*/(local_50);
                                local_50 = puVar12;
                                FUN_00026bb0/*=Py_DECREF*/(local_58);
                                local_58 = (undefined *)0x0;
                                iVar5 = _PyThreadState_UncheckedGet();
                                FUN_00029e44(iVar5,&local_40,&local_3c,&local_38);
                                local_b4 = local_50;
                                local_50 = (undefined *)0x0;
                                if (*(int *)(iVar10 + 0x10) == 0) {
                                  uVar21 = 0xfcf7;
                                  FUN_00026728(&DAT_00141cf8);
                                  local_84 = (undefined *)0x0;
LAB_000577b4:
                                  uVar14 = 0x700;
                                  puVar8 = local_84;
                                  puVar9 = local_84;
                                  local_8c = local_84;
                                }
                                else {
                                  local_50 = (undefined *)
                                             FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar10 + 0x10),DAT_0015dcdc/*=bed_mesh*/);
                                  if (local_50 == (undefined *)0x0) {
                                    uVar21 = 0xfcf8;
                                    local_84 = (undefined *)0x0;
                                    goto LAB_000577b4;
                                  }
                                  local_58 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_50,DAT_0015e428/*=bmc*/);
                                  if (local_58 == (undefined *)0x0) {
                                    uVar21 = 0xfcfa;
                                    local_84 = (undefined *)0x0;
                                    goto LAB_000577b4;
                                  }
                                  FUN_00026bb0/*=Py_DECREF*/(local_50);
                                  local_50 = (undefined *)0x0;
                                  local_50 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_58,DAT_0015e42c/*=mesh_min*/);
                                  if (local_50 == (undefined *)0x0) {
                                    uVar21 = 0xfcfd;
                                    local_84 = (undefined *)0x0;
                                    goto LAB_000577b4;
                                  }
                                  FUN_00026bb0/*=Py_DECREF*/(local_58);
                                  local_58 = (undefined *)0x0;
                                  local_84 = (undefined *)PySequence_List(local_50);
                                  if (local_84 == (undefined *)0x0) {
                                    uVar21 = 0xfd00;
                                    local_58 = (undefined *)0x0;
                                    goto LAB_000577b4;
                                  }
                                  local_58 = local_84;
                                  FUN_00026bb0/*=Py_DECREF*/(local_50);
                                  puVar12 = local_58;
                                  local_50 = (undefined *)0x0;
                                  local_8c = local_58;
                                  local_58 = (undefined *)0x0;
                                  if (*(int *)(iVar10 + 0x10) == 0) {
                                    uVar21 = 0xfd0d;
                                    FUN_00026728(&DAT_00141cf8);
                                    local_84 = (undefined *)0x0;
LAB_00057a78:
                                    puVar8 = (undefined *)0x0;
                                    uVar14 = 0x701;
                                    puVar9 = puVar8;
                                  }
                                  else {
                                    local_58 = (undefined *)
                                               FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar10 + 0x10),DAT_0015dcdc/*=bed_mesh*/);
                                    if (local_58 == (undefined *)0x0) {
                                      uVar21 = 0xfd0e;
                                      local_84 = (undefined *)0x0;
                                      goto LAB_00057a78;
                                    }
                                    local_50 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_58,DAT_0015e428/*=bmc*/);
                                    if (local_50 == (undefined *)0x0) {
                                      uVar21 = 0xfd10;
                                      local_84 = (undefined *)0x0;
                                      goto LAB_00057a78;
                                    }
                                    FUN_00026bb0/*=Py_DECREF*/(local_58);
                                    local_58 = (undefined *)0x0;
                                    local_58 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_50,DAT_0015e430/*=mesh_max*/);
                                    if (local_58 == (undefined *)0x0) {
                                      uVar21 = 0xfd13;
                                      local_84 = (undefined *)0x0;
                                      goto LAB_00057a78;
                                    }
                                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                                    local_50 = (undefined *)0x0;
                                    local_84 = (undefined *)PySequence_List(local_58);
                                    if (local_84 == (undefined *)0x0) {
                                      uVar21 = 0xfd16;
                                      local_50 = (undefined *)0x0;
                                      goto LAB_00057a78;
                                    }
                                    puVar9 = (undefined *)0x0;
                                    local_50 = local_84;
                                    FUN_00026bb0/*=Py_DECREF*/(local_58);
                                    puVar11 = local_50;
                                    local_58 = (undefined *)0x0;
                                    local_84 = local_50;
                                    while( true ) {
                                      local_50 = (undefined *)0x0;
                                      puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_b4,DAT_0015e434/*=readline*/);
                                      local_58 = puVar8;
                                      if (puVar8 == (undefined *)0x0) break;
                                      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),
                                                           &PyMethod_Type);
                                      if ((iVar3 == 0) ||
                                         (iVar3 = *(int *)(puVar8 + 0xc), iVar3 == 0)) {
                                        iVar3 = 0;
                                        local_50 = (undefined *)FUN_0004adcc(puVar8);
                                      }
                                      else {
                                        puVar16 = *(undefined **)(puVar8 + 8);
                                        FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                        FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                        puVar8 = local_58;
                                        local_58 = puVar16;
                                        FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                        local_50 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_58,iVar3);
                                      }
                                      FUN_00027104/*=Py_XDECREF*/(iVar3);
                                      if (local_50 == (undefined *)0x0) {
                                        uVar21 = 0xfd3a;
                                        goto LAB_00058bec;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_58);
                                      puVar8 = local_50;
                                      local_58 = (undefined *)0x0;
                                      local_70 = local_50;
                                      FUN_00027104/*=Py_XDECREF*/(puVar9);
                                      local_50 = (undefined *)0x0;
                                      iVar3 = FUN_0002785c(puVar8,DAT_0015cd2c,2);
                                      puVar9 = puVar8;
                                      if (iVar3 < 0) {
                                        uVar21 = 0xfd47;
                                        goto LAB_00058c04;
                                      }
                                      if (iVar3 != 0) {
LAB_0005e3cc:
                                        FUN_00027104/*=Py_XDECREF*/(local_40);
                                        local_40 = 0;
                                        FUN_00027104/*=Py_XDECREF*/(local_3c);
                                        local_3c = 0;
                                        FUN_00027104/*=Py_XDECREF*/(local_38);
                                        local_38 = 0;
                                        local_38 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar13,DAT_0015d1cc,0);
                                        FUN_00026bb0/*=Py_DECREF*/(iVar13);
                                        if (local_38 != 0) {
                                          FUN_00026bb0/*=Py_DECREF*/(local_38);
                                          local_38 = 0;
                                          goto LAB_00058e04;
                                        }
                                        pdVar17 = (dword *)0xff1e;
                                        iVar3 = 0;
                                        goto LAB_000578cc;
                                      }
                                      puVar16 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar8,DAT_0015e438/*=startswith*/);
                                      local_58 = puVar16;
                                      if (puVar16 == (undefined *)0x0) {
                                        uVar21 = 0xfd4d;
LAB_00058c04:
                                        puVar8 = (undefined *)0x0;
                                        uVar14 = 0x704;
                                        goto LAB_000577b8;
                                      }
                                      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar16 + 4),
                                                           &PyMethod_Type);
                                      if ((iVar3 == 0) ||
                                         (iVar3 = *(int *)(puVar16 + 0xc), iVar3 == 0)) {
                                        iVar3 = 0;
                                        local_50 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar16,DAT_0015e43c/*=G0*/);
                                      }
                                      else {
                                        puVar7 = *(undefined **)(puVar16 + 8);
                                        FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                        FUN_00027a8c/*=Py_INCREF*/(puVar7);
                                        puVar16 = local_58;
                                        local_58 = puVar7;
                                        FUN_00026bb0/*=Py_DECREF*/(puVar16);
                                        local_50 = (undefined *)
                                                   FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_58,iVar3,DAT_0015e43c/*=G0*/);
                                      }
                                      FUN_00027104/*=Py_XDECREF*/(iVar3);
                                      if (local_50 == (undefined *)0x0) {
                                        uVar21 = 0xfd5b;
                                        goto LAB_00058c04;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_58);
                                      local_58 = (undefined *)0x0;
                                      iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_50);
                                      if (iVar3 < 0) {
                                        uVar21 = 0xfd5e;
                                        goto LAB_00058c04;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_50);
                                      local_50 = (undefined *)0x0;
                                      if (iVar3 != 0) goto LAB_0005e3cc;
                                      puVar16 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar8,DAT_0015e438/*=startswith*/);
                                      local_58 = puVar16;
                                      if (puVar16 == (undefined *)0x0) {
                                        uVar21 = 0xfd65;
                                        goto LAB_00058c04;
                                      }
                                      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar16 + 4),
                                                           &PyMethod_Type);
                                      if ((iVar3 == 0) ||
                                         (iVar3 = *(int *)(puVar16 + 0xc), iVar3 == 0)) {
                                        iVar3 = 0;
                                        local_50 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar16,DAT_0015e440/*=G1*/);
                                      }
                                      else {
                                        puVar7 = *(undefined **)(puVar16 + 8);
                                        FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                        FUN_00027a8c/*=Py_INCREF*/(puVar7);
                                        puVar16 = local_58;
                                        local_58 = puVar7;
                                        FUN_00026bb0/*=Py_DECREF*/(puVar16);
                                        local_50 = (undefined *)
                                                   FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_58,iVar3,DAT_0015e440/*=G1*/);
                                      }
                                      FUN_00027104/*=Py_XDECREF*/(iVar3);
                                      if (local_50 == (undefined *)0x0) {
                                        uVar21 = 0xfd73;
                                        goto LAB_00058c04;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_58);
                                      local_58 = (undefined *)0x0;
                                      iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_50);
                                      if (iVar3 < 0) {
                                        uVar21 = 0xfd76;
                                        goto LAB_00058c04;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_50);
                                      local_50 = (undefined *)0x0;
                                      if (iVar3 != 0) goto LAB_0005e3cc;
                                      puVar16 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar8,DAT_0015e444/*=strip*/);
                                      local_58 = puVar16;
                                      if (puVar16 == (undefined *)0x0) {
                                        uVar21 = 0xfd95;
LAB_00058c5c:
                                        puVar8 = (undefined *)0x0;
                                        uVar14 = 0x706;
                                        goto LAB_000577b8;
                                      }
                                      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar16 + 4),
                                                           &PyMethod_Type);
                                      if ((iVar3 == 0) ||
                                         (iVar3 = *(int *)(puVar16 + 0xc), iVar3 == 0)) {
                                        iVar3 = 0;
                                        local_50 = (undefined *)FUN_0004adcc(puVar16);
                                      }
                                      else {
                                        puVar7 = *(undefined **)(puVar16 + 8);
                                        FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                        FUN_00027a8c/*=Py_INCREF*/(puVar7);
                                        puVar16 = local_58;
                                        local_58 = puVar7;
                                        FUN_00026bb0/*=Py_DECREF*/(puVar16);
                                        local_50 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_58,iVar3);
                                      }
                                      FUN_00027104/*=Py_XDECREF*/(iVar3);
                                      if (local_50 == (undefined *)0x0) {
                                        uVar21 = 0xfda3;
                                        goto LAB_00058c5c;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_58);
                                      puVar9 = local_50;
                                      local_58 = (undefined *)0x0;
                                      FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                      local_50 = (undefined *)0x0;
                                      puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e438/*=startswith*/);
                                      if (puVar8 == (undefined *)0x0) {
                                        uVar21 = 0xfdb0;
LAB_00058c74:
                                        uVar14 = 0x707;
                                        goto LAB_000577b8;
                                      }
                                      local_54 = (undefined *)0x0;
                                      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),
                                                           &PyMethod_Type);
                                      if ((iVar3 != 0) &&
                                         (local_54 = *(undefined **)(puVar8 + 0xc),
                                         local_54 != (undefined *)0x0)) {
                                        puVar16 = *(undefined **)(puVar8 + 8);
                                        FUN_00027a8c/*=Py_INCREF*/();
                                        FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                        FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                        puVar8 = puVar16;
                                      }
                                      if (local_54 == (undefined *)0x0) {
                                        local_58 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e448/*=; MINX =*/);
                                      }
                                      else {
                                        local_58 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar8);
                                      }
                                      FUN_00027104/*=Py_XDECREF*/(local_54);
                                      local_54 = (undefined *)0x0;
                                      if (local_58 == (undefined *)0x0) {
                                        uVar21 = 0xfdbe;
                                        goto LAB_00058c74;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                      iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_58);
                                      if (iVar3 < 0) {
                                        uVar21 = 0xfdc1;
                                        uVar14 = 0x707;
                                        goto LAB_00058c8c;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_58);
                                      local_58 = (undefined *)0x0;
                                      if (iVar3 != 0) {
                                        puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e44c/*=removeprefix*/);
                                        local_54 = puVar8;
                                        if (puVar8 == (undefined *)0x0) {
                                          uVar21 = 0xfdc4;
                                          puVar8 = (undefined *)0x0;
                                        }
                                        else {
                                          iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),
                                                               &PyMethod_Type);
                                          if ((iVar3 == 0) ||
                                             (iVar3 = *(int *)(puVar8 + 0xc), iVar3 == 0)) {
                                            iVar3 = 0;
                                            puVar8 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e448/*=; MINX =*/);
                                          }
                                          else {
                                            puVar16 = *(undefined **)(puVar8 + 8);
                                            FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                            FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                            puVar8 = local_54;
                                            local_54 = puVar16;
                                            FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                            puVar8 = (undefined *)
                                                     FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_54,iVar3,DAT_0015e448/*=; MINX =*/);
                                          }
                                          FUN_00027104/*=Py_XDECREF*/(iVar3);
                                          if (puVar8 == (undefined *)0x0) {
                                            uVar21 = 0xfdd2;
                                          }
                                          else {
                                            FUN_00026bb0/*=Py_DECREF*/(local_54);
                                            local_54 = (undefined *)0x0;
                                            local_54 = (undefined *)
                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar8,DAT_0015e444/*=strip*/);
                                            if (local_54 == (undefined *)0x0) {
                                              uVar21 = 0xfdd5;
                                            }
                                            else {
                                              FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                              puVar8 = local_54;
                                              iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_54 + 4),
                                                                   &PyMethod_Type);
                                              if ((iVar3 == 0) ||
                                                 (iVar3 = *(int *)(puVar8 + 0xc), iVar3 == 0)) {
                                                iVar3 = 0;
                                                local_58 = (undefined *)FUN_0004adcc(puVar8);
                                              }
                                              else {
                                                puVar16 = *(undefined **)(puVar8 + 8);
                                                FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                                FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                                puVar8 = local_54;
                                                local_54 = puVar16;
                                                FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                local_58 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_54,iVar3)
                                                ;
                                              }
                                              FUN_00027104/*=Py_XDECREF*/(iVar3);
                                              if (local_58 == (undefined *)0x0) {
                                                uVar21 = 0xfde4;
                                                puVar8 = (undefined *)0x0;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                puVar8 = local_58;
                                                local_54 = (undefined *)0x0;
                                                iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_58 + 4),
                                                                     &PyFloat_Type);
                                                if (iVar3 == 0) {
                                                  local_54 = (undefined *)PyNumber_Float(puVar8);
                                                }
                                                else {
                                                  FUN_00027a8c/*=Py_INCREF*/();
                                                  local_54 = local_58;
                                                }
                                                if (local_54 != (undefined *)0x0) {
                                                  FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                  local_58 = (undefined *)0x0;
                                                  local_50 = local_54;
                                                  puVar8 = local_50;
                                                  goto LAB_00058160;
                                                }
                                                uVar21 = 64999;
                                                puVar8 = (undefined *)0x0;
                                                local_54 = (undefined *)0x0;
                                              }
                                            }
                                          }
                                        }
                                        goto LAB_00058c74;
                                      }
                                      puVar8 = (undefined *)FUN_0002d7f8(puVar12,0,0);
                                      if (puVar8 == (undefined *)0x0) {
                                        uVar21 = 0xfded;
                                        puVar8 = (undefined *)0x0;
                                        local_54 = (undefined *)0x0;
                                        goto LAB_00058c74;
                                      }
LAB_00058160:
                                      local_50 = puVar8;
                                      local_54 = (undefined *)0x0;
                                      puVar8 = (undefined *)0x0;
                                      iVar3 = FUN_0002d850(puVar12,0,local_50,1,0);
                                      if (iVar3 < 0) {
                                        uVar21 = 0xfdf2;
                                        goto LAB_00058c74;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_50);
                                      local_50 = (undefined *)0x0;
                                      puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e438/*=startswith*/);
                                      local_58 = puVar8;
                                      if (puVar8 == (undefined *)0x0) {
                                        uVar21 = 0xfdfc;
                                        puVar8 = (undefined *)0x0;
LAB_00058cd0:
                                        uVar14 = 0x708;
                                        goto LAB_000577b8;
                                      }
                                      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),
                                                           &PyMethod_Type);
                                      if ((iVar3 == 0) ||
                                         (iVar3 = *(int *)(puVar8 + 0xc), iVar3 == 0)) {
                                        iVar3 = 0;
                                        local_54 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e450/*=; MINY =*/);
                                      }
                                      else {
                                        puVar16 = *(undefined **)(puVar8 + 8);
                                        FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                        FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                        puVar8 = local_58;
                                        local_58 = puVar16;
                                        FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                        local_54 = (undefined *)
                                                   FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_58,iVar3,DAT_0015e450/*=; MINY =*/);
                                      }
                                      FUN_00027104/*=Py_XDECREF*/(iVar3);
                                      if (local_54 == (undefined *)0x0) {
                                        uVar21 = 0xfe0a;
                                        puVar8 = (undefined *)0x0;
                                        goto LAB_00058cd0;
                                      }
                                      puVar8 = (undefined *)0x0;
                                      FUN_00026bb0/*=Py_DECREF*/(local_58);
                                      local_58 = (undefined *)0x0;
                                      iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_54);
                                      if (iVar3 < 0) {
                                        uVar21 = 0xfe0d;
                                        goto LAB_00058cd0;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_54);
                                      local_54 = (undefined *)0x0;
                                      if (iVar3 != 0) {
                                        puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e44c/*=removeprefix*/);
                                        if (puVar8 == (undefined *)0x0) {
                                          uVar21 = 0xfe10;
                                        }
                                        else {
                                          iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),
                                                               &PyMethod_Type);
                                          if ((iVar3 == 0) ||
                                             (iVar3 = *(int *)(puVar8 + 0xc), iVar3 == 0)) {
                                            iVar3 = 0;
                                            local_58 = (undefined *)
                                                       FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e450/*=; MINY =*/);
                                          }
                                          else {
                                            puVar16 = *(undefined **)(puVar8 + 8);
                                            FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                            FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                            FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                            local_58 = (undefined *)
                                                       FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar16,iVar3,DAT_0015e450/*=; MINY =*/);
                                            puVar8 = puVar16;
                                          }
                                          FUN_00027104/*=Py_XDECREF*/(iVar3);
                                          if (local_58 == (undefined *)0x0) {
                                            uVar21 = 0xfe1e;
                                          }
                                          else {
                                            FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                            puVar8 = (undefined *)
                                                     FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_58,DAT_0015e444/*=strip*/);
                                            if (puVar8 == (undefined *)0x0) {
                                              uVar21 = 0xfe21;
                                            }
                                            else {
                                              FUN_00026bb0/*=Py_DECREF*/(local_58);
                                              local_58 = (undefined *)0x0;
                                              iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),
                                                                   &PyMethod_Type);
                                              if ((iVar3 != 0) &&
                                                 (local_58 = *(undefined **)(puVar8 + 0xc),
                                                 local_58 != (undefined *)0x0)) {
                                                puVar16 = *(undefined **)(puVar8 + 8);
                                                FUN_00027a8c/*=Py_INCREF*/();
                                                FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                                FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                puVar8 = puVar16;
                                              }
                                              if (local_58 == (undefined *)0x0) {
                                                local_54 = (undefined *)FUN_0004adcc(puVar8);
                                              }
                                              else {
                                                local_54 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/();
                                              }
                                              FUN_00027104/*=Py_XDECREF*/(local_58);
                                              local_58 = (undefined *)0x0;
                                              if (local_54 == (undefined *)0x0) {
                                                uVar21 = 0xfe30;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                puVar8 = local_54;
                                                iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_54 + 4),
                                                                     &PyFloat_Type);
                                                if (iVar3 == 0) {
                                                  puVar8 = (undefined *)PyNumber_Float(puVar8);
                                                }
                                                else {
                                                  FUN_00027a8c/*=Py_INCREF*/();
                                                  puVar8 = local_54;
                                                }
                                                if (puVar8 != (undefined *)0x0) {
                                                  FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                  local_54 = (undefined *)0x0;
                                                  goto LAB_000583d0;
                                                }
                                                uVar21 = 0xfe33;
                                                puVar8 = (undefined *)0x0;
                                              }
                                            }
                                          }
                                        }
                                        goto LAB_00058cd0;
                                      }
                                      puVar8 = (undefined *)FUN_0002d7f8(puVar12,1,0);
                                      if (puVar8 == (undefined *)0x0) {
                                        uVar21 = 0xfe39;
                                        puVar8 = (undefined *)0x0;
                                        goto LAB_00058cd0;
                                      }
LAB_000583d0:
                                      local_50 = puVar8;
                                      iVar3 = FUN_0002d850(puVar12,1,puVar8,1,0);
                                      if (iVar3 < 0) {
                                        uVar21 = 0xfe3e;
                                        uVar14 = 0x708;
                                        goto LAB_00058c8c;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_50);
                                      local_50 = (undefined *)0x0;
                                      puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e438/*=startswith*/);
                                      local_54 = puVar8;
                                      if (puVar8 == (undefined *)0x0) {
                                        uVar21 = 0xfe48;
                                        puVar8 = (undefined *)0x0;
LAB_00058d20:
                                        uVar14 = 0x709;
                                        goto LAB_000577b8;
                                      }
                                      local_58 = (undefined *)0x0;
                                      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),
                                                           &PyMethod_Type);
                                      if ((iVar3 != 0) &&
                                         (local_58 = *(undefined **)(puVar8 + 0xc),
                                         local_58 != (undefined *)0x0)) {
                                        puVar16 = *(undefined **)(puVar8 + 8);
                                        FUN_00027a8c/*=Py_INCREF*/();
                                        FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                        puVar8 = local_54;
                                        local_54 = puVar16;
                                        FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                      }
                                      if (local_58 == (undefined *)0x0) {
                                        puVar8 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_54,DAT_0015e454/*=; MAXX =*/);
                                      }
                                      else {
                                        puVar8 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
                                      }
                                      FUN_00027104/*=Py_XDECREF*/(local_58);
                                      local_58 = (undefined *)0x0;
                                      if (puVar8 == (undefined *)0x0) {
                                        uVar21 = 0xfe56;
                                        goto LAB_00058d20;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_54);
                                      local_54 = (undefined *)0x0;
                                      iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar8);
                                      if (iVar3 < 0) {
                                        uVar21 = 0xfe59;
                                        goto LAB_00058d20;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                      if (iVar3 != 0) {
                                        puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e44c/*=removeprefix*/);
                                        local_58 = puVar8;
                                        if (puVar8 == (undefined *)0x0) {
                                          uVar21 = 0xfe5c;
                                          puVar8 = (undefined *)0x0;
                                        }
                                        else {
                                          iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),
                                                               &PyMethod_Type);
                                          if ((iVar3 == 0) ||
                                             (iVar3 = *(int *)(puVar8 + 0xc), iVar3 == 0)) {
                                            iVar3 = 0;
                                            local_54 = (undefined *)
                                                       FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e454/*=; MAXX =*/);
                                          }
                                          else {
                                            puVar16 = *(undefined **)(puVar8 + 8);
                                            FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                            FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                            puVar8 = local_58;
                                            local_58 = puVar16;
                                            FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                            local_54 = (undefined *)
                                                       FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_58,iVar3,DAT_0015e454/*=; MAXX =*/);
                                          }
                                          FUN_00027104/*=Py_XDECREF*/(iVar3);
                                          if (local_54 == (undefined *)0x0) {
                                            uVar21 = 0xfe6a;
                                            puVar8 = (undefined *)0x0;
                                          }
                                          else {
                                            FUN_00026bb0/*=Py_DECREF*/(local_58);
                                            local_58 = (undefined *)0x0;
                                            local_58 = (undefined *)
                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,DAT_0015e444/*=strip*/);
                                            if (local_58 == (undefined *)0x0) {
                                              uVar21 = 0xfe6d;
                                              puVar8 = (undefined *)0x0;
                                            }
                                            else {
                                              FUN_00026bb0/*=Py_DECREF*/(local_54);
                                              puVar8 = local_58;
                                              local_54 = (undefined *)0x0;
                                              iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_58 + 4),
                                                                   &PyMethod_Type);
                                              if ((iVar3 != 0) &&
                                                 (local_54 = *(undefined **)(puVar8 + 0xc),
                                                 local_54 != (undefined *)0x0)) {
                                                puVar16 = *(undefined **)(puVar8 + 8);
                                                FUN_00027a8c/*=Py_INCREF*/();
                                                FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                                puVar8 = local_58;
                                                local_58 = puVar16;
                                                FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                              }
                                              if (local_54 == (undefined *)0x0) {
                                                puVar8 = (undefined *)FUN_0004adcc(local_58);
                                              }
                                              else {
                                                puVar8 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/();
                                              }
                                              FUN_00027104/*=Py_XDECREF*/(local_54);
                                              local_54 = (undefined *)0x0;
                                              if (puVar8 == (undefined *)0x0) {
                                                uVar21 = 0xfe7c;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                local_58 = (undefined *)0x0;
                                                iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),
                                                                     &PyFloat_Type);
                                                if (iVar3 == 0) {
                                                  local_58 = (undefined *)PyNumber_Float(puVar8);
                                                }
                                                else {
                                                  local_58 = (undefined *)FUN_00027a8c/*=Py_INCREF*/();
                                                }
                                                if (local_58 != (undefined *)0x0) {
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                  local_50 = local_58;
                                                  puVar8 = local_50;
                                                  goto LAB_0005866c;
                                                }
                                                uVar21 = 0xfe7f;
                                                local_58 = (undefined *)0x0;
                                              }
                                            }
                                          }
                                        }
                                        goto LAB_00058d20;
                                      }
                                      puVar8 = (undefined *)FUN_0002d7f8(puVar11,0,0);
                                      if (puVar8 == (undefined *)0x0) {
                                        uVar21 = 0xfe85;
                                        puVar8 = (undefined *)0x0;
                                        local_58 = (undefined *)0x0;
                                        goto LAB_00058d20;
                                      }
LAB_0005866c:
                                      local_50 = puVar8;
                                      local_58 = (undefined *)0x0;
                                      iVar3 = FUN_0002d850(puVar11,0,local_50,1,0);
                                      if (iVar3 < 0) {
                                        uVar21 = 0xfe8a;
                                        uVar14 = 0x709;
LAB_00058c8c:
                                        puVar8 = (undefined *)0x0;
                                        goto LAB_000577b8;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_50);
                                      local_50 = (undefined *)0x0;
                                      puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e438/*=startswith*/);
                                      if (puVar8 == (undefined *)0x0) {
                                        uVar21 = 0xfe94;
LAB_00058d78:
                                        uVar14 = 0x70a;
                                        goto LAB_000577b8;
                                      }
                                      local_54 = (undefined *)0x0;
                                      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),
                                                           &PyMethod_Type);
                                      if ((iVar3 != 0) &&
                                         (local_54 = *(undefined **)(puVar8 + 0xc),
                                         local_54 != (undefined *)0x0)) {
                                        puVar16 = *(undefined **)(puVar8 + 8);
                                        FUN_00027a8c/*=Py_INCREF*/();
                                        FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                        FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                        puVar8 = puVar16;
                                      }
                                      if (local_54 == (undefined *)0x0) {
                                        local_58 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e458/*=; MAXY =*/);
                                      }
                                      else {
                                        local_58 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar8);
                                      }
                                      FUN_00027104/*=Py_XDECREF*/(local_54);
                                      local_54 = (undefined *)0x0;
                                      if (local_58 == (undefined *)0x0) {
                                        uVar21 = 0xfea2;
                                        goto LAB_00058d78;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                      iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_58);
                                      if (iVar3 < 0) {
                                        uVar21 = 0xfea5;
                                        uVar14 = 0x70a;
                                        goto LAB_00058c8c;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_58);
                                      local_58 = (undefined *)0x0;
                                      if (iVar3 != 0) {
                                        puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar9,DAT_0015e44c/*=removeprefix*/);
                                        local_54 = puVar8;
                                        if (puVar8 == (undefined *)0x0) {
                                          uVar21 = 0xfea8;
                                          puVar8 = (undefined *)0x0;
                                        }
                                        else {
                                          iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),
                                                               &PyMethod_Type);
                                          if ((iVar3 == 0) ||
                                             (iVar3 = *(int *)(puVar8 + 0xc), iVar3 == 0)) {
                                            iVar3 = 0;
                                            puVar8 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e458/*=; MAXY =*/);
                                          }
                                          else {
                                            puVar16 = *(undefined **)(puVar8 + 8);
                                            FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                            FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                            puVar8 = local_54;
                                            local_54 = puVar16;
                                            FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                            puVar8 = (undefined *)
                                                     FUN_00030164/*=__Pyx_PyObject_Call2Args*/(local_54,iVar3,DAT_0015e458/*=; MAXY =*/);
                                          }
                                          FUN_00027104/*=Py_XDECREF*/(iVar3);
                                          if (puVar8 == (undefined *)0x0) {
                                            uVar21 = 0xfeb6;
                                          }
                                          else {
                                            FUN_00026bb0/*=Py_DECREF*/(local_54);
                                            local_54 = (undefined *)0x0;
                                            local_54 = (undefined *)
                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar8,DAT_0015e444/*=strip*/);
                                            if (local_54 == (undefined *)0x0) {
                                              uVar21 = 0xfeb9;
                                            }
                                            else {
                                              FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                              puVar8 = local_54;
                                              iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_54 + 4),
                                                                   &PyMethod_Type);
                                              if ((iVar3 == 0) ||
                                                 (iVar3 = *(int *)(puVar8 + 0xc), iVar3 == 0)) {
                                                iVar3 = 0;
                                                local_58 = (undefined *)FUN_0004adcc(puVar8);
                                              }
                                              else {
                                                puVar16 = *(undefined **)(puVar8 + 8);
                                                FUN_00027a8c/*=Py_INCREF*/(iVar3);
                                                FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                                puVar8 = local_54;
                                                local_54 = puVar16;
                                                FUN_00026bb0/*=Py_DECREF*/(puVar8);
                                                local_58 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_54,iVar3)
                                                ;
                                              }
                                              FUN_00027104/*=Py_XDECREF*/(iVar3);
                                              if (local_58 == (undefined *)0x0) {
                                                uVar21 = 0xfec8;
                                                puVar8 = (undefined *)0x0;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                puVar8 = local_58;
                                                local_54 = (undefined *)0x0;
                                                iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_58 + 4),
                                                                     &PyFloat_Type);
                                                if (iVar3 == 0) {
                                                  local_54 = (undefined *)PyNumber_Float(puVar8);
                                                }
                                                else {
                                                  FUN_00027a8c/*=Py_INCREF*/();
                                                  local_54 = local_58;
                                                }
                                                if (local_54 != (undefined *)0x0) {
                                                  FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                  local_58 = (undefined *)0x0;
                                                  local_50 = local_54;
                                                  puVar8 = local_50;
                                                  goto LAB_0005890c;
                                                }
                                                uVar21 = 0xfecb;
                                                puVar8 = (undefined *)0x0;
                                                local_54 = (undefined *)0x0;
                                              }
                                            }
                                          }
                                        }
                                        goto LAB_00058d78;
                                      }
                                      puVar8 = (undefined *)FUN_0002d7f8(puVar11,1,0);
                                      if (puVar8 == (undefined *)0x0) {
                                        uVar21 = 0xfed1;
                                        puVar8 = (undefined *)0x0;
                                        local_54 = (undefined *)0x0;
                                        goto LAB_00058d78;
                                      }
LAB_0005890c:
                                      local_50 = puVar8;
                                      local_54 = (undefined *)0x0;
                                      puVar8 = (undefined *)0x0;
                                      iVar3 = FUN_0002d850(puVar11,1,local_50,1,0);
                                      if (iVar3 < 0) {
                                        uVar21 = 0xfed6;
                                        goto LAB_00058d78;
                                      }
                                      FUN_00026bb0/*=Py_DECREF*/(local_50);
                                    }
                                    uVar21 = 0xfd2c;
LAB_00058bec:
                                    puVar8 = (undefined *)0x0;
                                    uVar14 = 0x703;
                                  }
                                }
LAB_000577b8:
                                FUN_00027104/*=Py_XDECREF*/(puVar8);
                                FUN_00027104/*=Py_XDECREF*/(local_58);
                                local_58 = (undefined *)0x0;
                                FUN_00027104/*=Py_XDECREF*/(local_54);
                                local_54 = (undefined *)0x0;
                                FUN_00027104/*=Py_XDECREF*/(0);
                                FUN_00027104/*=Py_XDECREF*/(local_50);
                                local_50 = (undefined *)0x0;
                                FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.get_regional_cal_data"
                                             ,uVar21,uVar14,"klippy/extras/prtouch_v3_wrapper.py");
                                iVar3 = FUN_00027aa8(iVar5,&local_50,&local_54,&local_58);
                                local_70 = puVar9;
                                if (iVar3 < 0) {
                                  pdVar17 = (dword *)0xfeef;
                                }
                                else {
                                  iVar3 = PyTuple_Pack(3,local_50,local_54,local_58);
                                  if (iVar3 == 0) {
                                    pdVar17 = (dword *)0xfef3;
                                  }
                                  else {
                                    iVar6 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar13,iVar3,0);
                                    FUN_00026bb0/*=Py_DECREF*/(iVar13);
                                    FUN_00026bb0/*=Py_DECREF*/(iVar3);
                                    if (iVar6 == 0) {
                                      pdVar17 = (dword *)0xfef8;
                                    }
                                    else {
                                      iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(iVar6);
                                      FUN_00026bb0/*=Py_DECREF*/(iVar6);
                                      if (iVar3 < 0) {
                                        pdVar17 = (dword *)0xfefc;
                                      }
                                      else {
                                        if (iVar3 != 0) {
                                          FUN_00027104/*=Py_XDECREF*/(local_50);
                                          local_50 = (undefined *)0x0;
                                          FUN_00027104/*=Py_XDECREF*/(local_54);
                                          local_54 = (undefined *)0x0;
                                          FUN_00027104/*=Py_XDECREF*/(local_58);
                                          local_58 = (undefined *)0x0;
                                          FUN_0002a784(*(undefined4 *)(iVar5 + 0x50),local_40,
                                                       local_3c,local_38);
LAB_00058e04:
                                          FUN_00027104/*=Py_XDECREF*/(local_4c);
                                          local_4c = 0;
                                          FUN_00027104/*=Py_XDECREF*/(local_48);
                                          local_48 = 0;
                                          FUN_00027104/*=Py_XDECREF*/(local_44);
                                          local_44 = 0;
                                          if (*(int *)(iVar10 + 0x10) == 0) {
                                            FUN_00026728(&DAT_00141cf8);
                                            pdVar17 = (dword *)0xffa7;
                                            uVar21 = 0x712;
                                            local_a8 = (undefined *)0x0;
                                            local_94 = (undefined *)0x0;
                                            local_90 = (undefined *)0x0;
                                            local_80 = (undefined *)0x0;
                                            local_78 = (undefined *)0x0;
                                            local_74 = (undefined *)0x0;
                                            local_6c = (undefined *)0x0;
                                            puVar11 = (undefined *)0x0;
                                            puVar9 = (undefined *)0x0;
                                            puVar8 = (undefined *)0x0;
                                            puVar16 = (undefined *)0x0;
                                            puVar12 = (undefined *)0x0;
                                            puVar7 = (undefined *)0x0;
                                            local_b0 = (code *)(undefined *)0x0;
                                            local_ac = (undefined *)0x0;
                                            local_a4 = (undefined *)0x0;
                                            local_a0 = (undefined *)0x0;
                                            local_9c = (undefined *)0x0;
                                            local_98 = (undefined *)0x0;
                                            local_88 = (undefined *)0x0;
                                            local_68 = (undefined *)0x0;
                                          }
                                          else {
                                            local_50 = (undefined *)
                                                       FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar10 + 0x10),
                                                                    DAT_0015dcdc/*=bed_mesh*/);
                                            if (local_50 == (undefined *)0x0) {
                                              pdVar17 = (dword *)0xffa8;
                                              uVar21 = 0x712;
                                              puVar11 = (undefined *)0x0;
                                              puVar9 = (undefined *)0x0;
                                              puVar8 = (undefined *)0x0;
                                              puVar16 = (undefined *)0x0;
                                              puVar12 = (undefined *)0x0;
                                              puVar7 = (undefined *)0x0;
                                              local_b0 = (code *)0x0;
                                              local_ac = (undefined *)0x0;
                                              local_a8 = (undefined *)0x0;
                                              local_a4 = (undefined *)0x0;
                                              local_a0 = (undefined *)0x0;
                                              local_9c = (undefined *)0x0;
                                              local_98 = (undefined *)0x0;
                                              local_94 = (undefined *)0x0;
                                              local_90 = (undefined *)0x0;
                                              local_88 = (undefined *)0x0;
                                              local_80 = (undefined *)0x0;
                                              local_78 = (undefined *)0x0;
                                              local_74 = (undefined *)0x0;
                                              local_6c = (undefined *)0x0;
                                              local_68 = (undefined *)0x0;
                                            }
                                            else {
                                              local_54 = (undefined *)
                                                         FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_50,DAT_0015e428/*=bmc*/);
                                              if (local_54 == (undefined *)0x0) {
                                                pdVar17 = (dword *)0xffaa;
                                                uVar21 = 0x712;
                                                puVar11 = (undefined *)0x0;
                                                puVar9 = (undefined *)0x0;
                                                puVar8 = (undefined *)0x0;
                                                puVar16 = (undefined *)0x0;
                                                puVar12 = (undefined *)0x0;
                                                puVar7 = (undefined *)0x0;
                                                local_b0 = (code *)0x0;
                                                local_ac = (undefined *)0x0;
                                                local_a8 = (undefined *)0x0;
                                                local_a4 = (undefined *)0x0;
                                                local_a0 = (undefined *)0x0;
                                                local_9c = (undefined *)0x0;
                                                local_98 = (undefined *)0x0;
                                                local_94 = (undefined *)0x0;
                                                local_90 = (undefined *)0x0;
                                                local_88 = (undefined *)0x0;
                                                local_80 = (undefined *)0x0;
                                                local_78 = (undefined *)0x0;
                                                local_74 = (undefined *)0x0;
                                                local_6c = (undefined *)0x0;
                                                local_68 = (undefined *)0x0;
                                              }
                                              else {
                                                FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                local_50 = (undefined *)0x0;
                                                local_50 = (undefined *)
                                                           FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,DAT_0015e42c/*=mesh_min*/);
                                                if (local_50 == (undefined *)0x0) {
                                                  pdVar17 = (dword *)0xffad;
                                                  uVar21 = 0x712;
                                                  puVar11 = (undefined *)0x0;
                                                  puVar9 = (undefined *)0x0;
                                                  puVar8 = (undefined *)0x0;
                                                  puVar16 = (undefined *)0x0;
                                                  puVar12 = (undefined *)0x0;
                                                  puVar7 = (undefined *)0x0;
                                                  local_b0 = (code *)0x0;
                                                  local_ac = (undefined *)0x0;
                                                  local_a8 = (undefined *)0x0;
                                                  local_a4 = (undefined *)0x0;
                                                  local_a0 = (undefined *)0x0;
                                                  local_9c = (undefined *)0x0;
                                                  local_98 = (undefined *)0x0;
                                                  local_94 = (undefined *)0x0;
                                                  local_90 = (undefined *)0x0;
                                                  local_88 = (undefined *)0x0;
                                                  local_80 = (undefined *)0x0;
                                                  local_78 = (undefined *)0x0;
                                                  local_74 = (undefined *)0x0;
                                                  local_6c = (undefined *)0x0;
                                                  local_68 = (undefined *)0x0;
                                                }
                                                else {
                                                  FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                  local_54 = (undefined *)0x0;
                                                  puVar11 = (undefined *)PySequence_List(local_50);
                                                  if (puVar11 == (undefined *)0x0) {
                                                    pdVar17 = (dword *)0xffb0;
                                                    uVar21 = 0x712;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    local_78 = (undefined *)0x0;
                                                    local_74 = (undefined *)0x0;
                                                    local_6c = (undefined *)0x0;
                                                    local_54 = (undefined *)0x0;
                                                    puVar9 = puVar11;
                                                    puVar8 = puVar11;
                                                    puVar16 = puVar11;
                                                    puVar12 = puVar11;
                                                    puVar7 = puVar11;
                                                    local_b0 = (code *)puVar11;
                                                    local_ac = puVar11;
                                                    local_a4 = puVar11;
                                                    local_9c = puVar11;
                                                    local_98 = puVar11;
                                                    local_68 = puVar11;
                                                  }
                                                  else {
                                                    local_54 = puVar11;
                                                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                    puVar12 = local_54;
                                                    local_50 = (undefined *)0x0;
                                                    local_68 = local_54;
                                                    local_54 = (undefined *)0x0;
                                                    if (*(int *)(iVar10 + 0x10) == 0) {
                                                      FUN_00026728(&DAT_00141cf8);
                                                      pdVar17 = (dword *)0xffbd;
                                                      uVar21 = 0x713;
                                                      local_a8 = (undefined *)0x0;
                                                      local_94 = (undefined *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      local_74 = (undefined *)0x0;
                                                      local_6c = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_b0 = (code *)(undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a4 = (undefined *)0x0;
                                                      local_a0 = (undefined *)0x0;
                                                      local_9c = (undefined *)0x0;
                                                      local_98 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      local_54 = (undefined *)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar10 + 0x10
                                                                                      ),DAT_0015dcdc/*=bed_mesh*/
                                                                             );
                                                      if (local_54 == (undefined *)0x0) {
                                                        pdVar17 = (dword *)0xffbe;
                                                        uVar21 = 0x713;
                                                        puVar11 = (undefined *)0x0;
                                                        local_a8 = (undefined *)0x0;
                                                        local_a0 = (undefined *)0x0;
                                                        local_94 = (undefined *)0x0;
                                                        local_90 = (undefined *)0x0;
                                                        local_88 = (undefined *)0x0;
                                                        local_80 = (undefined *)0x0;
                                                        local_78 = (undefined *)0x0;
                                                        local_74 = (undefined *)0x0;
                                                        local_6c = (undefined *)0x0;
                                                        puVar9 = (undefined *)0x0;
                                                        puVar8 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                        local_b0 = (code *)(undefined *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        local_a4 = (undefined *)0x0;
                                                        local_9c = (undefined *)0x0;
                                                        local_98 = (undefined *)0x0;
                                                      }
                                                      else {
                                                        local_50 = (undefined *)
                                                                   FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,
                                                  DAT_0015e428/*=bmc*/);
                                                  if (local_50 == (undefined *)0x0) {
                                                    pdVar17 = (dword *)0xffc0;
                                                    uVar21 = 0x713;
                                                    puVar11 = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    local_78 = (undefined *)0x0;
                                                    local_74 = (undefined *)0x0;
                                                    local_6c = (undefined *)0x0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                    local_54 = (undefined *)0x0;
                                                    local_54 = (undefined *)
                                                               FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_50,DAT_0015e430/*=mesh_max*/);
                                                    if (local_54 == (undefined *)0x0) {
                                                      pdVar17 = (dword *)0xffc3;
                                                      uVar21 = 0x713;
                                                      puVar11 = (undefined *)0x0;
                                                      local_a8 = (undefined *)0x0;
                                                      local_a0 = (undefined *)0x0;
                                                      local_94 = (undefined *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      local_74 = (undefined *)0x0;
                                                      local_6c = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_b0 = (code *)(undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a4 = (undefined *)0x0;
                                                      local_9c = (undefined *)0x0;
                                                      local_98 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                      local_50 = (undefined *)0x0;
                                                      puVar11 = (undefined *)
                                                                PySequence_List(local_54);
                                                      if (puVar11 == (undefined *)0x0) {
                                                        pdVar17 = (dword *)0xffc6;
                                                        local_a8 = (undefined *)0x0;
                                                        local_a0 = (undefined *)0x0;
                                                        local_80 = (undefined *)0x0;
                                                        local_b0 = (code *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        uVar21 = 0x713;
                                                        local_a4 = (undefined *)0x0;
                                                        local_9c = (undefined *)0x0;
                                                        local_98 = (undefined *)0x0;
                                                        local_90 = (undefined *)0x0;
                                                        local_94 = (undefined *)0x0;
                                                        local_88 = (undefined *)0x0;
                                                        local_78 = (undefined *)0x0;
                                                        local_74 = (undefined *)0x0;
                                                        local_6c = (undefined *)0x0;
                                                        local_50 = (undefined *)0x0;
                                                        puVar9 = (undefined *)0x0;
                                                        puVar8 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                      }
                                                      else {
                                                        local_50 = puVar11;
                                                        FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                        puVar11 = local_50;
                                                        local_54 = (undefined *)0x0;
                                                        local_6c = local_50;
                                                        local_50 = (undefined *)0x0;
                                                        if (local_8c == (undefined *)0x0) {
                                                          pdVar17 = (dword *)0xffd3;
                                                          uVar21 = 0x714;
                                                          FUN_00026758("min_range");
                                                          local_a8 = local_8c;
                                                          local_a0 = local_8c;
                                                          local_80 = local_8c;
                                                          local_b0 = (code *)local_8c;
                                                          local_ac = local_8c;
                                                          local_a4 = local_8c;
                                                          local_9c = local_8c;
                                                          local_98 = local_8c;
                                                          local_90 = local_8c;
                                                          local_94 = local_8c;
                                                          local_88 = local_8c;
                                                          local_78 = local_8c;
                                                          local_74 = local_8c;
                                                          puVar11 = local_8c;
                                                          puVar9 = local_8c;
                                                          puVar8 = local_8c;
                                                          puVar16 = local_8c;
                                                          puVar12 = local_8c;
                                                          puVar7 = local_8c;
                                                        }
                                                        else {
                                                          local_50 = (undefined *)
                                                                     FUN_0002d7f8(local_8c,0);
                                                          if (local_50 == (undefined *)0x0) {
                                                            pdVar17 = (dword *)0xffd4;
                                                            uVar21 = 0x714;
                                                            puVar11 = (undefined *)0x0;
                                                            local_a8 = (undefined *)0x0;
                                                            local_a0 = (undefined *)0x0;
                                                            local_94 = (undefined *)0x0;
                                                            local_90 = (undefined *)0x0;
                                                            local_88 = (undefined *)0x0;
                                                            local_80 = (undefined *)0x0;
                                                            local_78 = (undefined *)0x0;
                                                            local_74 = (undefined *)0x0;
                                                            puVar9 = (undefined *)0x0;
                                                            puVar8 = (undefined *)0x0;
                                                            puVar16 = (undefined *)0x0;
                                                            puVar12 = (undefined *)0x0;
                                                            puVar7 = (undefined *)0x0;
                                                            local_b0 = (code *)(undefined *)0x0;
                                                            local_ac = (undefined *)0x0;
                                                            local_a4 = (undefined *)0x0;
                                                            local_9c = (undefined *)0x0;
                                                            local_98 = (undefined *)0x0;
                                                          }
                                                          else {
                                                            local_54 = (undefined *)
                                                                       FUN_0002d7f8(puVar12,0);
                                                            if (local_54 == (undefined *)0x0) {
                                                              pdVar17 = (dword *)0xffd6;
                                                              uVar21 = 0x714;
                                                              puVar11 = (undefined *)0x0;
                                                              local_a8 = (undefined *)0x0;
                                                              local_a0 = (undefined *)0x0;
                                                              local_94 = (undefined *)0x0;
                                                              local_90 = (undefined *)0x0;
                                                              local_88 = (undefined *)0x0;
                                                              local_80 = (undefined *)0x0;
                                                              local_78 = (undefined *)0x0;
                                                              local_74 = (undefined *)0x0;
                                                              puVar9 = (undefined *)0x0;
                                                              puVar8 = (undefined *)0x0;
                                                              puVar16 = (undefined *)0x0;
                                                              puVar12 = (undefined *)0x0;
                                                              puVar7 = (undefined *)0x0;
                                                              local_b0 = (code *)(undefined *)0x0;
                                                              local_ac = (undefined *)0x0;
                                                              local_a4 = (undefined *)0x0;
                                                              local_9c = (undefined *)0x0;
                                                              local_98 = (undefined *)0x0;
                                                            }
                                                            else {
                                                              local_58 = (undefined *)
                                                                         PyObject_RichCompare
                                                                                   (local_50,
                                                  local_54,0);
                                                  if (local_58 == (undefined *)0x0) {
                                                    pdVar17 = (dword *)0xffd8;
                                                    uVar21 = 0x714;
                                                    puVar11 = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    local_78 = (undefined *)0x0;
                                                    local_74 = (undefined *)0x0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                    local_50 = (undefined *)0x0;
                                                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                    local_54 = (undefined *)0x0;
                                                    puVar9 = (undefined *)FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_58);
                                                    if ((int)puVar9 < 0) {
                                                      pdVar17 = (dword *)0xffdb;
                                                      local_a8 = (undefined *)0x0;
                                                      uVar21 = 0x714;
                                                      local_a0 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      local_b0 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a4 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      local_9c = (undefined *)0x0;
                                                      local_98 = (undefined *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_94 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      local_74 = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                      local_58 = (undefined *)0x0;
                                                      if (puVar9 != (undefined *)0x0)
                                                      goto LAB_00059938;
                                                      if (local_84 == (undefined *)0x0) {
                                                        pdVar17 = (dword *)0xffe2;
                                                        uVar21 = 0x714;
                                                        FUN_00026758("max_range");
                                                        local_a8 = local_84;
                                                        local_a0 = local_84;
                                                        local_80 = local_84;
                                                        local_b0 = (code *)local_84;
                                                        local_ac = local_84;
                                                        local_a4 = local_84;
                                                        local_9c = local_84;
                                                        local_98 = local_84;
                                                        local_90 = local_84;
                                                        local_94 = local_84;
                                                        local_88 = local_84;
                                                        local_78 = local_84;
                                                        local_74 = local_84;
                                                        puVar11 = local_84;
                                                        puVar9 = local_84;
                                                        puVar8 = local_84;
                                                        puVar16 = local_84;
                                                        puVar12 = local_84;
                                                        puVar7 = local_84;
                                                      }
                                                      else {
                                                        local_58 = (undefined *)
                                                                   FUN_0002d7f8(local_84,0,0);
                                                        if (local_58 == (undefined *)0x0) {
                                                          pdVar17 = (dword *)0xffe3;
                                                          uVar21 = 0x714;
                                                          puVar11 = (undefined *)0x0;
                                                          local_a8 = (undefined *)0x0;
                                                          local_a0 = (undefined *)0x0;
                                                          local_94 = (undefined *)0x0;
                                                          local_90 = (undefined *)0x0;
                                                          local_88 = (undefined *)0x0;
                                                          local_80 = (undefined *)0x0;
                                                          local_78 = (undefined *)0x0;
                                                          local_74 = (undefined *)0x0;
                                                          puVar9 = (undefined *)0x0;
                                                          puVar8 = (undefined *)0x0;
                                                          puVar16 = (undefined *)0x0;
                                                          puVar12 = (undefined *)0x0;
                                                          puVar7 = (undefined *)0x0;
                                                          local_b0 = (code *)(undefined *)0x0;
                                                          local_ac = (undefined *)0x0;
                                                          local_a4 = (undefined *)0x0;
                                                          local_9c = (undefined *)0x0;
                                                          local_98 = (undefined *)0x0;
                                                        }
                                                        else {
                                                          local_54 = (undefined *)
                                                                     FUN_0002d7f8(puVar11,0,0);
                                                          if (local_54 == (undefined *)0x0) {
                                                            pdVar17 = (dword *)0xffe5;
                                                            uVar21 = 0x714;
                                                            puVar11 = (undefined *)0x0;
                                                            local_a8 = (undefined *)0x0;
                                                            local_a0 = (undefined *)0x0;
                                                            local_94 = (undefined *)0x0;
                                                            local_90 = (undefined *)0x0;
                                                            local_88 = (undefined *)0x0;
                                                            local_80 = (undefined *)0x0;
                                                            local_78 = (undefined *)0x0;
                                                            local_74 = (undefined *)0x0;
                                                            puVar9 = (undefined *)0x0;
                                                            puVar8 = (undefined *)0x0;
                                                            puVar16 = (undefined *)0x0;
                                                            puVar12 = (undefined *)0x0;
                                                            puVar7 = (undefined *)0x0;
                                                            local_b0 = (code *)(undefined *)0x0;
                                                            local_ac = (undefined *)0x0;
                                                            local_a4 = (undefined *)0x0;
                                                            local_9c = (undefined *)0x0;
                                                            local_98 = (undefined *)0x0;
                                                          }
                                                          else {
                                                            local_50 = (undefined *)
                                                                       PyObject_RichCompare
                                                                                 (local_58,local_54,
                                                                                  4);
                                                            if (local_50 == (undefined *)0x0) {
                                                              pdVar17 = (dword *)0xffe7;
                                                              local_a8 = (undefined *)0x0;
                                                              local_a0 = (undefined *)0x0;
                                                              local_80 = (undefined *)0x0;
                                                              local_b0 = (code *)0x0;
                                                              local_ac = (undefined *)0x0;
                                                              uVar21 = 0x714;
                                                              local_a4 = (undefined *)0x0;
                                                              local_9c = (undefined *)0x0;
                                                              local_98 = (undefined *)0x0;
                                                              local_90 = (undefined *)0x0;
                                                              local_94 = (undefined *)0x0;
                                                              local_88 = (undefined *)0x0;
                                                              local_78 = (undefined *)0x0;
                                                              local_74 = (undefined *)0x0;
                                                              puVar11 = (undefined *)0x0;
                                                              puVar9 = (undefined *)0x0;
                                                              puVar8 = (undefined *)0x0;
                                                              puVar16 = (undefined *)0x0;
                                                              puVar12 = (undefined *)0x0;
                                                              puVar7 = (undefined *)0x0;
                                                            }
                                                            else {
                                                              FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                              local_58 = puVar9;
                                                              FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                              local_54 = puVar9;
                                                              puVar8 = (undefined *)
                                                                       FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_50);
                                                              if ((int)puVar8 < 0) {
                                                                pdVar17 = (dword *)0xffea;
                                                                local_a8 = (undefined *)0x0;
                                                                uVar21 = 0x714;
                                                                local_a0 = (undefined *)0x0;
                                                                local_80 = (undefined *)0x0;
                                                                local_b0 = (code *)0x0;
                                                                local_ac = (undefined *)0x0;
                                                                local_a4 = (undefined *)0x0;
                                                                puVar11 = (undefined *)0x0;
                                                                local_9c = (undefined *)0x0;
                                                                local_98 = (undefined *)0x0;
                                                                local_90 = (undefined *)0x0;
                                                                local_94 = (undefined *)0x0;
                                                                local_88 = (undefined *)0x0;
                                                                local_78 = (undefined *)0x0;
                                                                local_74 = (undefined *)0x0;
                                                                puVar9 = (undefined *)0x0;
                                                                puVar8 = (undefined *)0x0;
                                                                puVar16 = (undefined *)0x0;
                                                                puVar12 = (undefined *)0x0;
                                                                puVar7 = (undefined *)0x0;
                                                              }
                                                              else {
                                                                FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                                local_50 = (undefined *)0x0;
                                                                if (puVar8 == (undefined *)0x0) {
                                                                  local_50 = puVar9;
                                                                  local_50 = (undefined *)
                                                                             FUN_0002d7f8(local_8c,0
                                                                                          ,0);
                                                                  if (local_50 == (undefined *)0x0)
                                                                  {
                                                                    pdVar17 = (dword *)0xfff2;
                                                                    uVar21 = 0x714;
                                                                    puVar11 = (undefined *)0x0;
                                                                    local_a8 = (undefined *)0x0;
                                                                    local_a0 = (undefined *)0x0;
                                                                    local_94 = (undefined *)0x0;
                                                                    local_90 = (undefined *)0x0;
                                                                    local_88 = (undefined *)0x0;
                                                                    local_80 = (undefined *)0x0;
                                                                    local_78 = (undefined *)0x0;
                                                                    local_74 = (undefined *)0x0;
                                                                    puVar9 = (undefined *)0x0;
                                                                    puVar8 = (undefined *)0x0;
                                                                    puVar16 = (undefined *)0x0;
                                                                    puVar12 = (undefined *)0x0;
                                                                    puVar7 = (undefined *)0x0;
                                                                    local_b0 = (code *)(undefined *)
                                                                                       0x0;
                                                                    local_ac = (undefined *)0x0;
                                                                    local_a4 = (undefined *)0x0;
                                                                    local_9c = (undefined *)0x0;
                                                                    local_98 = (undefined *)0x0;
                                                                  }
                                                                  else {
                                                                    local_54 = (undefined *)
                                                                               FUN_0002d7f8(local_84
                                                  ,0,0);
                                                  if (local_54 == (undefined *)0x0) {
                                                    pdVar17 = (dword *)0xfff5;
                                                    uVar21 = 0x714;
                                                    puVar11 = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    local_78 = (undefined *)0x0;
                                                    local_74 = (undefined *)0x0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    local_58 = (undefined *)
                                                               PyObject_RichCompare
                                                                         (local_50,local_54,5);
                                                    if (local_58 == (undefined *)0x0) {
                                                      pdVar17 = (dword *)0xfff7;
                                                      uVar21 = 0x714;
                                                      puVar11 = (undefined *)0x0;
                                                      local_a8 = (undefined *)0x0;
                                                      local_a0 = (undefined *)0x0;
                                                      local_94 = (undefined *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      local_74 = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_b0 = (code *)(undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a4 = (undefined *)0x0;
                                                      local_9c = (undefined *)0x0;
                                                      local_98 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                      local_50 = puVar8;
                                                      FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                      local_54 = puVar8;
                                                      puVar9 = (undefined *)FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_58);
                                                      if ((int)puVar9 < 0) {
                                                        pdVar17 = (dword *)0xfffa;
                                                        uVar21 = 0x714;
                                                        puVar11 = (undefined *)0x0;
                                                        local_a8 = (undefined *)0x0;
                                                        local_a0 = (undefined *)0x0;
                                                        local_94 = (undefined *)0x0;
                                                        local_90 = (undefined *)0x0;
                                                        local_88 = (undefined *)0x0;
                                                        local_80 = (undefined *)0x0;
                                                        local_78 = (undefined *)0x0;
                                                        local_74 = (undefined *)0x0;
                                                        puVar9 = (undefined *)0x0;
                                                        puVar8 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                        local_b0 = (code *)(undefined *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        local_a4 = (undefined *)0x0;
                                                        local_9c = (undefined *)0x0;
                                                        local_98 = (undefined *)0x0;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                        local_58 = (undefined *)0x0;
                                                        if (puVar9 != (undefined *)0x0)
                                                        goto LAB_00059938;
                                                        local_58 = puVar8;
                                                        local_58 = (undefined *)
                                                                   FUN_0002d7f8(local_8c,1,0);
                                                        if (local_58 == (undefined *)0x0) {
                                                          uVar21 = 0x715;
                                                          pdVar17 = (dword *)0x1000a;
                                                          puVar11 = (undefined *)0x0;
                                                          local_a8 = (undefined *)0x0;
                                                          local_a0 = (undefined *)0x0;
                                                          local_94 = (undefined *)0x0;
                                                          local_90 = (undefined *)0x0;
                                                          local_88 = (undefined *)0x0;
                                                          local_80 = (undefined *)0x0;
                                                          local_78 = (undefined *)0x0;
                                                          local_74 = (undefined *)0x0;
                                                          puVar9 = (undefined *)0x0;
                                                          puVar8 = (undefined *)0x0;
                                                          puVar16 = (undefined *)0x0;
                                                          puVar12 = (undefined *)0x0;
                                                          puVar7 = (undefined *)0x0;
                                                          local_b0 = (code *)(undefined *)0x0;
                                                          local_ac = (undefined *)0x0;
                                                          local_a4 = (undefined *)0x0;
                                                          local_9c = (undefined *)0x0;
                                                          local_98 = (undefined *)0x0;
                                                        }
                                                        else {
                                                          local_54 = (undefined *)
                                                                     FUN_0002d7f8(puVar12,1,0);
                                                          if (local_54 == (undefined *)0x0) {
                                                            uVar21 = 0x715;
                                                            pdVar17 = (dword *)0x1000c;
                                                            puVar11 = (undefined *)0x0;
                                                            local_a8 = (undefined *)0x0;
                                                            local_a0 = (undefined *)0x0;
                                                            local_94 = (undefined *)0x0;
                                                            local_90 = (undefined *)0x0;
                                                            local_88 = (undefined *)0x0;
                                                            local_80 = (undefined *)0x0;
                                                            local_78 = (undefined *)0x0;
                                                            local_74 = (undefined *)0x0;
                                                            puVar9 = (undefined *)0x0;
                                                            puVar8 = (undefined *)0x0;
                                                            puVar16 = (undefined *)0x0;
                                                            puVar12 = (undefined *)0x0;
                                                            puVar7 = (undefined *)0x0;
                                                            local_b0 = (code *)(undefined *)0x0;
                                                            local_ac = (undefined *)0x0;
                                                            local_a4 = (undefined *)0x0;
                                                            local_9c = (undefined *)0x0;
                                                            local_98 = (undefined *)0x0;
                                                          }
                                                          else {
                                                            local_50 = (undefined *)
                                                                       PyObject_RichCompare
                                                                                 (local_58,local_54,
                                                                                  0);
                                                            if (local_50 == (undefined *)0x0) {
                                                              pdVar17 = (dword *)0x1000e;
                                                              local_a8 = (undefined *)0x0;
                                                              local_a0 = (undefined *)0x0;
                                                              local_80 = (undefined *)0x0;
                                                              local_b0 = (code *)0x0;
                                                              local_ac = (undefined *)0x0;
                                                              uVar21 = 0x715;
                                                              local_a4 = (undefined *)0x0;
                                                              local_9c = (undefined *)0x0;
                                                              local_98 = (undefined *)0x0;
                                                              local_90 = (undefined *)0x0;
                                                              local_94 = (undefined *)0x0;
                                                              local_88 = (undefined *)0x0;
                                                              local_78 = (undefined *)0x0;
                                                              local_74 = (undefined *)0x0;
                                                              puVar11 = (undefined *)0x0;
                                                              puVar9 = (undefined *)0x0;
                                                              puVar8 = (undefined *)0x0;
                                                              puVar16 = (undefined *)0x0;
                                                              puVar12 = (undefined *)0x0;
                                                              puVar7 = (undefined *)0x0;
                                                            }
                                                            else {
                                                              FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                              local_58 = puVar9;
                                                              FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                              local_54 = puVar9;
                                                              puVar8 = (undefined *)
                                                                       FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_50);
                                                              if ((int)puVar8 < 0) {
                                                                pdVar17 = (dword *)0x10011;
                                                                local_a8 = (undefined *)0x0;
                                                                uVar21 = 0x715;
                                                                local_a0 = (undefined *)0x0;
                                                                local_80 = (undefined *)0x0;
                                                                local_b0 = (code *)0x0;
                                                                local_ac = (undefined *)0x0;
                                                                local_a4 = (undefined *)0x0;
                                                                puVar11 = (undefined *)0x0;
                                                                local_9c = (undefined *)0x0;
                                                                local_98 = (undefined *)0x0;
                                                                local_90 = (undefined *)0x0;
                                                                local_94 = (undefined *)0x0;
                                                                local_88 = (undefined *)0x0;
                                                                local_78 = (undefined *)0x0;
                                                                local_74 = (undefined *)0x0;
                                                                puVar9 = (undefined *)0x0;
                                                                puVar8 = (undefined *)0x0;
                                                                puVar16 = (undefined *)0x0;
                                                                puVar12 = (undefined *)0x0;
                                                                puVar7 = (undefined *)0x0;
                                                              }
                                                              else {
                                                                FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                                local_50 = (undefined *)0x0;
                                                                if (puVar8 != (undefined *)0x0)
                                                                goto LAB_00059938;
                                                                local_50 = puVar9;
                                                                local_50 = (undefined *)
                                                                           FUN_0002d7f8(local_84,1,0
                                                                                       );
                                                                if (local_50 == (undefined *)0x0) {
                                                                  uVar21 = 0x715;
                                                                  pdVar17 = (dword *)0x10019;
                                                                  puVar11 = (undefined *)0x0;
                                                                  local_a8 = (undefined *)0x0;
                                                                  local_a0 = (undefined *)0x0;
                                                                  local_94 = (undefined *)0x0;
                                                                  local_90 = (undefined *)0x0;
                                                                  local_88 = (undefined *)0x0;
                                                                  local_80 = (undefined *)0x0;
                                                                  local_78 = (undefined *)0x0;
                                                                  local_74 = (undefined *)0x0;
                                                                  puVar9 = (undefined *)0x0;
                                                                  puVar8 = (undefined *)0x0;
                                                                  puVar16 = (undefined *)0x0;
                                                                  puVar12 = (undefined *)0x0;
                                                                  puVar7 = (undefined *)0x0;
                                                                  local_b0 = (code *)(undefined *)
                                                                                     0x0;
                                                                  local_ac = (undefined *)0x0;
                                                                  local_a4 = (undefined *)0x0;
                                                                  local_9c = (undefined *)0x0;
                                                                  local_98 = (undefined *)0x0;
                                                                }
                                                                else {
                                                                  local_54 = (undefined *)
                                                                             FUN_0002d7f8(puVar11,1,
                                                                                          0);
                                                                  if (local_54 == (undefined *)0x0)
                                                                  {
                                                                    uVar21 = 0x715;
                                                                    pdVar17 = (dword *)0x1001b;
                                                                    puVar11 = (undefined *)0x0;
                                                                    local_a8 = (undefined *)0x0;
                                                                    local_a0 = (undefined *)0x0;
                                                                    local_94 = (undefined *)0x0;
                                                                    local_90 = (undefined *)0x0;
                                                                    local_88 = (undefined *)0x0;
                                                                    local_80 = (undefined *)0x0;
                                                                    local_78 = (undefined *)0x0;
                                                                    local_74 = (undefined *)0x0;
                                                                    puVar9 = (undefined *)0x0;
                                                                    puVar8 = (undefined *)0x0;
                                                                    puVar16 = (undefined *)0x0;
                                                                    puVar12 = (undefined *)0x0;
                                                                    puVar7 = (undefined *)0x0;
                                                                    local_b0 = (code *)(undefined *)
                                                                                       0x0;
                                                                    local_ac = (undefined *)0x0;
                                                                    local_a4 = (undefined *)0x0;
                                                                    local_9c = (undefined *)0x0;
                                                                    local_98 = (undefined *)0x0;
                                                                  }
                                                                  else {
                                                                    local_58 = (undefined *)
                                                                               PyObject_RichCompare
                                                                                         (local_50,
                                                  local_54,4);
                                                  if (local_58 == (undefined *)0x0) {
                                                    uVar21 = 0x715;
                                                    pdVar17 = (dword *)0x1001d;
                                                    puVar11 = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    local_78 = (undefined *)0x0;
                                                    local_74 = (undefined *)0x0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                    local_50 = puVar8;
                                                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                    local_54 = puVar8;
                                                    puVar9 = (undefined *)FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_58);
                                                    if ((int)puVar9 < 0) {
                                                      pdVar17 = (dword *)0x10020;
                                                      uVar21 = 0x715;
                                                      puVar11 = (undefined *)0x0;
                                                      local_a8 = (undefined *)0x0;
                                                      local_a0 = (undefined *)0x0;
                                                      local_94 = (undefined *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      local_74 = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_b0 = (code *)(undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a4 = (undefined *)0x0;
                                                      local_9c = (undefined *)0x0;
                                                      local_98 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                      local_58 = (undefined *)0x0;
                                                      if (puVar9 != (undefined *)0x0)
                                                      goto LAB_00059938;
                                                      local_58 = puVar8;
                                                      local_58 = (undefined *)
                                                                 FUN_0002d7f8(local_8c,1,0);
                                                      if (local_58 == (undefined *)0x0) {
                                                        uVar21 = 0x715;
                                                        pdVar17 = (dword *)0x10028;
                                                        puVar11 = (undefined *)0x0;
                                                        local_a8 = (undefined *)0x0;
                                                        local_a0 = (undefined *)0x0;
                                                        local_94 = (undefined *)0x0;
                                                        local_90 = (undefined *)0x0;
                                                        local_88 = (undefined *)0x0;
                                                        local_80 = (undefined *)0x0;
                                                        local_78 = (undefined *)0x0;
                                                        local_74 = (undefined *)0x0;
                                                        puVar9 = (undefined *)0x0;
                                                        puVar8 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                        local_b0 = (code *)(undefined *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        local_a4 = (undefined *)0x0;
                                                        local_9c = (undefined *)0x0;
                                                        local_98 = (undefined *)0x0;
                                                      }
                                                      else {
                                                        local_54 = (undefined *)
                                                                   FUN_0002d7f8(local_84,1,0);
                                                        if (local_54 == (undefined *)0x0) {
                                                          uVar21 = 0x715;
                                                          pdVar17 = (dword *)0x1002b;
                                                          puVar11 = (undefined *)0x0;
                                                          local_a8 = (undefined *)0x0;
                                                          local_a0 = (undefined *)0x0;
                                                          local_94 = (undefined *)0x0;
                                                          local_90 = (undefined *)0x0;
                                                          local_88 = (undefined *)0x0;
                                                          local_80 = (undefined *)0x0;
                                                          local_78 = (undefined *)0x0;
                                                          local_74 = (undefined *)0x0;
                                                          puVar9 = (undefined *)0x0;
                                                          puVar8 = (undefined *)0x0;
                                                          puVar16 = (undefined *)0x0;
                                                          puVar12 = (undefined *)0x0;
                                                          puVar7 = (undefined *)0x0;
                                                          local_b0 = (code *)(undefined *)0x0;
                                                          local_ac = (undefined *)0x0;
                                                          local_a4 = (undefined *)0x0;
                                                          local_9c = (undefined *)0x0;
                                                          local_98 = (undefined *)0x0;
                                                        }
                                                        else {
                                                          local_50 = (undefined *)
                                                                     PyObject_RichCompare
                                                                               (local_58,local_54,5)
                                                          ;
                                                          if (local_50 == (undefined *)0x0) {
                                                            pdVar17 = (dword *)0x1002d;
                                                            local_a8 = (undefined *)0x0;
                                                            local_a0 = (undefined *)0x0;
                                                            local_80 = (undefined *)0x0;
                                                            local_b0 = (code *)0x0;
                                                            local_ac = (undefined *)0x0;
                                                            uVar21 = 0x715;
                                                            local_a4 = (undefined *)0x0;
                                                            local_9c = (undefined *)0x0;
                                                            local_98 = (undefined *)0x0;
                                                            local_90 = (undefined *)0x0;
                                                            local_94 = (undefined *)0x0;
                                                            local_88 = (undefined *)0x0;
                                                            local_78 = (undefined *)0x0;
                                                            local_74 = (undefined *)0x0;
                                                            puVar11 = (undefined *)0x0;
                                                            puVar9 = (undefined *)0x0;
                                                            puVar8 = (undefined *)0x0;
                                                            puVar16 = (undefined *)0x0;
                                                            puVar12 = (undefined *)0x0;
                                                            puVar7 = (undefined *)0x0;
                                                          }
                                                          else {
                                                            FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                            local_58 = puVar9;
                                                            FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                            local_54 = puVar9;
                                                            iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_50);
                                                            if (-1 < iVar3) {
                                                              FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                              local_50 = (undefined *)0x0;
                                                              puVar9 = (undefined *)0x0;
                                                              if (iVar3 != 0) goto LAB_00059938;
                                                              goto LAB_00059abc;
                                                            }
                                                            pdVar17 = (dword *)0x10030;
                                                            local_a8 = (undefined *)0x0;
                                                            uVar21 = 0x715;
                                                            local_a0 = (undefined *)0x0;
                                                            local_80 = (undefined *)0x0;
                                                            local_b0 = (code *)0x0;
                                                            local_ac = (undefined *)0x0;
                                                            local_a4 = (undefined *)0x0;
                                                            puVar11 = (undefined *)0x0;
                                                            local_9c = (undefined *)0x0;
                                                            local_98 = (undefined *)0x0;
                                                            local_90 = (undefined *)0x0;
                                                            local_94 = (undefined *)0x0;
                                                            local_88 = (undefined *)0x0;
                                                            local_78 = (undefined *)0x0;
                                                            local_74 = (undefined *)0x0;
                                                            puVar9 = (undefined *)0x0;
                                                            puVar8 = (undefined *)0x0;
                                                            puVar16 = (undefined *)0x0;
                                                            puVar12 = (undefined *)0x0;
                                                            puVar7 = (undefined *)0x0;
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
                                                  else {
LAB_00059938:
                                                    if (*(int *)(iVar10 + 0x10) == 0) {
                                                      pdVar17 = (dword *)0x10045;
                                                      FUN_00026728(&DAT_00141cf8);
                                                      uVar21 = 0x716;
                                                      local_a8 = (undefined *)0x0;
                                                      local_94 = (undefined *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      local_74 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_b0 = (code *)(undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a4 = (undefined *)0x0;
                                                      local_a0 = (undefined *)0x0;
                                                      local_9c = (undefined *)0x0;
                                                      local_98 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      local_54 = (undefined *)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar10 + 0x10
                                                                                      ),DAT_0015dd00/*=gcode*/
                                                                             );
                                                      if (local_54 == (undefined *)0x0) {
                                                        uVar21 = 0x716;
                                                        pdVar17 = (dword *)0x10046;
                                                        puVar11 = (undefined *)0x0;
                                                        local_a8 = (undefined *)0x0;
                                                        local_a0 = (undefined *)0x0;
                                                        local_94 = (undefined *)0x0;
                                                        local_90 = (undefined *)0x0;
                                                        local_88 = (undefined *)0x0;
                                                        local_80 = (undefined *)0x0;
                                                        local_78 = (undefined *)0x0;
                                                        local_74 = (undefined *)0x0;
                                                        puVar9 = (undefined *)0x0;
                                                        puVar8 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                        local_b0 = (code *)(undefined *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        local_a4 = (undefined *)0x0;
                                                        local_9c = (undefined *)0x0;
                                                        local_98 = (undefined *)0x0;
                                                      }
                                                      else {
                                                        local_58 = (undefined *)
                                                                   FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,
                                                  DAT_0015e018/*=respond_info*/);
                                                  if (local_58 == (undefined *)0x0) {
                                                    uVar21 = 0x716;
                                                    pdVar17 = (dword *)0x10048;
                                                    puVar11 = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    local_78 = (undefined *)0x0;
                                                    local_74 = (undefined *)0x0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                    puVar9 = local_58;
                                                    local_54 = (undefined *)0x0;
                                                    iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                          (local_58 + 4),
                                                                         &PyMethod_Type);
                                                    if ((iVar3 != 0) &&
                                                       (local_54 = *(undefined **)(puVar9 + 0xc),
                                                       local_54 != (undefined *)0x0)) {
                                                      puVar8 = *(undefined **)(puVar9 + 8);
                                                      FUN_00027a8c/*=Py_INCREF*/();
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar8);
                                                      puVar9 = local_58;
                                                      local_58 = puVar8;
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                    }
                                                    if (local_54 == (undefined *)0x0) {
                                                      local_50 = (undefined *)
                                                                 FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_58,DAT_0015e46c/*=get the model XY maximum and minimum data exception*/)
                                                      ;
                                                    }
                                                    else {
                                                      local_50 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/();
                                                    }
                                                    FUN_00027104/*=Py_XDECREF*/(local_54);
                                                    local_54 = (undefined *)0x0;
                                                    if (local_50 == (undefined *)0x0) {
                                                      local_a8 = local_50;
                                                      local_a0 = local_50;
                                                      local_80 = local_50;
                                                      local_b0 = (code *)local_50;
                                                      local_ac = local_50;
                                                      local_a4 = local_50;
                                                      uVar21 = 0x716;
                                                      local_9c = local_50;
                                                      local_98 = local_50;
                                                      local_90 = local_50;
                                                      local_94 = local_50;
                                                      local_88 = local_50;
                                                      local_78 = local_50;
                                                      local_74 = local_50;
                                                      pdVar17 = (dword *)0x10057;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                      local_58 = (undefined *)0x0;
                                                      FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                      local_50 = (undefined *)0x0;
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar12);
                                                      FUN_00027104/*=Py_XDECREF*/(local_8c);
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar11);
                                                      FUN_00027104/*=Py_XDECREF*/(local_84);
                                                      local_84 = puVar11;
                                                      local_8c = puVar12;
                                                      puVar9 = local_50;
LAB_00059abc:
                                                      local_50 = puVar9;
                                                      if (*(int *)(iVar10 + 0x10) == 0) {
                                                        pdVar17 = (dword *)0x10080;
                                                        FUN_00026728(&DAT_00141cf8);
                                                        uVar21 = 0x71b;
                                                        local_a8 = (undefined *)0x0;
                                                        local_94 = (undefined *)0x0;
                                                        local_90 = (undefined *)0x0;
                                                        local_80 = (undefined *)0x0;
                                                        local_78 = (undefined *)0x0;
                                                        local_74 = (undefined *)0x0;
                                                        puVar11 = (undefined *)0x0;
                                                        puVar9 = (undefined *)0x0;
                                                        puVar8 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                        local_b0 = (code *)(undefined *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        local_a4 = (undefined *)0x0;
                                                        local_a0 = (undefined *)0x0;
                                                        local_9c = (undefined *)0x0;
                                                        local_98 = (undefined *)0x0;
                                                        local_88 = (undefined *)0x0;
                                                      }
                                                      else {
                                                        local_58 = (undefined *)
                                                                   FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar10 + 
                                                  0x10),DAT_0015dcdc/*=bed_mesh*/);
                                                  if (local_58 == (undefined *)0x0) {
                                                    uVar21 = 0x71b;
                                                    pdVar17 = (dword *)0x10081;
                                                    puVar11 = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    local_78 = (undefined *)0x0;
                                                    local_74 = (undefined *)0x0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    local_54 = (undefined *)
                                                               FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_58,DAT_0015e470/*=z_mesh*/);
                                                    if (local_54 == (undefined *)0x0) {
                                                      uVar21 = 0x71b;
                                                      pdVar17 = (dword *)0x10083;
                                                      puVar11 = (undefined *)0x0;
                                                      local_a8 = (undefined *)0x0;
                                                      local_a0 = (undefined *)0x0;
                                                      local_94 = (undefined *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      local_78 = (undefined *)0x0;
                                                      local_74 = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_b0 = (code *)(undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a4 = (undefined *)0x0;
                                                      local_9c = (undefined *)0x0;
                                                      local_98 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                      local_58 = (undefined *)0x0;
                                                      local_58 = (undefined *)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_54,DAT_0015e474/*=get_probed_matrix*/)
                                                      ;
                                                      if (local_58 == (undefined *)0x0) {
                                                        uVar21 = 0x71b;
                                                        pdVar17 = (dword *)0x10086;
                                                        puVar11 = (undefined *)0x0;
                                                        local_a8 = (undefined *)0x0;
                                                        local_a0 = (undefined *)0x0;
                                                        local_94 = (undefined *)0x0;
                                                        local_90 = (undefined *)0x0;
                                                        local_88 = (undefined *)0x0;
                                                        local_80 = (undefined *)0x0;
                                                        local_78 = (undefined *)0x0;
                                                        local_74 = (undefined *)0x0;
                                                        puVar9 = (undefined *)0x0;
                                                        puVar8 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                        local_b0 = (code *)(undefined *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        local_a4 = (undefined *)0x0;
                                                        local_9c = (undefined *)0x0;
                                                        local_98 = (undefined *)0x0;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                        puVar12 = local_58;
                                                        local_54 = (undefined *)0x0;
                                                        iVar3 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                              (local_58 + 4),
                                                                             &PyMethod_Type);
                                                        if ((iVar3 != 0) &&
                                                           (local_54 = *(undefined **)
                                                                        (puVar12 + 0xc),
                                                           local_54 != (undefined *)0x0)) {
                                                          puVar11 = *(undefined **)(puVar12 + 8);
                                                          FUN_00027a8c/*=Py_INCREF*/();
                                                          FUN_00027a8c/*=Py_INCREF*/(puVar11);
                                                          puVar12 = local_58;
                                                          local_58 = puVar11;
                                                          FUN_00026bb0/*=Py_DECREF*/(puVar12);
                                                        }
                                                        if (local_54 == (undefined *)0x0) {
                                                          local_50 = (undefined *)
                                                                     FUN_0004adcc(local_58);
                                                        }
                                                        else {
                                                          local_50 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/();
                                                        }
                                                        FUN_00027104/*=Py_XDECREF*/(local_54);
                                                        local_54 = (undefined *)0x0;
                                                        if (local_50 == (undefined *)0x0) {
                                                          local_a8 = local_50;
                                                          local_a0 = local_50;
                                                          local_80 = local_50;
                                                          local_b0 = (code *)local_50;
                                                          local_ac = local_50;
                                                          local_a4 = local_50;
                                                          uVar21 = 0x71b;
                                                          local_9c = local_50;
                                                          local_98 = local_50;
                                                          local_90 = local_50;
                                                          local_94 = local_50;
                                                          local_88 = local_50;
                                                          local_78 = local_50;
                                                          local_74 = local_50;
                                                          pdVar17 = (dword *)0x10095;
                                                          puVar11 = (undefined *)0x0;
                                                          puVar9 = (undefined *)0x0;
                                                          puVar8 = (undefined *)0x0;
                                                          puVar16 = (undefined *)0x0;
                                                          puVar12 = (undefined *)0x0;
                                                          puVar7 = (undefined *)0x0;
                                                        }
                                                        else {
                                                          FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                          local_58 = (undefined *)0x0;
                                                          local_74 = (undefined *)
                                                                     PySequence_List(local_50);
                                                          if (local_74 == (undefined *)0x0) {
                                                            uVar21 = 0x71b;
                                                            pdVar17 = (dword *)0x10098;
                                                            puVar11 = (undefined *)0x0;
                                                            local_a8 = (undefined *)0x0;
                                                            local_a0 = (undefined *)0x0;
                                                            local_94 = (undefined *)0x0;
                                                            local_90 = (undefined *)0x0;
                                                            local_88 = (undefined *)0x0;
                                                            local_80 = (undefined *)0x0;
                                                            local_78 = (undefined *)0x0;
                                                            local_58 = (undefined *)0x0;
                                                            puVar9 = (undefined *)0x0;
                                                            puVar8 = (undefined *)0x0;
                                                            puVar16 = (undefined *)0x0;
                                                            puVar12 = (undefined *)0x0;
                                                            puVar7 = (undefined *)0x0;
                                                            local_b0 = (code *)(undefined *)0x0;
                                                            local_ac = (undefined *)0x0;
                                                            local_a4 = (undefined *)0x0;
                                                            local_9c = (undefined *)0x0;
                                                            local_98 = (undefined *)0x0;
                                                          }
                                                          else {
                                                            local_58 = local_74;
                                                            FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                            puVar11 = local_58;
                                                            local_50 = (undefined *)0x0;
                                                            local_74 = local_58;
                                                            local_58 = (undefined *)0x0;
                                                            if (*(int *)(iVar10 + 0xc) == 0) {
                                                              pdVar17 = (dword *)0x100a5;
                                                              FUN_00026728("phelper");
                                                              uVar21 = 0x71c;
                                                              local_a8 = (undefined *)0x0;
                                                              local_94 = (undefined *)0x0;
                                                              local_90 = (undefined *)0x0;
                                                              local_80 = (undefined *)0x0;
                                                              local_78 = (undefined *)0x0;
                                                              puVar11 = (undefined *)0x0;
                                                              puVar9 = (undefined *)0x0;
                                                              puVar8 = (undefined *)0x0;
                                                              puVar16 = (undefined *)0x0;
                                                              puVar12 = (undefined *)0x0;
                                                              puVar7 = (undefined *)0x0;
                                                              local_b0 = (code *)(undefined *)0x0;
                                                              local_ac = (undefined *)0x0;
                                                              local_a4 = (undefined *)0x0;
                                                              local_a0 = (undefined *)0x0;
                                                              local_9c = (undefined *)0x0;
                                                              local_98 = (undefined *)0x0;
                                                              local_88 = (undefined *)0x0;
                                                            }
                                                            else {
                                                              local_58 = (undefined *)
                                                                         FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(
                                                  iVar10 + 0xc),DAT_0015e478/*=probe_points*/);
                                                  if (local_58 == (undefined *)0x0) {
                                                    uVar21 = 0x71c;
                                                    pdVar17 = (dword *)0x100a6;
                                                    puVar11 = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    local_78 = (undefined *)0x0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    local_78 = (undefined *)PySequence_List();
                                                    if (local_78 == (undefined *)0x0) {
                                                      uVar21 = 0x71c;
                                                      pdVar17 = (dword *)0x100a8;
                                                      puVar11 = (undefined *)0x0;
                                                      local_a8 = (undefined *)0x0;
                                                      local_a0 = (undefined *)0x0;
                                                      local_94 = (undefined *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      local_80 = (undefined *)0x0;
                                                      local_50 = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_b0 = (code *)(undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a4 = (undefined *)0x0;
                                                      local_9c = (undefined *)0x0;
                                                      local_98 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      local_50 = local_78;
                                                      FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                      puVar2 = local_50;
                                                      local_58 = (undefined *)0x0;
                                                      local_78 = local_50;
                                                      local_50 = (undefined *)0x0;
                                                      local_50 = (undefined *)PyList_New(0);
                                                      if (local_50 == (undefined *)0x0) {
                                                        uVar21 = 0x71d;
                                                        pdVar17 = (dword *)0x100b5;
                                                        puVar11 = (undefined *)0x0;
                                                        local_a8 = (undefined *)0x0;
                                                        local_a0 = (undefined *)0x0;
                                                        local_94 = (undefined *)0x0;
                                                        local_90 = (undefined *)0x0;
                                                        local_80 = (undefined *)0x0;
                                                        puVar9 = local_50;
                                                        puVar8 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                        local_b0 = (code *)(undefined *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        local_a4 = (undefined *)0x0;
                                                        local_9c = (undefined *)0x0;
                                                        local_98 = (undefined *)0x0;
                                                        local_88 = local_50;
                                                      }
                                                      else if (*(int *)(puVar2 + 8) == -1) {
                                                        pdVar17 = (dword *)0x100b7;
                                                        uVar21 = 0x71d;
                                                        local_a8 = (undefined *)0x0;
                                                        local_a0 = (undefined *)0x0;
                                                        local_80 = (undefined *)0x0;
                                                        local_b0 = (code *)0x0;
                                                        local_ac = (undefined *)0x0;
                                                        puVar11 = (undefined *)0x0;
                                                        local_a4 = (undefined *)0x0;
                                                        local_9c = (undefined *)0x0;
                                                        local_98 = (undefined *)0x0;
                                                        local_90 = (undefined *)0x0;
                                                        local_94 = (undefined *)0x0;
                                                        local_88 = (undefined *)0x0;
                                                        puVar9 = (undefined *)0x0;
                                                        puVar8 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                      }
                                                      else {
                                                        local_58 = (undefined *)PyLong_FromSsize_t()
                                                        ;
                                                        if (local_58 == (undefined *)0x0) {
                                                          uVar21 = 0x71d;
                                                          pdVar17 = (dword *)0x100b8;
                                                          puVar11 = (undefined *)0x0;
                                                          local_a8 = (undefined *)0x0;
                                                          local_a0 = (undefined *)0x0;
                                                          local_94 = (undefined *)0x0;
                                                          local_90 = (undefined *)0x0;
                                                          local_80 = (undefined *)0x0;
                                                          puVar9 = (undefined *)0x0;
                                                          puVar8 = (undefined *)0x0;
                                                          puVar16 = (undefined *)0x0;
                                                          puVar12 = (undefined *)0x0;
                                                          puVar7 = (undefined *)0x0;
                                                          local_b0 = (code *)(undefined *)0x0;
                                                          local_ac = (undefined *)0x0;
                                                          local_a4 = (undefined *)0x0;
                                                          local_9c = (undefined *)0x0;
                                                          local_98 = (undefined *)0x0;
                                                          local_88 = (undefined *)0x0;
                                                        }
                                                        else {
                                                          local_54 = (undefined *)
                                                                     FUN_0002d7f8(puVar11,0,0);
                                                          if (local_54 == (undefined *)0x0) {
                                                            uVar21 = 0x71d;
                                                            pdVar17 = (dword *)0x100ba;
                                                            puVar11 = (undefined *)0x0;
                                                            local_a8 = (undefined *)0x0;
                                                            local_a0 = (undefined *)0x0;
                                                            local_94 = (undefined *)0x0;
                                                            local_90 = (undefined *)0x0;
                                                            local_80 = (undefined *)0x0;
                                                            puVar9 = (undefined *)0x0;
                                                            puVar8 = (undefined *)0x0;
                                                            puVar16 = (undefined *)0x0;
                                                            puVar12 = (undefined *)0x0;
                                                            puVar7 = (undefined *)0x0;
                                                            local_b0 = (code *)(undefined *)0x0;
                                                            local_ac = (undefined *)0x0;
                                                            local_a4 = (undefined *)0x0;
                                                            local_9c = (undefined *)0x0;
                                                            local_98 = (undefined *)0x0;
                                                            local_88 = (undefined *)0x0;
                                                          }
                                                          else {
                                                            iVar3 = PyObject_Size();
                                                            if (iVar3 == -1) {
                                                              pdVar17 = (dword *)0x100bc;
                                                              local_a8 = (undefined *)0x0;
                                                              uVar21 = 0x71d;
                                                              local_a0 = (undefined *)0x0;
                                                              local_80 = (undefined *)0x0;
                                                              local_b0 = (code *)0x0;
                                                              local_ac = (undefined *)0x0;
                                                              local_a4 = (undefined *)0x0;
                                                              puVar11 = (undefined *)0x0;
                                                              local_9c = (undefined *)0x0;
                                                              local_98 = (undefined *)0x0;
                                                              local_90 = (undefined *)0x0;
                                                              local_94 = (undefined *)0x0;
                                                              local_88 = (undefined *)0x0;
                                                              puVar9 = (undefined *)0x0;
                                                              puVar8 = (undefined *)0x0;
                                                              puVar16 = (undefined *)0x0;
                                                              puVar12 = (undefined *)0x0;
                                                              puVar7 = (undefined *)0x0;
                                                            }
                                                            else {
                                                              FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                              local_54 = (undefined *)0x0;
                                                              local_54 = (undefined *)
                                                                         PyLong_FromSsize_t(iVar3);
                                                              if (local_54 == (undefined *)0x0) {
                                                                uVar21 = 0x71d;
                                                                pdVar17 = (dword *)0x100be;
                                                                puVar11 = (undefined *)0x0;
                                                                local_a8 = (undefined *)0x0;
                                                                local_a0 = (undefined *)0x0;
                                                                local_94 = (undefined *)0x0;
                                                                local_90 = (undefined *)0x0;
                                                                local_80 = (undefined *)0x0;
                                                                puVar9 = (undefined *)0x0;
                                                                puVar8 = (undefined *)0x0;
                                                                puVar16 = (undefined *)0x0;
                                                                puVar12 = (undefined *)0x0;
                                                                puVar7 = (undefined *)0x0;
                                                                local_b0 = (code *)(undefined *)0x0;
                                                                local_ac = (undefined *)0x0;
                                                                local_a4 = (undefined *)0x0;
                                                                local_9c = (undefined *)0x0;
                                                                local_98 = (undefined *)0x0;
                                                                local_88 = (undefined *)0x0;
                                                              }
                                                              else {
                                                                puVar9 = (undefined *)PyTuple_New(3)
                                                                ;
                                                                puVar12 = DAT_0015cc98;
                                                                if (puVar9 == (undefined *)0x0) {
                                                                  uVar21 = 0x71d;
                                                                  pdVar17 = (dword *)0x100c0;
                                                                  puVar11 = (undefined *)0x0;
                                                                  local_a8 = (undefined *)0x0;
                                                                  local_a0 = (undefined *)0x0;
                                                                  local_94 = (undefined *)0x0;
                                                                  local_90 = (undefined *)0x0;
                                                                  local_80 = (undefined *)0x0;
                                                                  puVar8 = (undefined *)0x0;
                                                                  puVar16 = (undefined *)0x0;
                                                                  puVar12 = (undefined *)0x0;
                                                                  puVar7 = (undefined *)0x0;
                                                                  local_b0 = (code *)(undefined *)
                                                                                     0x0;
                                                                  local_ac = (undefined *)0x0;
                                                                  local_a4 = (undefined *)0x0;
                                                                  local_9c = (undefined *)0x0;
                                                                  local_98 = (undefined *)0x0;
                                                                  local_88 = (undefined *)0x0;
                                                                }
                                                                else {
                                                                  FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                                                  uVar21 = DAT_0015cc04;
                                                                  *(undefined **)(puVar9 + 0x10) =
                                                                       local_58;
                                                                  *(undefined **)(puVar9 + 0xc) =
                                                                       puVar12;
                                                                  *(undefined **)(puVar9 + 0x14) =
                                                                       local_54;
                                                                  local_58 = (undefined *)0x0;
                                                                  local_54 = (undefined *)0x0;
                                                                  local_54 = (undefined *)
                                                                             FUN_000269c4/*=__Pyx_PyObject_Call*/(uVar21,
                                                  puVar9,0);
                                                  if (local_54 == (undefined *)0x0) {
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x100cb;
                                                    puVar11 = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                    puVar9 = local_54;
                                                    uVar21 = *(undefined4 *)(local_54 + 4);
                                                    iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar21,&PyList_Type);
                                                    if ((iVar3 != 0) ||
                                                       (iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar21,&PyTuple_Type),
                                                       iVar3 != 0)) {
                                                      FUN_00027a8c/*=Py_INCREF*/(puVar9);
                                                      local_b0 = (code *)0x0;
                                                      iVar3 = 0;
LAB_00059f38:
                                                      FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                      local_80 = (undefined *)0x0;
LAB_00059f64:
                                                      local_54 = (undefined *)0x0;
                                                      if (local_b0 == (code *)0x0) {
                                                        iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                              (puVar9 + 4),
                                                                             &PyList_Type);
                                                        if (iVar4 == 0) {
                                                          if (*(int *)(puVar9 + 8) <= iVar3)
                                                          goto LAB_0005a0c8;
                                                          local_54 = *(undefined **)
                                                                      (puVar9 + iVar3 * 4 + 0xc);
                                                        }
                                                        else {
                                                          if (*(int *)(puVar9 + 8) <= iVar3)
                                                          goto LAB_0005a0c8;
                                                          local_54 = *(undefined **)
                                                                      (*(int *)(puVar9 + 0xc) +
                                                                      iVar3 * 4);
                                                        }
                                                        iVar3 = iVar3 + 1;
                                                        FUN_00027a8c/*=Py_INCREF*/();
                                                      }
                                                      else {
                                                        local_54 = (undefined *)(*local_b0)(puVar9);
                                                        if (local_54 == (undefined *)0x0) {
                                                          iVar3 = PyErr_Occurred();
                                                          if (iVar3 == 0) goto LAB_0005a0c8;
                                                          iVar3 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar3,
                                                  PyExc_StopIteration);
                                                  if (iVar3 == 0) {
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x100f0;
                                                    puVar11 = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  PyErr_Clear();
LAB_0005a0c8:
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                  local_88 = local_50;
                                                  local_50 = (undefined *)0x0;
                                                  local_94 = (undefined *)PyList_New(0);
                                                  local_50 = local_94;
                                                  if (local_94 == (undefined *)0x0) {
                                                    uVar21 = 0x71e;
                                                    pdVar17 = (dword *)0x10157;
                                                    puVar11 = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar9 = local_94;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  puVar9 = (undefined *)FUN_0002d7f8(local_88,0,0);
                                                  if (puVar9 == (undefined *)0x0) {
                                                    uVar21 = 0x71e;
                                                    pdVar17 = (dword *)0x10159;
                                                    puVar11 = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  uVar21 = *(undefined4 *)(puVar9 + 4);
                                                  iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar21,&PyList_Type);
                                                  if ((iVar3 == 0) &&
                                                     (iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar21,&PyTuple_Type),
                                                     iVar3 == 0)) {
                                                    local_54 = (undefined *)PyObject_GetIter(puVar9)
                                                    ;
                                                    if (local_54 == (undefined *)0x0) {
                                                      uVar21 = 0x71e;
                                                      pdVar17 = (dword *)0x1015f;
                                                      puVar11 = (undefined *)0x0;
                                                      local_a8 = (undefined *)0x0;
                                                      local_a0 = (undefined *)0x0;
                                                      local_94 = (undefined *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_b0 = (code *)(undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a4 = (undefined *)0x0;
                                                      local_9c = (undefined *)0x0;
                                                      local_98 = (undefined *)0x0;
                                                      goto LAB_000571a0;
                                                    }
                                                    pcVar15 = *(code **)(*(int *)(local_54 + 4) +
                                                                        0x70);
                                                    if (pcVar15 == (code *)0x0) {
                                                      pdVar17 = (dword *)0x10161;
                                                      uVar21 = 0x71e;
                                                      puVar11 = (undefined *)0x0;
                                                      local_a8 = (undefined *)0x0;
                                                      local_a0 = (undefined *)0x0;
                                                      local_94 = (undefined *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_b0 = (code *)(undefined *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a4 = (undefined *)0x0;
                                                      local_9c = (undefined *)0x0;
                                                      local_98 = (undefined *)0x0;
                                                      goto LAB_000571a0;
                                                    }
                                                    iVar3 = -1;
                                                  }
                                                  else {
                                                    pcVar15 = (code *)0x0;
                                                    iVar3 = 0;
                                                    local_54 = puVar9;
                                                    FUN_00027a8c/*=Py_INCREF*/(puVar9);
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                                  puVar18 = (undefined *)0x0;
                                                  goto LAB_0005a16c;
                                                  }
                                                  }
                                                  puVar18 = local_54;
                                                  FUN_00027104/*=Py_XDECREF*/(local_80);
                                                  local_54 = (undefined *)0x0;
                                                  FUN_00027a8c/*=Py_INCREF*/(puVar18);
                                                  if (puVar18 == &_Py_NoneStruct) {
                                                    iVar4 = 0;
                                                    local_54 = puVar18;
                                                  }
                                                  else {
                                                    local_54 = puVar18;
                                                    iVar4 = FUN_00027788();
                                                    if ((iVar4 == -1) &&
                                                       (iVar13 = PyErr_Occurred(), iVar13 != 0)) {
                                                      local_80 = puVar18;
                                                      uVar21 = 0x71d;
                                                      pdVar17 = (dword *)0x100fe;
                                                      local_a8 = (undefined *)0x0;
                                                      local_a0 = (undefined *)0x0;
                                                      local_b0 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a4 = (undefined *)0x0;
                                                      local_9c = (undefined *)0x0;
                                                      local_98 = (undefined *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_94 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      goto LAB_000571a0;
                                                    }
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                  local_54 = (undefined *)0x0;
                                                  local_54 = (undefined *)FUN_0002d7f8(puVar11,0,0);
                                                  if (local_54 == (undefined *)0x0) {
                                                    local_80 = puVar18;
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x10102;
                                                    local_a8 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  iVar13 = PyObject_Size();
                                                  puVar8 = (undefined *)0x0;
                                                  if (iVar13 == -1) {
                                                    local_80 = puVar18;
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x10104;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_b0 = (code *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                  local_54 = (undefined *)0x0;
                                                  local_54 = (undefined *)PyLong_FromSsize_t(iVar13)
                                                  ;
                                                  if (local_54 == (undefined *)0x0) {
                                                    local_80 = puVar18;
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x10106;
                                                    local_a8 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  local_58 = (undefined *)
                                                             PyNumber_Add(puVar18,local_54);
                                                  if (local_58 == (undefined *)0x0) {
                                                    local_80 = puVar18;
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x10108;
                                                    local_a8 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                  local_54 = (undefined *)0x0;
                                                  if (local_58 == &_Py_NoneStruct) {
                                                    iVar13 = 0x7fffffff;
                                                  }
                                                  else {
                                                    iVar13 = FUN_00027788();
                                                    if ((iVar13 == -1) &&
                                                       (iVar5 = PyErr_Occurred(), iVar5 != 0)) {
                                                      local_80 = puVar18;
                                                      uVar21 = 0x71d;
                                                      pdVar17 = (dword *)0x1010f;
                                                      local_a8 = (undefined *)0x0;
                                                      local_a0 = (undefined *)0x0;
                                                      local_b0 = (code *)0x0;
                                                      local_ac = (undefined *)0x0;
                                                      local_a4 = (undefined *)0x0;
                                                      local_9c = (undefined *)0x0;
                                                      local_98 = (undefined *)0x0;
                                                      local_90 = (undefined *)0x0;
                                                      local_94 = (undefined *)0x0;
                                                      local_88 = (undefined *)0x0;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      goto LAB_000571a0;
                                                    }
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                  local_58 = (undefined *)0x0;
                                                  local_58 = (undefined *)
                                                             FUN_00027cb4(puVar2,iVar4,iVar13);
                                                  if (local_58 == (undefined *)0x0) {
                                                    local_80 = puVar18;
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x10113;
                                                    local_a8 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e484
                                                      && *(int *)(DAT_0015da8c + 0x10) ==
                                                         DAT_0015e480) {
                                                    if (DAT_0015e488 == (undefined *)0x0) {
                                                      puVar7 = (undefined *)
                                                               FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015daa4/*=math*/);
                                                    }
                                                    else {
                                                      FUN_00027a8c/*=Py_INCREF*/();
                                                      puVar7 = DAT_0015e488;
                                                    }
                                                  }
                                                  else {
                                                    puVar7 = (undefined *)
                                                             FUN_000283f4(DAT_0015daa4/*=math*/,&DAT_0015e480
                                                                          ,&DAT_0015e488);
                                                  }
                                                  if (puVar7 == (undefined *)0x0) {
                                                    local_80 = puVar18;
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x10115;
                                                    local_a8 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  puVar12 = (undefined *)
                                                            FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar7,DAT_0015e48c/*=floor*/);
                                                  if (puVar12 == (undefined *)0x0) {
                                                    local_80 = puVar18;
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x10117;
                                                    local_a8 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                  puVar7 = (undefined *)FUN_0002d7f8(puVar11,0);
                                                  if (puVar7 == (undefined *)0x0) {
                                                    local_80 = puVar18;
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x1011a;
                                                    local_a8 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  iVar4 = PyObject_Size();
                                                  if (iVar4 == -1) {
                                                    local_80 = puVar18;
                                                    pdVar17 = (dword *)0x1011c;
                                                    uVar21 = 0x71d;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_b0 = (code *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                  puVar7 = (undefined *)PyLong_FromSsize_t(iVar4);
                                                  if (puVar7 == (undefined *)0x0) {
                                                    local_80 = puVar18;
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x1011e;
                                                    local_a8 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  iVar4 = PyNumber_TrueDivide(puVar18,puVar7);
                                                  if (iVar4 == 0) {
                                                    local_80 = puVar18;
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x10120;
                                                    local_a8 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                  iVar13 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar12 + 4)
                                                                        ,&PyMethod_Type);
                                                  if ((iVar13 == 0) ||
                                                     (iVar13 = *(int *)(puVar12 + 0xc), iVar13 == 0)
                                                     ) {
                                                    iVar13 = 0;
                                                    puVar16 = (undefined *)
                                                              FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar12,iVar4);
                                                  }
                                                  else {
                                                    puVar8 = *(undefined **)(puVar12 + 8);
                                                    FUN_00027a8c/*=Py_INCREF*/(iVar13);
                                                    FUN_00027a8c/*=Py_INCREF*/(puVar8);
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar12);
                                                    puVar16 = (undefined *)
                                                              FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar8,iVar13,iVar4);
                                                    puVar12 = puVar8;
                                                  }
                                                  FUN_00027104/*=Py_XDECREF*/(iVar13);
                                                  FUN_00026bb0/*=Py_DECREF*/(iVar4);
                                                  if (puVar16 == (undefined *)0x0) {
                                                    local_80 = puVar18;
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x10130;
                                                    local_a8 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar12);
                                                  puVar12 = (undefined *)
                                                            FUN_0002d5b4(puVar16,DAT_0015d0b4);
                                                  if (puVar12 == (undefined *)0x0) {
                                                    local_80 = puVar18;
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x10133;
                                                    local_a8 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar16);
                                                  puVar16 = (undefined *)
                                                            FUN_00029ee4(puVar12,DAT_0015cc98,0);
                                                  if (puVar16 == (undefined *)0x0) {
                                                    local_80 = puVar18;
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x10136;
                                                    local_a8 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar12);
                                                  iVar4 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar16);
                                                  if (iVar4 < 0) {
                                                    local_80 = puVar18;
                                                    pdVar17 = (dword *)0x10139;
                                                    uVar21 = 0x71d;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_b0 = (code *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar16);
                                                  puVar12 = DAT_0015ccc4;
                                                  if (iVar4 == 0) {
                                                    puVar12 = DAT_0015d11c;
                                                  }
                                                  FUN_00027a8c/*=Py_INCREF*/(puVar12);
                                                  local_54 = puVar12;
                                                  puVar16 = (undefined *)
                                                            PySlice_New(&_Py_NoneStruct,
                                                                        &_Py_NoneStruct,puVar12);
                                                  if (puVar16 == (undefined *)0x0) {
                                                    local_80 = puVar18;
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x10142;
                                                    local_a8 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                  local_54 = (undefined *)0x0;
                                                  local_54 = (undefined *)
                                                             FUN_0002e468(local_58,puVar16);
                                                  if (local_54 == (undefined *)0x0) {
                                                    local_80 = puVar18;
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x10145;
                                                    local_a8 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                    goto LAB_000571a0;
                                                  }
                                                  FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                  local_58 = (undefined *)0x0;
                                                  FUN_00026bb0/*=Py_DECREF*/(puVar16);
                                                  iVar4 = FUN_00027f04(local_50,local_54);
                                                  if (iVar4 != 0) goto LAB_0005d3dc;
                                                  FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                  local_80 = puVar18;
                                                  goto LAB_00059f64;
                                                  }
                                                  puVar9 = (undefined *)PyObject_GetIter(puVar9);
                                                  if (puVar9 == (undefined *)0x0) {
                                                    uVar21 = 0x71d;
                                                    pdVar17 = (dword *)0x100d2;
                                                    puVar11 = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    local_b0 = *(code **)(*(int *)(puVar9 + 4) +
                                                                         0x70);
                                                    if (local_b0 != (code *)0x0) {
                                                      iVar3 = -1;
                                                      goto LAB_00059f38;
                                                    }
                                                    uVar21 = 0x71d;
                                                    pdVar17 = &__DT_HASH;
                                                    puVar11 = (undefined *)0x0;
                                                    local_a8 = (undefined *)0x0;
                                                    local_a0 = (undefined *)0x0;
                                                    local_94 = (undefined *)0x0;
                                                    local_90 = (undefined *)0x0;
                                                    local_80 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                    local_a4 = (undefined *)0x0;
                                                    local_9c = (undefined *)0x0;
                                                    local_98 = (undefined *)0x0;
                                                    local_88 = (undefined *)0x0;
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
                                                  }
                                                  }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                          goto LAB_000571a0;
                                        }
                                        pdVar17 = (dword *)0xff04;
                                        uVar21 = PyThreadState_Get();
                                        FUN_00027110(uVar21,local_50,local_54,local_58);
                                        local_58 = (undefined *)0x0;
                                        local_54 = (undefined *)0x0;
                                        local_50 = (undefined *)0x0;
                                      }
                                    }
                                  }
                                }
                                iVar3 = 0;
                                FUN_0002a784(*(undefined4 *)(iVar5 + 0x50),local_40,local_3c,
                                             local_38);
                                goto LAB_000578cc;
                              }
                              pdVar17 = (dword *)0xfcde;
                            }
                            iVar3 = 0;
                            FUN_00026bb0/*=Py_DECREF*/(iVar13);
                            local_70 = (undefined *)0x0;
                            local_84 = (undefined *)0x0;
                            local_8c = (undefined *)0x0;
                            local_b4 = (undefined *)0x0;
                          }
                        }
                      }
LAB_000578cc:
                      FUN_00027104/*=Py_XDECREF*/(iVar3);
                      FUN_00027104/*=Py_XDECREF*/(local_58);
                      local_58 = (undefined *)0x0;
                      FUN_00027104/*=Py_XDECREF*/(local_54);
                      local_54 = (undefined *)0x0;
                      FUN_00027104/*=Py_XDECREF*/(0);
                      FUN_00027104/*=Py_XDECREF*/(local_50);
                      local_50 = (undefined *)0x0;
                      iVar3 = FUN_00029fdc(*(undefined4 *)(iVar4 + 0x34),PyExc_Exception);
                      if (iVar3 == 0) {
                        uVar21 = 0x6ff;
LAB_00059210:
                        puVar11 = (undefined *)0x0;
                        puVar9 = puVar11;
                        puVar8 = puVar11;
                        puVar16 = puVar11;
                        puVar12 = puVar11;
                        puVar7 = puVar11;
                      }
                      else {
                        FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.get_regional_cal_data"
                                     ,pdVar17,0x6ff,"klippy/extras/prtouch_v3_wrapper.py");
                        iVar3 = FUN_00027aa8(iVar4,&local_58,&local_54,&local_50);
                        if (iVar3 < 0) {
                          pdVar17 = (dword *)0xff4a;
                          uVar21 = 0x70d;
                          goto LAB_00059210;
                        }
                        FUN_00027a8c/*=Py_INCREF*/(local_54);
                        puVar11 = local_54;
                        if (*(int *)(iVar10 + 0x10) == 0) {
                          pdVar17 = (dword *)0xff58;
                          FUN_00026728(&DAT_00141cf8);
                          puVar9 = (undefined *)0x0;
                          puVar8 = (undefined *)0x0;
                          puVar16 = (undefined *)0x0;
                          puVar12 = (undefined *)0x0;
                          puVar7 = (undefined *)0x0;
LAB_0005799c:
                          uVar21 = 0x70e;
                        }
                        else {
                          puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar10 + 0x10),DAT_0015d6c0/*=check_reise*/);
                          if (puVar12 == (undefined *)0x0) {
                            pdVar17 = (dword *)0xff59;
                            puVar9 = (undefined *)0x0;
                            puVar8 = (undefined *)0x0;
                            puVar16 = (undefined *)0x0;
                            puVar7 = (undefined *)0x0;
                            goto LAB_0005799c;
                          }
                          if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e464 &&
                              *(int *)(DAT_0015da8c + 0x10) == DAT_0015e460) {
                            if (DAT_0015e468 == (undefined *)0x0) {
                              puVar16 = (undefined *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd3c/*=PR_ERR_CODE_REGION_G29*/);
                            }
                            else {
                              FUN_00027a8c/*=Py_INCREF*/();
                              puVar16 = DAT_0015e468;
                            }
                          }
                          else {
                            puVar16 = (undefined *)
                                      FUN_000283f4(DAT_0015dd3c/*=PR_ERR_CODE_REGION_G29*/,&DAT_0015e460,&DAT_0015e468);
                          }
                          if (puVar16 == (undefined *)0x0) {
                            pdVar17 = (dword *)0xff5b;
                            puVar9 = (undefined *)0x0;
                            puVar8 = (undefined *)0x0;
                            puVar7 = (undefined *)0x0;
                            goto LAB_0005799c;
                          }
                          puVar7 = (undefined *)PyTuple_New(3);
                          if (puVar7 == (undefined *)0x0) {
                            pdVar17 = (dword *)0xff5d;
                            puVar9 = (undefined *)0x0;
                            puVar8 = (undefined *)0x0;
                            goto LAB_0005799c;
                          }
                          FUN_00027a8c/*=Py_INCREF*/(&_Py_TrueStruct);
                          uVar21 = DAT_0015d090/*=BED_MESH_CALIBRATE*/;
                          *(undefined **)(puVar7 + 0xc) = &_Py_TrueStruct;
                          FUN_00027a8c/*=Py_INCREF*/(uVar21);
                          uVar21 = DAT_0015d090/*=BED_MESH_CALIBRATE*/;
                          *(undefined **)(puVar7 + 0x14) = puVar16;
                          *(undefined4 *)(puVar7 + 0x10) = uVar21;
                          puVar16 = (undefined *)PyDict_New();
                          if (puVar16 == (undefined *)0x0) {
                            pdVar17 = (dword *)0xff68;
                            puVar9 = (undefined *)0x0;
                            puVar8 = (undefined *)0x0;
                            goto LAB_0005799c;
                          }
                          puVar8 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(&PyUnicode_Type,puVar11);
                          if (puVar8 == (undefined *)0x0) {
                            pdVar17 = (dword *)0xff6a;
                            puVar9 = (undefined *)0x0;
                            goto LAB_0005799c;
                          }
                          puVar9 = (undefined *)PyList_New(1);
                          if (puVar9 == (undefined *)0x0) {
                            pdVar17 = (dword *)0xff6c;
                            goto LAB_0005799c;
                          }
                          **(undefined4 **)(puVar9 + 0xc) = puVar8;
                          iVar10 = PyDict_SetItem(puVar16,DAT_0015d44c/*=vals*/,puVar9);
                          if (-1 < iVar10) {
                            FUN_00026bb0/*=Py_DECREF*/(puVar9);
                            iVar10 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar12,puVar7,puVar16);
                            if (iVar10 != 0) {
                              FUN_00026bb0/*=Py_DECREF*/(puVar12);
                              FUN_00026bb0/*=Py_DECREF*/(puVar7);
                              FUN_00026bb0/*=Py_DECREF*/(puVar16);
                              FUN_00026bb0/*=Py_DECREF*/(iVar10);
                              FUN_00027104/*=Py_XDECREF*/(0);
                              puVar12 = &_Py_NoneStruct;
                              FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
                              FUN_00026bb0/*=Py_DECREF*/(local_58);
                              local_58 = (undefined *)0x0;
                              FUN_00026bb0/*=Py_DECREF*/(local_54);
                              local_54 = (undefined *)0x0;
                              FUN_00026bb0/*=Py_DECREF*/(local_50);
                              local_50 = (undefined *)0x0;
                              FUN_0002a784(*(undefined4 *)(iVar4 + 0x50),local_4c,local_48,local_44)
                              ;
                              local_a8 = (undefined *)0x0;
                              local_a0 = (undefined *)0x0;
                              local_80 = (undefined *)0x0;
                              local_b0 = (code *)0x0;
                              local_ac = (undefined *)0x0;
                              local_a4 = (undefined *)0x0;
                              local_9c = (undefined *)0x0;
                              local_98 = (undefined *)0x0;
                              local_90 = (undefined *)0x0;
                              local_94 = (undefined *)0x0;
                              local_88 = (undefined *)0x0;
                              local_78 = (undefined *)0x0;
                              local_74 = (undefined *)0x0;
                              local_6c = (undefined *)0x0;
                              local_68 = (undefined *)0x0;
                              goto LAB_00059124;
                            }
                            pdVar17 = (dword *)0xff73;
                            puVar9 = (undefined *)0x0;
                            puVar8 = (undefined *)0x0;
                            goto LAB_0005799c;
                          }
                          pdVar17 = (dword *)0xff71;
                          uVar21 = 0x70e;
                          puVar8 = (undefined *)0x0;
                        }
                      }
                      FUN_0002a784(*(undefined4 *)(iVar4 + 0x50),local_4c,local_48,local_44);
                      local_a8 = (undefined *)0x0;
                      local_a0 = (undefined *)0x0;
                      local_80 = (undefined *)0x0;
                      local_b0 = (code *)0x0;
                      local_ac = (undefined *)0x0;
                      local_a4 = (undefined *)0x0;
                      local_9c = (undefined *)0x0;
                      local_98 = (undefined *)0x0;
                      local_90 = (undefined *)0x0;
                      local_94 = (undefined *)0x0;
                      local_88 = (undefined *)0x0;
                      local_78 = (undefined *)0x0;
                      local_74 = (undefined *)0x0;
                      local_6c = (undefined *)0x0;
                      local_68 = (undefined *)0x0;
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
  goto LAB_000571a0;
LAB_0005a16c:
  puVar12 = local_54;
  if (pcVar15 == (code *)0x0) {
    iVar4 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_54 + 4),&PyList_Type);
    if (iVar4 == 0) {
      if (*(int *)(puVar12 + 8) <= iVar3) goto LAB_0005a630;
      local_a0 = *(undefined **)(puVar12 + iVar3 * 4 + 0xc);
    }
    else {
      if (*(int *)(puVar12 + 8) <= iVar3) goto LAB_0005a630;
      local_a0 = *(undefined **)(*(int *)(puVar12 + 0xc) + iVar3 * 4);
    }
    iVar3 = iVar3 + 1;
    FUN_00027a8c/*=Py_INCREF*/(local_a0);
  }
  else {
    local_a0 = (undefined *)(*pcVar15)(local_54);
    if (local_a0 == (undefined *)0x0) {
      iVar3 = PyErr_Occurred();
      if (iVar3 == 0) goto LAB_0005a630;
      iVar3 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar3,PyExc_StopIteration);
      if (iVar3 == 0) {
        uVar21 = 0x71e;
        pdVar17 = (dword *)0x1017d;
        puVar11 = (undefined *)0x0;
        local_a8 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        local_b0 = (code *)(undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a4 = (undefined *)0x0;
        local_a0 = puVar18;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        goto LAB_000571a0;
      }
      PyErr_Clear();
LAB_0005a630:
      iVar3 = 0;
      FUN_00026bb0/*=Py_DECREF*/(local_54);
      local_54 = (undefined *)0x0;
      local_90 = (undefined *)PyList_New(0);
      local_54 = local_90;
      if (local_90 == (undefined *)0x0) {
        uVar21 = 0x71e;
        pdVar17 = (dword *)0x1018b;
        puVar11 = (undefined *)0x0;
        local_a8 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar16 = local_90;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        local_b0 = (code *)(undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a4 = (undefined *)0x0;
        local_a0 = puVar18;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        goto LAB_000571a0;
      }
      FUN_00027a8c/*=Py_INCREF*/(local_88);
      local_a0 = puVar18;
      goto LAB_0005a660;
    }
  }
  FUN_00027104/*=Py_XDECREF*/(puVar18);
  puVar9 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_a0,0);
  if (puVar9 == (undefined *)0x0) {
    uVar21 = 0x71e;
    pdVar17 = (dword *)0x10185;
    local_a8 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_b0 = (code *)(undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a4 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    goto LAB_000571a0;
  }
  iVar4 = FUN_00027f04(local_50,puVar9);
  if (iVar4 != 0) goto LAB_0005d5b4;
  FUN_00026bb0/*=Py_DECREF*/(puVar9);
  puVar18 = local_a0;
  goto LAB_0005a16c;
LAB_0005a660:
  if (*(int *)(local_88 + 8) <= iVar3) goto LAB_0005a6f8;
  puVar12 = *(undefined **)(*(int *)(local_88 + 0xc) + iVar3 * 4);
  FUN_00027a8c/*=Py_INCREF*/(puVar12);
  FUN_00027104/*=Py_XDECREF*/(local_a0);
  puVar16 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar12,0);
  puVar9 = local_88;
  local_a0 = puVar12;
  if (puVar16 == (undefined *)0x0) {
    uVar21 = 0x71e;
    pdVar17 = (dword *)0x10198;
    local_a8 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_b0 = (code *)(undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a4 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    goto LAB_000571a0;
  }
  local_58 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar16,1,0);
  if (local_58 == (undefined *)0x0) {
    uVar21 = 0x71e;
    pdVar17 = (dword *)0x1019a;
    local_a8 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_b0 = (code *)(undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a4 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    goto LAB_000571a0;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar16);
  iVar4 = FUN_00027f04(local_54,local_58);
  if (iVar4 != 0) {
    pdVar17 = (dword *)0x1019d;
    uVar21 = 0x71e;
    local_a8 = (undefined *)0x0;
    local_b0 = (code *)0x0;
    local_ac = (undefined *)0x0;
    local_a4 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    puVar11 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    goto LAB_000571a0;
  }
  iVar3 = iVar3 + 1;
  FUN_00026bb0/*=Py_DECREF*/(local_58);
  local_58 = (undefined *)0x0;
  goto LAB_0005a660;
LAB_0005a6f8:
  iVar3 = 0;
  FUN_00026bb0/*=Py_DECREF*/(local_88);
  local_94 = local_50;
  local_90 = local_54;
  local_50 = (undefined *)0x0;
  local_54 = (undefined *)0x0;
  local_54 = (undefined *)PyList_New(0);
  if (local_54 == (undefined *)0x0) {
    uVar21 = 0x71f;
    pdVar17 = (dword *)0x101ad;
    puVar11 = (undefined *)0x0;
    local_a8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar16 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_b0 = (code *)(undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a4 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
  }
  else {
    puVar12 = DAT_0015cc98;
    FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
    local_50 = puVar12;
    FUN_00027a8c/*=Py_INCREF*/(local_94);
    local_a8 = (undefined *)0x0;
    for (; puVar11 = local_8c, puVar12 = local_8c, puVar8 = local_8c, puVar7 = local_8c,
        iVar3 < *(int *)(local_94 + 8); iVar3 = iVar3 + 1) {
      local_58 = *(undefined **)(*(int *)(local_94 + 0xc) + iVar3 * 4);
      FUN_00027a8c/*=Py_INCREF*/();
      puVar18 = local_58;
      FUN_00027104/*=Py_XDECREF*/(local_a0);
      local_58 = (undefined *)0x0;
      FUN_00027a8c/*=Py_INCREF*/(local_50);
      puVar22 = local_50;
      FUN_00027104/*=Py_XDECREF*/(local_a8);
      local_58 = (undefined *)FUN_0002a030(local_50,DAT_0015ccc4,1,0);
      puVar9 = local_94;
      if (local_58 == (undefined *)0x0) {
        local_a8 = puVar22;
        local_a0 = puVar18;
        uVar21 = 0x71f;
        pdVar17 = (dword *)0x101be;
        puVar11 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        local_b0 = (code *)(undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a4 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_58 = (undefined *)0x0;
        goto LAB_000571a0;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_50);
      local_50 = local_58;
      local_58 = (undefined *)0x0;
      if (local_8c == (undefined *)0x0) {
        FUN_00026758("min_range");
        local_a8 = puVar22;
        uVar21 = 0x71f;
        local_a0 = puVar18;
        local_b0 = (code *)local_8c;
        local_ac = local_8c;
        local_a4 = local_8c;
        local_9c = local_8c;
        local_98 = local_8c;
        pdVar17 = (dword *)0x101c3;
        puVar16 = local_8c;
        goto LAB_000571a0;
      }
      local_58 = (undefined *)FUN_0002d7f8(local_8c,0);
      if (local_58 == (undefined *)0x0) {
        local_a8 = puVar22;
        local_a0 = puVar18;
        uVar21 = 0x71f;
        pdVar17 = (dword *)0x101c4;
        puVar11 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        local_b0 = (code *)(undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a4 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        goto LAB_000571a0;
      }
      puVar16 = (undefined *)PyObject_RichCompare(puVar18,local_58,5);
      if (puVar16 == (undefined *)0x0) {
        local_a8 = puVar22;
        local_a0 = puVar18;
        uVar21 = 0x71f;
        pdVar17 = (dword *)0x101c6;
        puVar11 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        local_b0 = (code *)(undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a4 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        goto LAB_000571a0;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_58);
      local_58 = (undefined *)0x0;
      iVar4 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar16);
      if (iVar4 < 0) {
        local_a8 = puVar22;
        local_a0 = puVar18;
        uVar21 = 0x71f;
        pdVar17 = (dword *)0x101c8;
        local_b0 = (code *)0x0;
        local_ac = (undefined *)0x0;
        local_a4 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        goto LAB_000571a0;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar16);
      if ((iVar4 != 0) && (iVar4 = FUN_00027f04(local_54,puVar22), iVar4 != 0)) {
        local_a8 = puVar22;
        local_a0 = puVar18;
        uVar21 = 0x71f;
        pdVar17 = (dword *)0x101cb;
        local_b0 = (code *)0x0;
        local_ac = (undefined *)0x0;
        local_a4 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        puVar11 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        goto LAB_000571a0;
      }
      local_a0 = puVar18;
      local_a8 = puVar22;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_94);
    FUN_00026bb0/*=Py_DECREF*/(local_50);
    local_50 = (undefined *)0x0;
    local_50 = (undefined *)FUN_0002d7f8(local_54,0,0);
    if (local_50 == (undefined *)0x0) {
      pdVar17 = (dword *)0x101d0;
      uVar21 = 0x71f;
      puVar11 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar16 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      local_b0 = (code *)(undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a4 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
    }
    else {
      FUN_00026bb0/*=Py_DECREF*/(local_54);
      local_54 = (undefined *)0x0;
      local_54 = (undefined *)FUN_0002a26c(local_50,DAT_0015ccc4,1,0);
      if (local_54 == (undefined *)0x0) {
        pdVar17 = (dword *)0x101d3;
        uVar21 = 0x71f;
        puVar11 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar16 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        local_b0 = (code *)(undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a4 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = local_54;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(local_50);
        local_50 = (undefined *)0x0;
        puVar9 = (undefined *)PyLong_FromLong(0);
        if (puVar9 == (undefined *)0x0) {
          pdVar17 = (dword *)0x101d7;
          uVar21 = 0x71f;
          puVar11 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar16 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          local_b0 = (code *)(undefined *)0x0;
          local_ac = (undefined *)0x0;
          local_a4 = (undefined *)0x0;
          local_9c = (undefined *)0x0;
          local_98 = (undefined *)0x0;
        }
        else {
          puVar16 = (undefined *)PyObject_RichCompare(local_54,puVar9,4);
          if (puVar16 == (undefined *)0x0) {
            uVar21 = 0x71f;
            pdVar17 = (dword *)0x101d9;
            puVar11 = (undefined *)0x0;
            puVar8 = (undefined *)0x0;
            puVar12 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            local_b0 = (code *)(undefined *)0x0;
            local_ac = (undefined *)0x0;
            local_a4 = (undefined *)0x0;
            local_9c = (undefined *)0x0;
            local_98 = (undefined *)0x0;
          }
          else {
            FUN_00026bb0/*=Py_DECREF*/(puVar9);
            iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar16);
            if (iVar3 < 0) {
              pdVar17 = (dword *)0x101db;
              uVar21 = 0x71f;
              local_b0 = (code *)0x0;
              local_ac = (undefined *)0x0;
              local_a4 = (undefined *)0x0;
              local_9c = (undefined *)0x0;
              puVar11 = (undefined *)0x0;
              local_98 = (undefined *)0x0;
              puVar9 = (undefined *)0x0;
              puVar8 = (undefined *)0x0;
              puVar12 = (undefined *)0x0;
              puVar7 = (undefined *)0x0;
            }
            else {
              FUN_00026bb0/*=Py_DECREF*/(puVar16);
              if (iVar3 == 0) {
                local_98 = (undefined *)PyLong_FromLong(0);
                if (local_98 == (undefined *)0x0) {
                  pdVar17 = (dword *)0x101e1;
                  uVar21 = 0x71f;
                  puVar11 = (undefined *)0x0;
                  puVar9 = (undefined *)0x0;
                  puVar8 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar12 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_b0 = (code *)(undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a4 = (undefined *)0x0;
                  local_9c = (undefined *)0x0;
                  goto LAB_000571a0;
                }
              }
              else {
                FUN_00027a8c/*=Py_INCREF*/(local_54);
                local_50 = local_54;
                local_98 = local_50;
              }
              local_50 = local_98;
              iVar3 = 0;
              FUN_00026bb0/*=Py_DECREF*/(local_54);
              local_54 = local_50;
              FUN_00027a8c/*=Py_INCREF*/();
              FUN_00026bb0/*=Py_DECREF*/(local_50);
              puVar18 = local_54;
              local_50 = (undefined *)0x0;
              local_98 = local_54;
              local_54 = (undefined *)0x0;
              local_54 = (undefined *)PyList_New(0);
              if (local_54 == (undefined *)0x0) {
                pdVar17 = (dword *)0x101f4;
                uVar21 = 0x720;
                puVar11 = (undefined *)0x0;
                puVar9 = (undefined *)0x0;
                puVar8 = (undefined *)0x0;
                puVar16 = (undefined *)0x0;
                puVar12 = (undefined *)0x0;
                puVar7 = (undefined *)0x0;
                local_b0 = (code *)(undefined *)0x0;
                local_ac = (undefined *)0x0;
                local_a4 = (undefined *)0x0;
                local_9c = (undefined *)0x0;
              }
              else {
                puVar9 = DAT_0015cc98;
                FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                local_50 = puVar9;
                FUN_00027a8c/*=Py_INCREF*/(local_90);
                for (; iVar3 < *(int *)(local_90 + 8); iVar3 = iVar3 + 1) {
                  puVar19 = *(undefined **)(*(int *)(local_90 + 0xc) + iVar3 * 4);
                  FUN_00027a8c/*=Py_INCREF*/(puVar19);
                  FUN_00027104/*=Py_XDECREF*/(local_a0);
                  FUN_00027a8c/*=Py_INCREF*/(local_50);
                  puVar22 = local_50;
                  FUN_00027104/*=Py_XDECREF*/(local_a8);
                  puVar9 = (undefined *)FUN_0002a030(local_50,DAT_0015ccc4,1,0);
                  puVar16 = local_90;
                  local_a0 = puVar19;
                  if (puVar9 == (undefined *)0x0) {
                    local_a8 = puVar22;
                    uVar21 = 0x720;
                    pdVar17 = (dword *)0x10205;
                    puVar11 = (undefined *)0x0;
                    puVar9 = (undefined *)0x0;
                    puVar8 = (undefined *)0x0;
                    puVar12 = (undefined *)0x0;
                    puVar7 = (undefined *)0x0;
                    local_b0 = (code *)(undefined *)0x0;
                    local_ac = (undefined *)0x0;
                    local_a4 = (undefined *)0x0;
                    local_9c = (undefined *)0x0;
                    goto LAB_000571a0;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(local_50);
                  local_50 = puVar9;
                  if (local_8c == (undefined *)0x0) {
                    FUN_00026758("min_range");
                    local_a8 = puVar22;
                    uVar21 = 0x720;
                    local_b0 = (code *)local_8c;
                    local_ac = local_8c;
                    local_a4 = local_8c;
                    local_9c = local_8c;
                    pdVar17 = (dword *)0x1020a;
                    puVar9 = local_8c;
                    goto LAB_000571a0;
                  }
                  puVar9 = (undefined *)FUN_0002d7f8(local_8c,1,0);
                  if (puVar9 == (undefined *)0x0) {
                    local_a8 = puVar22;
                    uVar21 = 0x720;
                    pdVar17 = (dword *)0x1020b;
                    puVar11 = (undefined *)0x0;
                    puVar8 = (undefined *)0x0;
                    puVar12 = (undefined *)0x0;
                    puVar7 = (undefined *)0x0;
                    local_b0 = (code *)(undefined *)0x0;
                    local_ac = (undefined *)0x0;
                    local_a4 = (undefined *)0x0;
                    local_9c = (undefined *)0x0;
                    goto LAB_000571a0;
                  }
                  local_58 = (undefined *)PyObject_RichCompare(puVar19,puVar9,5);
                  if (local_58 == (undefined *)0x0) {
                    local_a8 = puVar22;
                    uVar21 = 0x720;
                    pdVar17 = (dword *)0x1020d;
                    puVar11 = (undefined *)0x0;
                    puVar8 = (undefined *)0x0;
                    puVar12 = (undefined *)0x0;
                    puVar7 = (undefined *)0x0;
                    local_b0 = (code *)(undefined *)0x0;
                    local_ac = (undefined *)0x0;
                    local_a4 = (undefined *)0x0;
                    local_9c = (undefined *)0x0;
                    goto LAB_000571a0;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(puVar9);
                  iVar4 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_58);
                  if (iVar4 < 0) {
                    local_a8 = puVar22;
                    uVar21 = 0x720;
                    pdVar17 = (dword *)0x1020f;
                    local_b0 = (code *)0x0;
                    local_ac = (undefined *)0x0;
                    local_a4 = (undefined *)0x0;
                    local_9c = (undefined *)0x0;
                    puVar11 = (undefined *)0x0;
                    puVar9 = (undefined *)0x0;
                    puVar8 = (undefined *)0x0;
                    puVar12 = (undefined *)0x0;
                    puVar7 = (undefined *)0x0;
                    goto LAB_000571a0;
                  }
                  FUN_00026bb0/*=Py_DECREF*/(local_58);
                  local_58 = (undefined *)0x0;
                  if ((iVar4 != 0) && (iVar4 = FUN_00027f04(local_54,puVar22), iVar4 != 0)) {
                    local_a8 = puVar22;
                    uVar21 = 0x720;
                    pdVar17 = (dword *)0x10212;
                    local_b0 = (code *)0x0;
                    local_ac = (undefined *)0x0;
                    local_a4 = (undefined *)0x0;
                    local_9c = (undefined *)0x0;
                    puVar11 = (undefined *)0x0;
                    puVar9 = (undefined *)0x0;
                    puVar8 = (undefined *)0x0;
                    puVar12 = (undefined *)0x0;
                    puVar7 = (undefined *)0x0;
                    goto LAB_000571a0;
                  }
                  local_a8 = puVar22;
                }
                FUN_00026bb0/*=Py_DECREF*/(local_90);
                FUN_00026bb0/*=Py_DECREF*/(local_50);
                local_50 = (undefined *)0x0;
                local_50 = (undefined *)FUN_0002d7f8(local_54,0,0);
                if (local_50 == (undefined *)0x0) {
                  pdVar17 = (dword *)0x10217;
                  uVar21 = 0x720;
                  puVar11 = (undefined *)0x0;
                  puVar9 = (undefined *)0x0;
                  puVar8 = (undefined *)0x0;
                  puVar16 = (undefined *)0x0;
                  puVar12 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  local_b0 = (code *)(undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a4 = (undefined *)0x0;
                  local_9c = (undefined *)0x0;
                }
                else {
                  FUN_00026bb0/*=Py_DECREF*/(local_54);
                  local_54 = (undefined *)0x0;
                  local_54 = (undefined *)FUN_0002a26c(local_50,DAT_0015ccc4,1,0);
                  if (local_54 == (undefined *)0x0) {
                    pdVar17 = (dword *)0x1021a;
                    uVar21 = 0x720;
                    puVar11 = (undefined *)0x0;
                    puVar9 = (undefined *)0x0;
                    puVar8 = (undefined *)0x0;
                    puVar16 = (undefined *)0x0;
                    puVar12 = (undefined *)0x0;
                    puVar7 = (undefined *)0x0;
                    local_b0 = (code *)(undefined *)0x0;
                    local_ac = (undefined *)0x0;
                    local_a4 = (undefined *)0x0;
                    local_9c = local_54;
                  }
                  else {
                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                    local_50 = (undefined *)0x0;
                    puVar16 = (undefined *)PyLong_FromLong(0);
                    if (puVar16 == (undefined *)0x0) {
                      pdVar17 = (dword *)0x1021e;
                      uVar21 = 0x720;
                      puVar11 = (undefined *)0x0;
                      puVar9 = (undefined *)0x0;
                      puVar8 = (undefined *)0x0;
                      puVar12 = (undefined *)0x0;
                      puVar7 = (undefined *)0x0;
                      local_b0 = (code *)(undefined *)0x0;
                      local_ac = (undefined *)0x0;
                      local_a4 = (undefined *)0x0;
                      local_9c = (undefined *)0x0;
                    }
                    else {
                      local_58 = (undefined *)PyObject_RichCompare(local_54,puVar16,4);
                      if (local_58 == (undefined *)0x0) {
                        pdVar17 = (dword *)0x10220;
                        uVar21 = 0x720;
                        puVar11 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar7 = (undefined *)0x0;
                        local_b0 = (code *)(undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a4 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                      }
                      else {
                        FUN_00026bb0/*=Py_DECREF*/(puVar16);
                        iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_58);
                        if (iVar3 < 0) {
                          pdVar17 = (dword *)0x10222;
                          uVar21 = 0x720;
                          local_b0 = (code *)0x0;
                          local_ac = (undefined *)0x0;
                          local_a4 = (undefined *)0x0;
                          local_9c = (undefined *)0x0;
                          puVar11 = (undefined *)0x0;
                          puVar9 = (undefined *)0x0;
                          puVar8 = (undefined *)0x0;
                          puVar16 = (undefined *)0x0;
                          puVar12 = (undefined *)0x0;
                          puVar7 = (undefined *)0x0;
                        }
                        else {
                          FUN_00026bb0/*=Py_DECREF*/(local_58);
                          local_58 = (undefined *)0x0;
                          if (iVar3 == 0) {
                            local_9c = (undefined *)PyLong_FromLong(0);
                            if (local_9c == (undefined *)0x0) {
                              pdVar17 = (dword *)0x10228;
                              uVar21 = 0x720;
                              puVar11 = (undefined *)0x0;
                              local_58 = (undefined *)0x0;
                              puVar9 = (undefined *)0x0;
                              puVar8 = (undefined *)0x0;
                              puVar16 = (undefined *)0x0;
                              puVar12 = (undefined *)0x0;
                              puVar7 = (undefined *)0x0;
                              local_b0 = (code *)(undefined *)0x0;
                              local_ac = (undefined *)0x0;
                              local_a4 = (undefined *)0x0;
                              goto LAB_000571a0;
                            }
                            local_58 = (undefined *)0x0;
                            local_50 = local_9c;
                          }
                          else {
                            FUN_00027a8c/*=Py_INCREF*/(local_54);
                            local_50 = local_54;
                          }
                          iVar3 = 0;
                          FUN_00026bb0/*=Py_DECREF*/(local_54);
                          local_54 = local_50;
                          FUN_00027a8c/*=Py_INCREF*/();
                          FUN_00026bb0/*=Py_DECREF*/(local_50);
                          puVar22 = local_54;
                          local_50 = (undefined *)0x0;
                          local_9c = local_54;
                          local_54 = (undefined *)0x0;
                          local_54 = (undefined *)PyList_New(0);
                          if (local_54 == (undefined *)0x0) {
                            pdVar17 = (dword *)0x1023b;
                            uVar21 = 0x721;
                            puVar11 = (undefined *)0x0;
                            puVar9 = (undefined *)0x0;
                            puVar8 = (undefined *)0x0;
                            puVar16 = (undefined *)0x0;
                            puVar12 = (undefined *)0x0;
                            puVar7 = (undefined *)0x0;
                            local_b0 = (code *)(undefined *)0x0;
                            local_ac = (undefined *)0x0;
                            local_a4 = (undefined *)0x0;
                          }
                          else {
                            puVar9 = DAT_0015cc98;
                            FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                            local_58 = local_94;
                            local_50 = puVar9;
                            FUN_00027a8c/*=Py_INCREF*/(local_94);
                            for (; iVar3 < *(int *)(local_58 + 8); iVar3 = iVar3 + 1) {
                              puVar20 = *(undefined **)(*(int *)(local_58 + 0xc) + iVar3 * 4);
                              FUN_00027a8c/*=Py_INCREF*/(puVar20);
                              FUN_00027104/*=Py_XDECREF*/(local_a0);
                              FUN_00027a8c/*=Py_INCREF*/(local_50);
                              puVar19 = local_50;
                              FUN_00027104/*=Py_XDECREF*/(local_a8);
                              puVar9 = (undefined *)FUN_0002a030(local_50,DAT_0015ccc4,1,0);
                              local_a0 = puVar20;
                              if (puVar9 == (undefined *)0x0) {
                                local_a8 = puVar19;
                                pdVar17 = (dword *)0x1024c;
                                uVar21 = 0x721;
                                puVar11 = (undefined *)0x0;
                                puVar9 = (undefined *)0x0;
                                puVar8 = (undefined *)0x0;
                                puVar16 = (undefined *)0x0;
                                puVar12 = (undefined *)0x0;
                                puVar7 = (undefined *)0x0;
                                local_b0 = (code *)(undefined *)0x0;
                                local_ac = (undefined *)0x0;
                                local_a4 = (undefined *)0x0;
                                goto LAB_000571a0;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(local_50);
                              local_50 = puVar9;
                              if (local_84 == (undefined *)0x0) {
                                FUN_00026758("max_range");
                                local_a8 = puVar19;
                                uVar21 = 0x721;
                                local_b0 = (code *)local_84;
                                local_ac = local_84;
                                local_a4 = local_84;
                                pdVar17 = (dword *)0x10251;
                                puVar11 = local_84;
                                puVar9 = local_84;
                                puVar8 = local_84;
                                puVar16 = local_84;
                                puVar12 = local_84;
                                puVar7 = local_84;
                                goto LAB_000571a0;
                              }
                              puVar16 = (undefined *)FUN_0002d7f8(local_84,0);
                              if (puVar16 == (undefined *)0x0) {
                                local_a8 = puVar19;
                                pdVar17 = (dword *)0x10252;
                                uVar21 = 0x721;
                                puVar11 = (undefined *)0x0;
                                puVar9 = (undefined *)0x0;
                                puVar8 = (undefined *)0x0;
                                puVar12 = (undefined *)0x0;
                                puVar7 = (undefined *)0x0;
                                local_b0 = (code *)(undefined *)0x0;
                                local_ac = (undefined *)0x0;
                                local_a4 = (undefined *)0x0;
                                goto LAB_000571a0;
                              }
                              puVar9 = (undefined *)PyObject_RichCompare(puVar20,puVar16,5);
                              if (puVar9 == (undefined *)0x0) {
                                local_a8 = puVar19;
                                uVar21 = 0x721;
                                pdVar17 = (dword *)0x10254;
                                puVar11 = (undefined *)0x0;
                                puVar8 = (undefined *)0x0;
                                puVar12 = (undefined *)0x0;
                                puVar7 = (undefined *)0x0;
                                local_b0 = (code *)(undefined *)0x0;
                                local_ac = (undefined *)0x0;
                                local_a4 = (undefined *)0x0;
                                goto LAB_000571a0;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(puVar16);
                              iVar4 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar9);
                              if (iVar4 < 0) {
                                local_a8 = puVar19;
                                uVar21 = 0x721;
                                pdVar17 = (dword *)0x10256;
                                local_b0 = (code *)0x0;
                                local_ac = (undefined *)0x0;
                                local_a4 = (undefined *)0x0;
                                puVar11 = (undefined *)0x0;
                                puVar8 = (undefined *)0x0;
                                puVar16 = (undefined *)0x0;
                                puVar12 = (undefined *)0x0;
                                puVar7 = (undefined *)0x0;
                                goto LAB_000571a0;
                              }
                              FUN_00026bb0/*=Py_DECREF*/(puVar9);
                              if ((iVar4 != 0) &&
                                 (iVar4 = FUN_00027f04(local_54,puVar19), iVar4 != 0)) {
                                local_a8 = puVar19;
                                uVar21 = 0x721;
                                pdVar17 = (dword *)0x10259;
                                local_b0 = (code *)0x0;
                                local_ac = (undefined *)0x0;
                                local_a4 = (undefined *)0x0;
                                puVar11 = (undefined *)0x0;
                                puVar9 = (undefined *)0x0;
                                puVar8 = (undefined *)0x0;
                                puVar16 = (undefined *)0x0;
                                puVar12 = (undefined *)0x0;
                                puVar7 = (undefined *)0x0;
                                goto LAB_000571a0;
                              }
                              local_a8 = puVar19;
                            }
                            FUN_00026bb0/*=Py_DECREF*/();
                            local_58 = (undefined *)0x0;
                            FUN_00026bb0/*=Py_DECREF*/(local_50);
                            local_50 = (undefined *)0x0;
                            local_50 = (undefined *)FUN_0002d7f8(local_88,0,0);
                            if (local_50 == (undefined *)0x0) {
                              pdVar17 = (dword *)0x1025e;
                              uVar21 = 0x721;
                              puVar11 = (undefined *)0x0;
                              puVar9 = (undefined *)0x0;
                              puVar8 = (undefined *)0x0;
                              puVar16 = (undefined *)0x0;
                              puVar12 = (undefined *)0x0;
                              puVar7 = (undefined *)0x0;
                              local_b0 = (code *)(undefined *)0x0;
                              local_ac = (undefined *)0x0;
                              local_a4 = (undefined *)0x0;
                            }
                            else {
                              iVar3 = PyObject_Size();
                              if (iVar3 == -1) {
                                pdVar17 = (dword *)0x10260;
                                uVar21 = 0x721;
                                local_b0 = (code *)0x0;
                                local_ac = (undefined *)0x0;
                                local_a4 = (undefined *)0x0;
                                puVar11 = (undefined *)0x0;
                                puVar9 = (undefined *)0x0;
                                puVar8 = (undefined *)0x0;
                                puVar16 = (undefined *)0x0;
                                puVar12 = (undefined *)0x0;
                                puVar7 = (undefined *)0x0;
                              }
                              else {
                                FUN_00026bb0/*=Py_DECREF*/(local_50);
                                local_50 = (undefined *)0x0;
                                local_50 = (undefined *)PyLong_FromSsize_t(iVar3 + -1);
                                if (local_50 == (undefined *)0x0) {
                                  pdVar17 = (dword *)0x10262;
                                  uVar21 = 0x721;
                                  puVar11 = (undefined *)0x0;
                                  puVar9 = (undefined *)0x0;
                                  puVar8 = (undefined *)0x0;
                                  puVar16 = (undefined *)0x0;
                                  puVar12 = (undefined *)0x0;
                                  puVar7 = (undefined *)0x0;
                                  local_b0 = (code *)(undefined *)0x0;
                                  local_ac = (undefined *)0x0;
                                  local_a4 = (undefined *)0x0;
                                }
                                else {
                                  local_58 = (undefined *)PyList_New(1);
                                  if (local_58 == (undefined *)0x0) {
                                    pdVar17 = (dword *)0x10264;
                                    uVar21 = 0x721;
                                    puVar11 = (undefined *)0x0;
                                    puVar9 = (undefined *)0x0;
                                    puVar8 = (undefined *)0x0;
                                    puVar16 = (undefined *)0x0;
                                    puVar12 = (undefined *)0x0;
                                    puVar7 = (undefined *)0x0;
                                    local_b0 = (code *)(undefined *)0x0;
                                    local_ac = (undefined *)0x0;
                                    local_a4 = (undefined *)0x0;
                                  }
                                  else {
                                    **(undefined4 **)(local_58 + 0xc) = local_50;
                                    local_50 = (undefined *)0x0;
                                    local_50 = (undefined *)PyNumber_Add(local_54,local_58);
                                    if (local_50 == (undefined *)0x0) {
                                      pdVar17 = (dword *)0x10269;
                                      uVar21 = 0x721;
                                      puVar11 = (undefined *)0x0;
                                      puVar9 = (undefined *)0x0;
                                      puVar8 = (undefined *)0x0;
                                      puVar16 = (undefined *)0x0;
                                      puVar12 = (undefined *)0x0;
                                      puVar7 = (undefined *)0x0;
                                      local_b0 = (code *)(undefined *)0x0;
                                      local_ac = (undefined *)0x0;
                                      local_a4 = (undefined *)0x0;
                                    }
                                    else {
                                      FUN_00026bb0/*=Py_DECREF*/(local_54);
                                      local_54 = (undefined *)0x0;
                                      FUN_00026bb0/*=Py_DECREF*/(local_58);
                                      local_58 = (undefined *)0x0;
                                      local_58 = (undefined *)FUN_0002d7f8(local_50,0,0);
                                      if (local_58 == (undefined *)0x0) {
                                        pdVar17 = (dword *)0x1026d;
                                        uVar21 = 0x721;
                                        puVar11 = (undefined *)0x0;
                                        puVar9 = (undefined *)0x0;
                                        puVar8 = (undefined *)0x0;
                                        puVar16 = (undefined *)0x0;
                                        puVar12 = (undefined *)0x0;
                                        puVar7 = (undefined *)0x0;
                                        local_b0 = (code *)(undefined *)0x0;
                                        local_ac = (undefined *)0x0;
                                        local_a4 = local_58;
                                        local_58 = (undefined *)0x0;
                                      }
                                      else {
                                        FUN_00026bb0/*=Py_DECREF*/(local_50);
                                        puVar19 = local_58;
                                        local_50 = (undefined *)0x0;
                                        local_a4 = local_58;
                                        local_58 = (undefined *)0x0;
                                        local_58 = (undefined *)PyList_New(0);
                                        if (local_58 == (undefined *)0x0) {
                                          pdVar17 = (dword *)0x1027a;
                                          uVar21 = 0x722;
                                          puVar11 = (undefined *)0x0;
                                          puVar9 = (undefined *)0x0;
                                          puVar8 = (undefined *)0x0;
                                          puVar16 = (undefined *)0x0;
                                          puVar12 = (undefined *)0x0;
                                          puVar7 = (undefined *)0x0;
                                          local_b0 = (code *)(undefined *)0x0;
                                          local_ac = (undefined *)0x0;
                                        }
                                        else {
                                          puVar9 = DAT_0015cc98;
                                          FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
                                          local_54 = local_90;
                                          local_50 = puVar9;
                                          FUN_00027a8c/*=Py_INCREF*/(local_90);
                                          for (iVar3 = 0; iVar3 < *(int *)(local_54 + 8);
                                              iVar3 = iVar3 + 1) {
                                            puVar16 = *(undefined **)
                                                       (*(int *)(local_54 + 0xc) + iVar3 * 4);
                                            FUN_00027a8c/*=Py_INCREF*/(puVar16);
                                            FUN_00027104/*=Py_XDECREF*/(local_a0);
                                            FUN_00027a8c/*=Py_INCREF*/(local_50);
                                            puVar20 = local_50;
                                            FUN_00027104/*=Py_XDECREF*/(local_a8);
                                            puVar9 = (undefined *)
                                                     FUN_0002a030(local_50,DAT_0015ccc4,1,0);
                                            local_a0 = puVar16;
                                            if (puVar9 == (undefined *)0x0) {
                                              local_a8 = puVar20;
                                              pdVar17 = (dword *)0x1028b;
                                              uVar21 = 0x722;
                                              puVar11 = (undefined *)0x0;
                                              puVar9 = (undefined *)0x0;
                                              puVar8 = (undefined *)0x0;
                                              puVar16 = (undefined *)0x0;
                                              puVar12 = (undefined *)0x0;
                                              puVar7 = (undefined *)0x0;
                                              local_b0 = (code *)(undefined *)0x0;
                                              local_ac = (undefined *)0x0;
                                              goto LAB_000571a0;
                                            }
                                            FUN_00026bb0/*=Py_DECREF*/(local_50);
                                            local_50 = puVar9;
                                            if (local_84 == (undefined *)0x0) {
                                              FUN_00026758("max_range");
                                              local_a8 = puVar20;
                                              uVar21 = 0x722;
                                              local_b0 = (code *)local_84;
                                              local_ac = local_84;
                                              pdVar17 = (dword *)0x10290;
                                              puVar11 = local_84;
                                              puVar9 = local_84;
                                              puVar8 = local_84;
                                              puVar16 = local_84;
                                              puVar12 = local_84;
                                              puVar7 = local_84;
                                              goto LAB_000571a0;
                                            }
                                            puVar9 = (undefined *)FUN_0002d7f8(local_84,1,0);
                                            if (puVar9 == (undefined *)0x0) {
                                              local_a8 = puVar20;
                                              pdVar17 = (dword *)0x10291;
                                              uVar21 = 0x722;
                                              puVar11 = (undefined *)0x0;
                                              puVar8 = (undefined *)0x0;
                                              puVar16 = (undefined *)0x0;
                                              puVar12 = (undefined *)0x0;
                                              puVar7 = (undefined *)0x0;
                                              local_b0 = (code *)(undefined *)0x0;
                                              local_ac = (undefined *)0x0;
                                              goto LAB_000571a0;
                                            }
                                            puVar16 = (undefined *)
                                                      PyObject_RichCompare(puVar16,puVar9,5);
                                            if (puVar16 == (undefined *)0x0) {
                                              local_a8 = puVar20;
                                              pdVar17 = (dword *)0x10293;
                                              uVar21 = 0x722;
                                              puVar11 = (undefined *)0x0;
                                              puVar8 = (undefined *)0x0;
                                              puVar12 = (undefined *)0x0;
                                              puVar7 = (undefined *)0x0;
                                              local_b0 = (code *)(undefined *)0x0;
                                              local_ac = (undefined *)0x0;
                                              goto LAB_000571a0;
                                            }
                                            FUN_00026bb0/*=Py_DECREF*/(puVar9);
                                            iVar4 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar16);
                                            if (iVar4 < 0) {
                                              local_a8 = puVar20;
                                              uVar21 = 0x722;
                                              pdVar17 = (dword *)0x10295;
                                              local_b0 = (code *)0x0;
                                              local_ac = (undefined *)0x0;
                                              puVar11 = (undefined *)0x0;
                                              puVar9 = (undefined *)0x0;
                                              puVar8 = (undefined *)0x0;
                                              puVar12 = (undefined *)0x0;
                                              puVar7 = (undefined *)0x0;
                                              goto LAB_000571a0;
                                            }
                                            FUN_00026bb0/*=Py_DECREF*/(puVar16);
                                            if ((iVar4 != 0) &&
                                               (iVar4 = FUN_00027f04(local_58,puVar20), iVar4 != 0))
                                            {
                                              local_a8 = puVar20;
                                              uVar21 = 0x722;
                                              pdVar17 = (dword *)0x10298;
                                              local_b0 = (code *)0x0;
                                              local_ac = (undefined *)0x0;
                                              puVar11 = (undefined *)0x0;
                                              puVar9 = (undefined *)0x0;
                                              puVar8 = (undefined *)0x0;
                                              puVar16 = (undefined *)0x0;
                                              puVar12 = (undefined *)0x0;
                                              puVar7 = (undefined *)0x0;
                                              goto LAB_000571a0;
                                            }
                                            local_a8 = puVar20;
                                          }
                                          puVar9 = (undefined *)0x0;
                                          FUN_00026bb0/*=Py_DECREF*/();
                                          local_54 = (undefined *)0x0;
                                          FUN_00026bb0/*=Py_DECREF*/(local_50);
                                          local_50 = (undefined *)0x0;
                                          local_50 = (undefined *)FUN_0002d7f8(local_88,0,0);
                                          if (local_50 == (undefined *)0x0) {
                                            pdVar17 = (dword *)0x1029d;
                                            uVar21 = 0x722;
                                            puVar11 = (undefined *)0x0;
                                            puVar9 = (undefined *)0x0;
                                            puVar8 = (undefined *)0x0;
                                            puVar16 = (undefined *)0x0;
                                            puVar12 = (undefined *)0x0;
                                            puVar7 = (undefined *)0x0;
                                            local_b0 = (code *)(undefined *)0x0;
                                            local_ac = (undefined *)0x0;
                                          }
                                          else {
                                            iVar3 = PyObject_Size();
                                            if (iVar3 == -1) {
                                              pdVar17 = (dword *)0x1029f;
                                              uVar21 = 0x722;
                                              local_b0 = (code *)0x0;
                                              local_ac = (undefined *)0x0;
                                              puVar11 = (undefined *)0x0;
                                              puVar8 = (undefined *)0x0;
                                              puVar16 = (undefined *)0x0;
                                              puVar12 = (undefined *)0x0;
                                              puVar7 = (undefined *)0x0;
                                            }
                                            else {
                                              FUN_00026bb0/*=Py_DECREF*/(local_50);
                                              local_50 = (undefined *)0x0;
                                              local_50 = (undefined *)PyLong_FromSsize_t(iVar3 + -1)
                                              ;
                                              if (local_50 == (undefined *)0x0) {
                                                pdVar17 = (dword *)0x102a1;
                                                uVar21 = 0x722;
                                                puVar11 = (undefined *)0x0;
                                                puVar9 = (undefined *)0x0;
                                                puVar8 = (undefined *)0x0;
                                                puVar16 = (undefined *)0x0;
                                                puVar12 = (undefined *)0x0;
                                                puVar7 = (undefined *)0x0;
                                                local_b0 = (code *)(undefined *)0x0;
                                                local_ac = (undefined *)0x0;
                                              }
                                              else {
                                                local_54 = (undefined *)PyList_New(1);
                                                if (local_54 == (undefined *)0x0) {
                                                  pdVar17 = (dword *)0x102a3;
                                                  uVar21 = 0x722;
                                                  puVar11 = (undefined *)0x0;
                                                  puVar9 = (undefined *)0x0;
                                                  puVar8 = (undefined *)0x0;
                                                  puVar16 = (undefined *)0x0;
                                                  puVar12 = (undefined *)0x0;
                                                  puVar7 = (undefined *)0x0;
                                                  local_b0 = (code *)(undefined *)0x0;
                                                  local_ac = (undefined *)0x0;
                                                }
                                                else {
                                                  **(undefined4 **)(local_54 + 0xc) = local_50;
                                                  local_50 = (undefined *)0x0;
                                                  local_50 = (undefined *)
                                                             PyNumber_Add(local_58,local_54);
                                                  if (local_50 == (undefined *)0x0) {
                                                    pdVar17 = (dword *)0x102a8;
                                                    uVar21 = 0x722;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                    local_ac = (undefined *)0x0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                    local_58 = (undefined *)0x0;
                                                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                    local_54 = (undefined *)0x0;
                                                    local_54 = (undefined *)
                                                               FUN_0002d7f8(local_50,0,0);
                                                    if (local_54 == (undefined *)0x0) {
                                                      pdVar17 = (dword *)0x102ac;
                                                      uVar21 = 0x722;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_b0 = (code *)(undefined *)0x0;
                                                      local_ac = local_54;
                                                      local_54 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                      puVar20 = local_54;
                                                      local_50 = (undefined *)0x0;
                                                      local_ac = local_54;
                                                      local_54 = (undefined *)0x0;
                                                      local_54 = (undefined *)
                                                                 PyNumber_Subtract(puVar19,puVar18);
                                                      if (local_54 == (undefined *)0x0) {
                                                        pdVar17 = (dword *)0x102b9;
                                                        uVar21 = 0x723;
                                                        puVar11 = (undefined *)0x0;
                                                        puVar9 = (undefined *)0x0;
                                                        puVar8 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                        local_b0 = (code *)(undefined *)0x0;
                                                      }
                                                      else {
                                                        local_50 = (undefined *)
                                                                   FUN_0002a030(local_54,
                                                  DAT_0015ccc4,1,0);
                                                  if (local_50 == (undefined *)0x0) {
                                                    pdVar17 = (dword *)0x102bb;
                                                    uVar21 = 0x723;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)(undefined *)0x0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                    local_54 = (undefined *)0x0;
                                                    local_54 = (undefined *)
                                                               PyNumber_Subtract(puVar20,puVar22);
                                                    if (local_54 == (undefined *)0x0) {
                                                      pdVar17 = (dword *)0x102be;
                                                      local_b0 = (code *)0x0;
                                                      uVar21 = 0x723;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      local_58 = (undefined *)
                                                                 FUN_0002a030(local_54,DAT_0015ccc4,
                                                                              1,0);
                                                      if (local_58 == (undefined *)0x0) {
                                                        pdVar17 = (dword *)0x102c0;
                                                        uVar21 = 0x723;
                                                        puVar11 = (undefined *)0x0;
                                                        puVar9 = (undefined *)0x0;
                                                        puVar8 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                        local_b0 = (code *)(undefined *)0x0;
                                                      }
                                                      else {
                                                        FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                        local_54 = (undefined *)0x0;
                                                        local_54 = (undefined *)
                                                                   PyNumber_Multiply(local_50,
                                                  local_58);
                                                  if (local_54 == (undefined *)0x0) {
                                                    pdVar17 = (dword *)0x102c3;
                                                    uVar21 = 0x723;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                    local_b0 = (code *)local_54;
                                                    local_54 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(local_50);
                                                    local_50 = (undefined *)0x0;
                                                    FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                    puVar1 = local_54;
                                                    local_58 = (undefined *)0x0;
                                                    local_b0 = (code *)local_54;
                                                    local_54 = (undefined *)0x0;
                                                    if (*(int *)(puVar2 + 8) == -1) {
                                                      pdVar17 = (dword *)0x102d1;
                                                      uVar21 = 0x724;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      FUN_000262b4(*(int *)(puVar2 + 8),5);
                                                      local_54 = (undefined *)PyLong_FromSsize_t();
                                                      if (local_54 == (undefined *)0x0) {
                                                        pdVar17 = (dword *)0x102d2;
                                                        uVar21 = 0x724;
                                                        puVar11 = (undefined *)0x0;
                                                        puVar9 = (undefined *)0x0;
                                                        puVar8 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                      }
                                                      else {
                                                        local_58 = (undefined *)
                                                                   PyObject_RichCompare
                                                                             (puVar1,local_54,1);
                                                        if (local_58 == (undefined *)0x0) {
                                                          pdVar17 = (dword *)0x102d4;
                                                          uVar21 = 0x724;
                                                          puVar11 = (undefined *)0x0;
                                                          puVar9 = (undefined *)0x0;
                                                          puVar8 = (undefined *)0x0;
                                                          puVar16 = (undefined *)0x0;
                                                          puVar12 = (undefined *)0x0;
                                                          puVar7 = (undefined *)0x0;
                                                        }
                                                        else {
                                                          FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                          local_54 = (undefined *)0x0;
                                                          puVar16 = (undefined *)
                                                                    FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_58);
                                                          if ((int)puVar16 < 0) {
                                                            pdVar17 = (dword *)0x102d6;
                                                            uVar21 = 0x724;
                                                            puVar11 = (undefined *)0x0;
                                                            puVar8 = (undefined *)0x0;
                                                            puVar16 = (undefined *)0x0;
                                                            puVar12 = (undefined *)0x0;
                                                            puVar7 = (undefined *)0x0;
                                                          }
                                                          else {
                                                            FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                            local_58 = (undefined *)0x0;
                                                            if (puVar16 == (undefined *)0x0) {
                                                              if (*(int *)(puVar2 + 8) == -1) {
                                                                pdVar17 = (dword *)0x102db;
                                                                uVar21 = 0x724;
                                                                puVar11 = (undefined *)0x0;
                                                                puVar9 = (undefined *)0x0;
                                                                puVar8 = (undefined *)0x0;
                                                                puVar16 = (undefined *)0x0;
                                                                puVar12 = (undefined *)0x0;
                                                                puVar7 = (undefined *)0x0;
                                                              }
                                                              else {
                                                                FUN_000262b4(*(int *)(puVar2 + 8) *
                                                                             3,5);
                                                                local_58 = (undefined *)
                                                                           PyLong_FromSsize_t();
                                                                if (local_58 == (undefined *)0x0) {
                                                                  pdVar17 = (dword *)0x102dc;
                                                                  uVar21 = 0x724;
                                                                  puVar11 = (undefined *)0x0;
                                                                  puVar9 = (undefined *)0x0;
                                                                  puVar8 = (undefined *)0x0;
                                                                  puVar16 = (undefined *)0x0;
                                                                  puVar12 = (undefined *)0x0;
                                                                  puVar7 = (undefined *)0x0;
                                                                }
                                                                else {
                                                                  local_54 = (undefined *)
                                                                             PyObject_RichCompare
                                                                                       (puVar1,
                                                  local_58,1);
                                                  if (local_54 == (undefined *)0x0) {
                                                    pdVar17 = (dword *)0x102de;
                                                    uVar21 = 0x724;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                    local_58 = puVar16;
                                                    iVar3 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(local_54);
                                                    if (-1 < iVar3) {
                                                      FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                      local_54 = (undefined *)0x0;
                                                      if (iVar3 == 0) {
                                                        uVar21 = 1;
                                                      }
                                                      else {
                                                        uVar21 = 2;
                                                      }
                                                      goto LAB_0005b464;
                                                    }
                                                    pdVar17 = (dword *)0x102e0;
                                                    uVar21 = 0x724;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar8 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    puVar7 = (undefined *)0x0;
                                                  }
                                                  }
                                                  }
                                                  }
                                                  else {
                                                    uVar21 = 3;
LAB_0005b464:
                                                    if (*(int *)(iVar10 + 0x10) == 0) {
                                                      pdVar17 = (dword *)0x102f2;
                                                      FUN_00026728(&DAT_00141cf8);
                                                      uVar21 = 0x725;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      local_58 = (undefined *)
                                                                 FUN_00026ad8/*=__Pyx_GetAttrStr*/(*(int *)(iVar10 + 0x10
                                                                                      ),DAT_0015d6ac/*=print_msg*/
                                                                             );
                                                      if (local_58 == (undefined *)0x0) {
                                                        pdVar17 = (dword *)0x102f3;
                                                        uVar21 = 0x725;
                                                        puVar11 = (undefined *)0x0;
                                                        puVar9 = (undefined *)0x0;
                                                        puVar8 = (undefined *)0x0;
                                                        puVar16 = (undefined *)0x0;
                                                        puVar12 = (undefined *)0x0;
                                                        puVar7 = (undefined *)0x0;
                                                      }
                                                      else if (local_8c == (undefined *)0x0) {
                                                        uVar21 = 0x726;
                                                        pdVar17 = (dword *)0x102fd;
                                                        FUN_00026758("min_range");
                                                        puVar9 = local_8c;
                                                        puVar16 = local_8c;
                                                      }
                                                      else {
                                                        local_50 = (undefined *)
                                                                   FUN_0002d7f8(local_8c,0);
                                                        if (local_50 == (undefined *)0x0) {
                                                          pdVar17 = (dword *)0x102fe;
                                                          uVar21 = 0x726;
                                                          puVar11 = (undefined *)0x0;
                                                          puVar9 = (undefined *)0x0;
                                                          puVar8 = (undefined *)0x0;
                                                          puVar16 = (undefined *)0x0;
                                                          puVar12 = (undefined *)0x0;
                                                          puVar7 = (undefined *)0x0;
                                                        }
                                                        else {
                                                          puVar16 = (undefined *)
                                                                    FUN_0002d7f8(local_8c,1,0);
                                                          if (puVar16 == (undefined *)0x0) {
                                                            pdVar17 = (dword *)0x10301;
                                                            uVar21 = 0x726;
                                                            puVar11 = (undefined *)0x0;
                                                            puVar9 = (undefined *)0x0;
                                                            puVar8 = (undefined *)0x0;
                                                            puVar12 = (undefined *)0x0;
                                                            puVar7 = (undefined *)0x0;
                                                          }
                                                          else if (local_84 == (undefined *)0x0) {
                                                            uVar21 = 0x726;
                                                            pdVar17 = (dword *)0x10303;
                                                            FUN_00026758("max_range");
                                                            puVar11 = local_84;
                                                            puVar9 = local_84;
                                                            puVar8 = local_84;
                                                            puVar12 = local_84;
                                                            puVar7 = local_84;
                                                          }
                                                          else {
                                                            puVar9 = (undefined *)
                                                                     FUN_0002d7f8(local_84,0);
                                                            if (puVar9 == (undefined *)0x0) {
                                                              pdVar17 = (dword *)0x10304;
                                                              uVar21 = 0x726;
                                                              puVar11 = (undefined *)0x0;
                                                              puVar8 = (undefined *)0x0;
                                                              puVar12 = (undefined *)0x0;
                                                              puVar7 = (undefined *)0x0;
                                                            }
                                                            else {
                                                              puVar12 = (undefined *)
                                                                        FUN_0002d7f8(local_84,1,0);
                                                              if (puVar12 == (undefined *)0x0) {
                                                                pdVar17 = (dword *)0x10307;
                                                                uVar21 = 0x726;
                                                                puVar11 = (undefined *)0x0;
                                                                puVar8 = (undefined *)0x0;
                                                                puVar7 = (undefined *)0x0;
                                                              }
                                                              else {
                                                                puVar8 = (undefined *)
                                                                         PyLong_FromLong(uVar21);
                                                                if (puVar8 == (undefined *)0x0) {
                                                                  pdVar17 = (dword *)0x10309;
                                                                  uVar21 = 0x726;
                                                                  puVar11 = (undefined *)0x0;
                                                                  puVar7 = (undefined *)0x0;
                                                                }
                                                                else {
                                                                  puVar7 = (undefined *)
                                                                           PyTuple_New(10);
                                                                  if (puVar7 == (undefined *)0x0) {
                                                                    pdVar17 = (dword *)0x1030b;
                                                                    puVar11 = (undefined *)0x0;
                                                                    uVar21 = 0x726;
                                                                  }
                                                                  else {
                                                                    *(undefined **)(puVar7 + 0xc) =
                                                                         local_50;
                                                                    *(undefined **)(puVar7 + 0x10) =
                                                                         puVar16;
                                                                    *(undefined **)(puVar7 + 0x14) =
                                                                         puVar9;
                                                                    *(undefined **)(puVar7 + 0x18) =
                                                                         puVar12;
                                                                    FUN_00027a8c/*=Py_INCREF*/(puVar18);
                                                                    *(undefined **)(puVar7 + 0x1c) =
                                                                         puVar18;
                                                                    FUN_00027a8c/*=Py_INCREF*/(puVar22);
                                                                    *(undefined **)(puVar7 + 0x20) =
                                                                         puVar22;
                                                                    FUN_00027a8c/*=Py_INCREF*/(puVar19);
                                                                    *(undefined **)(puVar7 + 0x24) =
                                                                         puVar19;
                                                                    FUN_00027a8c/*=Py_INCREF*/(puVar20);
                                                                    *(undefined **)(puVar7 + 0x28) =
                                                                         puVar20;
                                                                    FUN_00027a8c/*=Py_INCREF*/(puVar1);
                                                                    *(undefined **)(puVar7 + 0x30) =
                                                                         puVar8;
                                                                    *(undefined **)(puVar7 + 0x2c) =
                                                                         puVar1;
                                                                    local_50 = (undefined *)0x0;
                                                                    puVar8 = (undefined *)
                                                                             PyUnicode_Format(
                                                  DAT_0015e490/*=[MINX, MINY, MAXX, MAXY] = [%.2f, %.2f, %.2f, %.2f], [STA...*/,puVar7);
                                                  if (puVar8 == (undefined *)0x0) {
                                                    pdVar17 = (dword *)0x10333;
                                                    uVar21 = 0x725;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                  }
                                                  else {
                                                    FUN_00026bb0/*=Py_DECREF*/(puVar7);
                                                    puVar12 = local_58;
                                                    iVar10 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)
                                                                           (local_58 + 4),
                                                                          &PyMethod_Type);
                                                    if (iVar10 == 0) {
                                                      iVar10 = 0;
                                                      puVar7 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      puVar7 = *(undefined **)(puVar12 + 0xc);
                                                      if (puVar7 == (undefined *)0x0) {
                                                        iVar10 = 0;
                                                      }
                                                      else {
                                                        puVar11 = *(undefined **)(puVar12 + 8);
                                                        FUN_00027a8c/*=Py_INCREF*/(puVar7);
                                                        FUN_00027a8c/*=Py_INCREF*/(puVar11);
                                                        puVar12 = local_58;
                                                        iVar10 = 1;
                                                        local_58 = puVar11;
                                                        FUN_00026bb0/*=Py_DECREF*/(puVar12);
                                                      }
                                                    }
                                                    puVar12 = local_58;
                                                    iVar4 = iVar10 + 2;
                                                    uVar21 = *(undefined4 *)(local_58 + 4);
                                                    iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar21,&PyFunction_Type);
                                                    if (iVar3 == 0) {
                                                      iVar3 = FUN_00027688/*=Py_IS_TYPE*/(uVar21,&PyCFunction_Type)
                                                      ;
                                                      if (((iVar3 == 0) &&
                                                          (iVar3 = PyType_IsSubtype(uVar21,&
                                                  PyCFunction_Type), iVar3 == 0)) ||
                                                  ((*(uint *)(*(int *)(local_58 + 8) + 8) &
                                                   0xffffff8d) != 0x80)) {
                                                    puVar12 = (undefined *)PyTuple_New(iVar4);
                                                    if (puVar12 == (undefined *)0x0) {
                                                      pdVar17 = (dword *)0x10355;
                                                      uVar21 = 0x725;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                    }
                                                    else {
                                                      if (puVar7 != (undefined *)0x0) {
                                                        *(undefined **)(puVar12 + 0xc) = puVar7;
                                                      }
                                                      FUN_00027a8c/*=Py_INCREF*/(DAT_0015d224/*=GCODE_FILE*/);
                                                      puVar11 = DAT_0015d224/*=GCODE_FILE*/;
                                                      *(undefined **)(puVar12 + iVar10 * 4 + 0x10) =
                                                           puVar8;
                                                      *(undefined **)(puVar12 + iVar10 * 4 + 0xc) =
                                                           puVar11;
                                                      local_54 = (undefined *)
                                                                 FUN_000269c4/*=__Pyx_PyObject_Call*/(local_58,puVar12,0);
                                                      if (local_54 != (undefined *)0x0)
                                                      goto LAB_0005b85c;
                                                      pdVar17 = (dword *)0x10360;
                                                      uVar21 = 0x725;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_54 = (undefined *)0x0;
                                                    }
                                                  }
                                                  else {
                                                    local_30[0] = DAT_0015d224/*=GCODE_FILE*/;
                                                    local_34 = puVar7;
                                                    local_30[1] = puVar8;
                                                    local_54 = (undefined *)
                                                               FUN_000260b8(local_58,local_30 +
                                                                                     -iVar10,iVar4);
                                                    if (local_54 != (undefined *)0x0)
                                                    goto LAB_0005b850;
                                                    pdVar17 = (dword *)0x1034e;
                                                    uVar21 = 0x725;
                                                    puVar11 = (undefined *)0x0;
                                                    puVar9 = (undefined *)0x0;
                                                    puVar16 = (undefined *)0x0;
                                                    puVar12 = (undefined *)0x0;
                                                    local_54 = (undefined *)0x0;
                                                  }
                                                  }
                                                  else {
                                                    local_30[0] = DAT_0015d224/*=GCODE_FILE*/;
                                                    local_34 = puVar7;
                                                    local_30[1] = puVar8;
                                                    local_54 = (undefined *)
                                                               FUN_0002e684(puVar12,local_30 +
                                                                                    -iVar10,iVar4);
                                                    if (local_54 == (undefined *)0x0) {
                                                      pdVar17 = (dword *)0x10345;
                                                      uVar21 = 0x725;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      local_54 = (undefined *)0x0;
                                                    }
                                                    else {
LAB_0005b850:
                                                      FUN_00027104/*=Py_XDECREF*/(puVar7);
                                                      puVar12 = puVar8;
LAB_0005b85c:
                                                      puVar11 = (undefined *)0x0;
                                                      FUN_00026bb0/*=Py_DECREF*/(puVar12);
                                                      FUN_00026bb0/*=Py_DECREF*/(local_58);
                                                      local_58 = (undefined *)0x0;
                                                      FUN_00026bb0/*=Py_DECREF*/(local_54);
                                                      local_54 = (undefined *)0x0;
                                                      FUN_00027104/*=Py_XDECREF*/(0);
                                                      local_54 = (undefined *)PyTuple_New(7);
                                                      if (local_54 != (undefined *)0x0) {
                                                        FUN_00027a8c/*=Py_INCREF*/(puVar18);
                                                        *(undefined **)(local_54 + 0xc) = puVar18;
                                                        FUN_00027a8c/*=Py_INCREF*/(puVar22);
                                                        *(undefined **)(local_54 + 0x10) = puVar22;
                                                        FUN_00027a8c/*=Py_INCREF*/(puVar19);
                                                        *(undefined **)(local_54 + 0x14) = puVar19;
                                                        FUN_00027a8c/*=Py_INCREF*/(puVar20);
                                                        *(undefined **)(local_54 + 0x18) = puVar20;
                                                        FUN_00027a8c/*=Py_INCREF*/(puVar1);
                                                        *(undefined **)(local_54 + 0x1c) = puVar1;
                                                        FUN_00027a8c/*=Py_INCREF*/(puVar2);
                                                        *(undefined **)(local_54 + 0x20) = puVar2;
                                                        FUN_00027a8c/*=Py_INCREF*/(local_88);
                                                        puVar12 = local_54;
                                                        local_54 = (undefined *)0x0;
                                                        *(undefined **)(puVar12 + 0x24) = local_88;
                                                        goto LAB_00059124;
                                                      }
                                                      pdVar17 = (dword *)0x1036f;
                                                      uVar21 = 0x727;
                                                      puVar11 = (undefined *)0x0;
                                                      puVar9 = (undefined *)0x0;
                                                      puVar8 = (undefined *)0x0;
                                                      puVar16 = (undefined *)0x0;
                                                      puVar12 = (undefined *)0x0;
                                                      puVar7 = (undefined *)0x0;
                                                      local_54 = (undefined *)0x0;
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
  goto LAB_000571a0;
LAB_0005d5b4:
  pdVar17 = (dword *)0x10187;
  local_a8 = (undefined *)0x0;
  uVar21 = 0x71e;
  local_b0 = (code *)0x0;
  local_ac = (undefined *)0x0;
  local_a4 = (undefined *)0x0;
  local_9c = (undefined *)0x0;
  local_98 = (undefined *)0x0;
  local_90 = (undefined *)0x0;
  local_94 = (undefined *)0x0;
  puVar11 = (undefined *)0x0;
  puVar8 = (undefined *)0x0;
  puVar16 = (undefined *)0x0;
  puVar12 = (undefined *)0x0;
  puVar7 = (undefined *)0x0;
  goto LAB_000571a0;
LAB_0005d3dc:
  local_80 = puVar18;
  uVar21 = 0x71d;
  pdVar17 = (dword *)0x10149;
  local_a8 = (undefined *)0x0;
  local_a0 = (undefined *)0x0;
  local_b0 = (code *)0x0;
  local_ac = (undefined *)0x0;
  local_a4 = (undefined *)0x0;
  local_9c = (undefined *)0x0;
  local_98 = (undefined *)0x0;
  local_90 = (undefined *)0x0;
  local_94 = (undefined *)0x0;
  local_88 = (undefined *)0x0;
  puVar11 = (undefined *)0x0;
  puVar8 = (undefined *)0x0;
  puVar16 = (undefined *)0x0;
  puVar12 = (undefined *)0x0;
  puVar7 = (undefined *)0x0;
LAB_000571a0:
  FUN_00027104/*=Py_XDECREF*/(puVar12);
  FUN_00027104/*=Py_XDECREF*/(local_58);
  FUN_00027104/*=Py_XDECREF*/(local_54);
  FUN_00027104/*=Py_XDECREF*/(puVar16);
  FUN_00027104/*=Py_XDECREF*/(local_50);
  FUN_00027104/*=Py_XDECREF*/(puVar7);
  FUN_00027104/*=Py_XDECREF*/(puVar8);
  puVar12 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(puVar9);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_BED_MESH_CALIBRATE.get_regional_cal_data"
               ,pdVar17,uVar21,"klippy/extras/prtouch_v3_wrapper.py");
LAB_00059124:
  FUN_00027104/*=Py_XDECREF*/(local_7c);
  FUN_00027104/*=Py_XDECREF*/(local_b4);
  FUN_00027104/*=Py_XDECREF*/(local_8c);
  FUN_00027104/*=Py_XDECREF*/(local_84);
  FUN_00027104/*=Py_XDECREF*/(local_70);
  FUN_00027104/*=Py_XDECREF*/(puVar11);
  FUN_00027104/*=Py_XDECREF*/(local_68);
  FUN_00027104/*=Py_XDECREF*/(local_6c);
  FUN_00027104/*=Py_XDECREF*/(local_74);
  FUN_00027104/*=Py_XDECREF*/(local_78);
  FUN_00027104/*=Py_XDECREF*/(local_88);
  FUN_00027104/*=Py_XDECREF*/(local_94);
  FUN_00027104/*=Py_XDECREF*/(local_90);
  FUN_00027104/*=Py_XDECREF*/(local_98);
  FUN_00027104/*=Py_XDECREF*/(local_9c);
  FUN_00027104/*=Py_XDECREF*/(local_a4);
  FUN_00027104/*=Py_XDECREF*/(local_ac);
  FUN_00027104/*=Py_XDECREF*/(local_b0);
  FUN_00027104/*=Py_XDECREF*/(local_80);
  FUN_00027104/*=Py_XDECREF*/(local_a0);
  FUN_00027104/*=Py_XDECREF*/(local_a8);
  FUN_00027104/*=Py_XDECREF*/(local_60);
  return puVar12;
}


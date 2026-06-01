/* FUN_00065888 @ 00065888 */

undefined * FUN_00065888(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  undefined *puVar10;
  undefined4 *puVar11;
  undefined *puVar12;
  int iVar13;
  code *pcVar14;
  undefined4 uVar15;
  undefined *local_b4;
  undefined *local_b0;
  undefined *local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined *local_a0;
  undefined *local_9c;
  undefined *local_98;
  undefined *local_94;
  undefined *local_90;
  undefined *local_8c;
  undefined *local_88;
  undefined *local_84;
  undefined *local_80;
  undefined *local_7c;
  undefined *local_78;
  undefined *local_74;
  undefined *local_70;
  undefined *local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  undefined *local_54;
  int local_50;
  undefined *local_38 [5];
  
  puVar2 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015dc70/*=get_float*/);
  if (puVar2 == (undefined *)0x0) {
    local_a8 = 0xe3d2;
    local_a4 = 0x622;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_68 = 0;
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    local_50 = 0;
    goto LAB_00065a30;
  }
  puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e538/*=clr_tnoz*/);
  if (puVar3 == (undefined *)0x0) {
    local_a8 = 0xe3d4;
    local_a4 = 0x622;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_68 = 0;
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    local_50 = 0;
    goto LAB_00065a30;
  }
  puVar4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar3,0);
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe3d6;
    local_a4 = 0x622;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_68 = 0;
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    local_50 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar3);
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar2 + 4),&PyMethod_Type);
  if (iVar5 == 0) {
    iVar5 = 0;
    puVar3 = (undefined *)0x0;
  }
  else {
    puVar3 = *(undefined **)(puVar2 + 0xc);
    if (puVar3 == (undefined *)0x0) {
      iVar5 = 0;
    }
    else {
      puVar12 = *(undefined **)(puVar2 + 8);
      FUN_00027a8c/*=Py_INCREF*/(puVar3);
      FUN_00027a8c/*=Py_INCREF*/(puVar12);
      iVar5 = 1;
      FUN_00026bb0/*=Py_DECREF*/(puVar2);
      puVar2 = puVar12;
    }
  }
  iVar13 = iVar5 + 2;
  uVar15 = *(undefined4 *)(puVar2 + 4);
  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyFunction_Type);
  if (iVar6 == 0) {
    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyCFunction_Type);
    if (((iVar6 != 0) || (iVar6 = PyType_IsSubtype(uVar15,&PyCFunction_Type), iVar6 != 0)) &&
       ((*(uint *)(*(int *)(puVar2 + 8) + 8) & 0xffffff8d) == 0x80)) {
      local_38[0] = DAT_0015e53c/*=HOT_MIN_TEMP*/;
      local_38[1] = puVar4;
      local_68 = FUN_000260b8(puVar2,local_38 + -iVar5,iVar13);
      if (local_68 == 0) {
        local_a8 = 0xe3f1;
        local_a4 = 0x622;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        local_7c = (undefined *)0x0;
        local_78 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        local_6c = (undefined *)0x0;
        local_64 = 0;
        local_60 = 0;
        local_5c = 0;
        local_58 = 0;
        local_50 = 0;
        goto LAB_00065a30;
      }
      goto LAB_00065c10;
    }
    puVar7 = (undefined *)PyTuple_New(iVar13);
    if (puVar7 == (undefined *)0x0) {
      local_a8 = 0xe3f8;
      local_a4 = 0x622;
      puVar12 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      local_68 = 0;
      local_64 = 0;
      local_60 = 0;
      local_5c = 0;
      local_58 = 0;
      local_50 = 0;
      goto LAB_00065a30;
    }
    if (puVar3 != (undefined *)0x0) {
      *(undefined **)(puVar7 + 0xc) = puVar3;
    }
    FUN_00027a8c/*=Py_INCREF*/(DAT_0015e53c/*=HOT_MIN_TEMP*/);
    puVar12 = DAT_0015e53c/*=HOT_MIN_TEMP*/;
    *(undefined **)(puVar7 + iVar5 * 4 + 0x10) = puVar4;
    *(undefined **)(puVar7 + iVar5 * 4 + 0xc) = puVar12;
    local_68 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar2,puVar7,0);
    if (local_68 == 0) {
      local_a8 = 0xe403;
      local_a4 = 0x622;
      puVar12 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      local_64 = 0;
      local_60 = 0;
      local_5c = 0;
      local_58 = 0;
      local_50 = 0;
      goto LAB_00065a30;
    }
  }
  else {
    local_38[0] = DAT_0015e53c/*=HOT_MIN_TEMP*/;
    local_38[1] = puVar4;
    local_68 = FUN_0002e684(puVar2,local_38 + -iVar5,iVar13);
    if (local_68 == 0) {
      local_a8 = 0xe3e8;
      local_a4 = 0x622;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      local_64 = 0;
      local_60 = 0;
      local_5c = 0;
      local_58 = 0;
      local_50 = 0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      goto LAB_00065a30;
    }
LAB_00065c10:
    FUN_00027104/*=Py_XDECREF*/(puVar3);
    puVar7 = puVar4;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  FUN_00026bb0/*=Py_DECREF*/(puVar2);
  puVar2 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015dc70/*=get_float*/);
  if (puVar2 == (undefined *)0x0) {
    local_a8 = 0xe412;
    local_a4 = 0x623;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    local_50 = 0;
    goto LAB_00065a30;
  }
  puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e538/*=clr_tnoz*/);
  if (puVar7 == (undefined *)0x0) {
    local_a8 = 0xe414;
    local_a4 = 0x623;
    puVar12 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    local_50 = 0;
    goto LAB_00065a30;
  }
  puVar4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar7,1,0);
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe416;
    local_a4 = 0x623;
    puVar12 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    local_50 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar2 + 4),&PyMethod_Type);
  if (iVar5 == 0) {
    iVar5 = 0;
    puVar7 = (undefined *)0x0;
  }
  else {
    puVar7 = *(undefined **)(puVar2 + 0xc);
    if (puVar7 == (undefined *)0x0) {
      iVar5 = 0;
    }
    else {
      puVar12 = *(undefined **)(puVar2 + 8);
      FUN_00027a8c/*=Py_INCREF*/(puVar7);
      FUN_00027a8c/*=Py_INCREF*/(puVar12);
      iVar5 = 1;
      FUN_00026bb0/*=Py_DECREF*/(puVar2);
      puVar2 = puVar12;
    }
  }
  uVar15 = *(undefined4 *)(puVar2 + 4);
  iVar13 = iVar5 + 2;
  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyFunction_Type);
  if (iVar6 == 0) {
    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyCFunction_Type);
    if (((iVar6 != 0) || (iVar6 = PyType_IsSubtype(uVar15,&PyCFunction_Type), iVar6 != 0)) &&
       ((*(uint *)(*(int *)(puVar2 + 8) + 8) & 0xffffff8d) == 0x80)) {
      local_38[0] = DAT_0015e540/*=HOT_MAX_TEMP*/;
      local_38[1] = puVar4;
      local_50 = FUN_000260b8(puVar2,local_38 + -iVar5,iVar13);
      if (local_50 == 0) {
        local_a8 = 0xe431;
        local_a4 = 0x623;
        puVar12 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        local_7c = (undefined *)0x0;
        local_78 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        local_6c = (undefined *)0x0;
        local_64 = 0;
        local_60 = 0;
        local_5c = 0;
        local_58 = 0;
        goto LAB_00065a30;
      }
      goto LAB_00065ee8;
    }
    puVar3 = (undefined *)PyTuple_New(iVar13);
    if (puVar3 == (undefined *)0x0) {
      local_a8 = 0xe438;
      local_a4 = 0x623;
      puVar12 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      local_64 = 0;
      local_60 = 0;
      local_5c = 0;
      local_58 = 0;
      local_50 = 0;
      goto LAB_00065a30;
    }
    if (puVar7 != (undefined *)0x0) {
      *(undefined **)(puVar3 + 0xc) = puVar7;
    }
    FUN_00027a8c/*=Py_INCREF*/(DAT_0015e540/*=HOT_MAX_TEMP*/);
    puVar12 = DAT_0015e540/*=HOT_MAX_TEMP*/;
    *(undefined **)(puVar3 + iVar5 * 4 + 0x10) = puVar4;
    *(undefined **)(puVar3 + iVar5 * 4 + 0xc) = puVar12;
    local_50 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar2,puVar3,0);
    if (local_50 == 0) {
      local_a8 = 0xe443;
      local_a4 = 0x623;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      local_64 = 0;
      local_60 = 0;
      local_5c = 0;
      local_58 = 0;
      goto LAB_00065a30;
    }
  }
  else {
    local_38[0] = DAT_0015e540/*=HOT_MAX_TEMP*/;
    local_38[1] = puVar4;
    local_50 = FUN_0002e684(puVar2,local_38 + -iVar5,iVar13);
    if (local_50 == 0) {
      local_a8 = 0xe428;
      local_a4 = 0x623;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      local_64 = 0;
      local_60 = 0;
      local_5c = 0;
      local_58 = 0;
      puVar12 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      goto LAB_00065a30;
    }
LAB_00065ee8:
    FUN_00027104/*=Py_XDECREF*/(puVar7);
    puVar3 = puVar4;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar3);
  FUN_00026bb0/*=Py_DECREF*/(puVar2);
  puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_2,DAT_0015e024/*=get_int*/);
  if (puVar12 == (undefined *)0x0) {
    local_a8 = 0xe452;
    local_a4 = 0x624;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  puVar2 = (undefined *)PyDict_New();
  if (puVar2 == (undefined *)0x0) {
    local_a8 = 0xe454;
    local_a4 = 0x624;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  iVar5 = PyDict_SetItem(puVar2,DAT_0015d13c/*=default*/,DAT_0015cc98);
  if (iVar5 < 0) {
    local_a8 = 0xe456;
    local_a4 = 0x624;
    puVar10 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    local_5c = 0;
    goto LAB_00065a30;
  }
  local_5c = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar12,DAT_0015d1b0,puVar2);
  if (local_5c == 0) {
    local_a8 = 0xe457;
    local_a4 = 0x624;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  FUN_00026bb0/*=Py_DECREF*/(puVar2);
  puVar2 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd00/*=gcode*/);
  if (puVar2 == (undefined *)0x0) {
    local_a8 = 0xe465;
    local_a4 = 0x626;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar2,DAT_0015e018/*=respond_info*/);
  if (puVar12 == (undefined *)0x0) {
    local_a8 = 0xe467;
    local_a4 = 0x626;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar2);
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(DAT_0015e544/*=[NOZZLE_CLEAR] START NOZZLE_CLEAR COUNT:{}*/,DAT_0015dc74/*=format*/);
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe46a;
    local_a4 = 0x626;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4),&PyMethod_Type);
  if ((iVar5 == 0) || (iVar5 = *(int *)(puVar4 + 0xc), iVar5 == 0)) {
    iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar4,local_5c);
    iVar5 = 0;
  }
  else {
    puVar2 = *(undefined **)(puVar4 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar5);
    FUN_00027a8c/*=Py_INCREF*/(puVar2);
    FUN_00026bb0/*=Py_DECREF*/(puVar4);
    iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,local_5c);
    puVar4 = puVar2;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  if (iVar6 == 0) {
    local_a8 = 0xe478;
    local_a4 = 0x626;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar12 + 4),&PyMethod_Type);
  if ((iVar5 == 0) || (iVar5 = *(int *)(puVar12 + 0xc), iVar5 == 0)) {
    iVar5 = 0;
    iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar12,iVar6);
  }
  else {
    puVar2 = *(undefined **)(puVar12 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar5);
    FUN_00027a8c/*=Py_INCREF*/(puVar2);
    FUN_00026bb0/*=Py_DECREF*/(puVar12);
    iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,iVar6);
    puVar12 = puVar2;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  FUN_00026bb0/*=Py_DECREF*/(iVar6);
  if (iVar13 == 0) {
    local_a8 = 0xe488;
    local_a4 = 0x626;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  FUN_00026bb0/*=Py_DECREF*/(iVar13);
  puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
  if (puVar12 == (undefined *)0x0) {
    local_a8 = 0xe494;
    local_a4 = 0x627;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  puVar2 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar12,DAT_0015e548/*=get_max_accel*/);
  if (puVar2 == (undefined *)0x0) {
    local_a8 = 0xe496;
    local_a4 = 0x627;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar2 + 4),&PyMethod_Type);
  if ((iVar5 == 0) || (iVar5 = *(int *)(puVar2 + 0xc), iVar5 == 0)) {
    iVar5 = 0;
    puVar3 = (undefined *)FUN_0004adcc(puVar2);
  }
  else {
    puVar12 = *(undefined **)(puVar2 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar5);
    FUN_00027a8c/*=Py_INCREF*/(puVar12);
    FUN_00026bb0/*=Py_DECREF*/(puVar2);
    puVar3 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar12,iVar5);
    puVar2 = puVar12;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  if (puVar3 == (undefined *)0x0) {
    local_a8 = 0xe4a5;
    local_a4 = 0x627;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar2);
  puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
  if (puVar12 == (undefined *)0x0) {
    local_a8 = 0xe4a8;
    local_a4 = 0x627;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar12,DAT_0015e54c/*=get_max_accel_to_decel*/);
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe4aa;
    local_a4 = 0x627;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4),&PyMethod_Type);
  if ((iVar5 == 0) || (iVar5 = *(int *)(puVar4 + 0xc), iVar5 == 0)) {
    iVar5 = 0;
    puVar2 = (undefined *)FUN_0004adcc(puVar4);
  }
  else {
    puVar12 = *(undefined **)(puVar4 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar5);
    FUN_00027a8c/*=Py_INCREF*/(puVar12);
    FUN_00026bb0/*=Py_DECREF*/(puVar4);
    puVar2 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar12,iVar5);
    puVar4 = puVar12;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  if (puVar2 == (undefined *)0x0) {
    local_a8 = 0xe4b9;
    local_a4 = 0x627;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
  if (puVar12 == (undefined *)0x0) {
    local_a8 = 0xe4bc;
    local_a4 = 0x627;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar12,DAT_0015e550/*=get_max_velocity_only*/);
  if (puVar7 == (undefined *)0x0) {
    local_a8 = 0xe4be;
    local_a4 = 0x627;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar7 + 4),&PyMethod_Type);
  if ((iVar5 == 0) || (iVar5 = *(int *)(puVar7 + 0xc), iVar5 == 0)) {
    iVar5 = 0;
    puVar4 = (undefined *)FUN_0004adcc(puVar7);
  }
  else {
    puVar12 = *(undefined **)(puVar7 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar5);
    FUN_00027a8c/*=Py_INCREF*/(puVar12);
    FUN_00026bb0/*=Py_DECREF*/(puVar7);
    puVar4 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar12,iVar5);
    puVar7 = puVar12;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe4cd;
    local_a4 = 0x627;
    puVar12 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  puVar7 = (undefined *)PyList_New(3);
  if (puVar7 == (undefined *)0x0) {
    local_a8 = 0xe4d0;
    local_a4 = 0x627;
    puVar12 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  puVar11 = *(undefined4 **)(puVar7 + 0xc);
  *puVar11 = puVar3;
  puVar11[1] = puVar2;
  puVar11[2] = puVar4;
  iVar5 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e554/*=bak_acc*/,puVar7);
  if (iVar5 < 0) {
    puVar10 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_a8 = 0xe4db;
    local_a4 = 0x627;
    local_ac = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e55c && *(int *)(DAT_0015da8c + 0x10) == DAT_0015e558
     ) {
    if (DAT_0015e560 == (undefined *)0x0) {
      puVar7 = (undefined *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dcd8/*=random*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      puVar7 = DAT_0015e560;
    }
  }
  else {
    puVar7 = (undefined *)FUN_000283f4(DAT_0015dcd8/*=random*/,&DAT_0015e558);
  }
  if (puVar7 == (undefined *)0x0) {
    local_a8 = 0xe4e5;
    local_a4 = 0x629;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar7,DAT_0015e564/*=uniform*/);
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe4e7;
    local_a4 = 0x629;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    local_58 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  local_58 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar4,DAT_0015d1bc,0);
  if (local_58 == 0) {
    local_a8 = 0xe4ea;
    local_a4 = 0x629;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e568/*=clr_probe_pos*/);
  if (puVar7 == (undefined *)0x0) {
    local_a8 = 0xe4f7;
    local_a4 = 0x62a;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    goto LAB_00065a30;
  }
  puVar4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar7,0);
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe4f9;
    local_a4 = 0x62a;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  puVar7 = (undefined *)PyNumber_Add(puVar4,local_58);
  if (puVar7 == (undefined *)0x0) {
    local_a8 = 0xe4fc;
    local_a4 = 0x62a;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e568/*=clr_probe_pos*/);
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe4ff;
    local_a4 = 0x62a;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    goto LAB_00065a30;
  }
  puVar2 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar4,1,0);
  if (puVar2 == (undefined *)0x0) {
    local_a8 = 0xe501;
    local_a4 = 0x62a;
    puVar12 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e56c/*=def_hmvz*/);
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe504;
    local_a4 = 0x62a;
    puVar12 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_60 = 0;
    goto LAB_00065a30;
  }
  local_60 = PyList_New(4);
  if (local_60 == 0) {
    puVar10 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    local_a8 = 0xe506;
    local_a4 = 0x62a;
    goto LAB_00065a30;
  }
  puVar11 = *(undefined4 **)(local_60 + 0xc);
  *puVar11 = puVar7;
  puVar11[1] = puVar2;
  puVar11[2] = puVar4;
  puVar2 = DAT_0015cc98;
  FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
  *(undefined **)(*(int *)(local_60 + 0xc) + 0xc) = puVar2;
  puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
  if (puVar3 == (undefined *)0x0) {
    local_a8 = 0xe51e;
    local_a4 = 0x62b;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    goto LAB_00065a30;
  }
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar3,DAT_0015e4f0/*=kin*/);
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe520;
    local_a4 = 0x62b;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_64 = 0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar3);
  local_64 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar4,DAT_0015e4f4/*=limits*/);
  if (local_64 == 0) {
    local_a8 = 0xe523;
    local_a4 = 0x62b;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6c0/*=check_reise*/);
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe530;
    local_a4 = 0x62c;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar7 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_64,0);
  if (puVar7 == (undefined *)0x0) {
    local_a8 = 0xe532;
    local_a4 = 0x62c;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar12 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar7,0);
  if (puVar12 == (undefined *)0x0) {
    local_a8 = 0xe534;
    local_a4 = 0x62c;
    puVar2 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  puVar7 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_64,0);
  if (puVar7 == (undefined *)0x0) {
    local_a8 = 0xe537;
    local_a4 = 0x62c;
    puVar2 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  local_b4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar7,1,0);
  if (local_b4 == (undefined *)0x0) {
    local_a8 = 0xe539;
    local_a4 = 0x62c;
    puVar2 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  puVar7 = (undefined *)PyObject_RichCompare(puVar12,local_b4,4);
  if (puVar7 == (undefined *)0x0) {
    local_a8 = 0xe53c;
    local_a4 = 0x62c;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    puVar2 = puVar7;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  FUN_00026bb0/*=Py_DECREF*/(local_b4);
  iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar7);
  if (iVar5 < 0) {
    local_a8 = 0xe53f;
    local_a4 = 0x62c;
    puVar10 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  if (iVar5 == 0) {
    FUN_00026bb0/*=Py_DECREF*/(puVar7);
    puVar7 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_64,1,0);
    if (puVar7 == (undefined *)0x0) {
      local_a8 = 0xe548;
      local_a4 = 0x62c;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    local_b4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar7,0,0);
    puVar10 = (undefined *)0x0;
    puVar2 = puVar10;
    puVar3 = puVar10;
    puVar8 = puVar10;
    puVar9 = puVar10;
    local_b0 = puVar10;
    local_ac = puVar10;
    local_a0 = puVar10;
    local_9c = puVar10;
    local_98 = puVar10;
    local_94 = puVar10;
    local_90 = puVar10;
    local_8c = puVar10;
    local_88 = puVar10;
    local_84 = puVar10;
    local_80 = puVar10;
    local_7c = puVar10;
    local_78 = puVar10;
    local_74 = puVar10;
    local_70 = puVar10;
    local_6c = puVar10;
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xe54a;
      local_a4 = 0x62c;
      puVar12 = puVar10;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar7);
    puVar7 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_64,1,0);
    if (puVar7 == (undefined *)0x0) {
      local_a8 = 0xe54d;
      local_a4 = 0x62c;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar12 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar7,1,0);
    if (puVar12 == (undefined *)0x0) {
      local_a8 = 0xe54f;
      local_a4 = 0x62c;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar7);
    puVar7 = (undefined *)PyObject_RichCompare(local_b4,puVar12,4);
    if (puVar7 == (undefined *)0x0) {
      local_a8 = 0xe552;
      local_a4 = 0x62c;
      puVar10 = (undefined *)0x0;
      puVar2 = puVar7;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_b4);
    FUN_00026bb0/*=Py_DECREF*/(puVar12);
    iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar7);
    if (iVar5 < 0) {
      local_a8 = 0xe555;
      local_a4 = 0x62c;
      local_b4 = (undefined *)0x0;
      puVar12 = puVar10;
      goto LAB_00065a30;
    }
    if (iVar5 != 0) goto LAB_0006682c;
    FUN_00026bb0/*=Py_DECREF*/();
    puVar7 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_64,2,0);
    if (puVar7 == (undefined *)0x0) {
      local_a8 = 0xe55e;
      local_a4 = 0x62c;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar12 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar7,0,0);
    if (puVar12 == (undefined *)0x0) {
      puVar10 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      local_a8 = 0xe560;
      local_a4 = 0x62c;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar7);
    puVar7 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_64,2,0);
    if (puVar7 == (undefined *)0x0) {
      local_a8 = 0xe563;
      local_a4 = 0x62c;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    local_b4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar7,1,0);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xe565;
      local_a4 = 0x62c;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar7);
    puVar2 = (undefined *)PyObject_RichCompare(puVar12,local_b4,4);
    if (puVar2 == (undefined *)0x0) {
      local_a8 = 0xe568;
      local_a4 = 0x62c;
      puVar7 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar12);
    FUN_00026bb0/*=Py_DECREF*/(local_b4);
    FUN_00027a8c/*=Py_INCREF*/(puVar2);
    FUN_00026bb0/*=Py_DECREF*/();
  }
  else {
LAB_0006682c:
    FUN_00027a8c/*=Py_INCREF*/(puVar7);
    FUN_00026bb0/*=Py_DECREF*/(puVar7);
    puVar2 = puVar7;
  }
  if (*(int *)(DAT_0015da8c + 0x14) == DAT_0015e574 && *(int *)(DAT_0015da8c + 0x10) == DAT_0015e570
     ) {
    if (DAT_0015e578 == (undefined *)0x0) {
      puVar7 = (undefined *)FUN_00026af0/*=__Pyx_GetModuleGlobalName*/(DAT_0015dd60/*=PR_ERR_CODE_NEED_RESET_XYZ*/);
    }
    else {
      FUN_00027a8c/*=Py_INCREF*/();
      puVar7 = DAT_0015e578;
    }
  }
  else {
    puVar7 = (undefined *)FUN_000283f4(DAT_0015dd60/*=PR_ERR_CODE_NEED_RESET_XYZ*/,&DAT_0015e570,&DAT_0015e578);
  }
  if (puVar7 == (undefined *)0x0) {
    local_a8 = 0xe56f;
    local_a4 = 0x62c;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(DAT_0015e57c/*=X_nohome:{} Y_nohome:{} Z_nohome:{}*/,DAT_0015dc74/*=format*/);
  if (puVar12 == (undefined *)0x0) {
    local_a8 = 0xe571;
    local_a4 = 0x62c;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  local_ac = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_64,0);
  if (local_ac == (undefined *)0x0) {
    local_a8 = 0xe57b;
    local_a4 = 0x62d;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_ac,0);
  if (puVar8 == (undefined *)0x0) {
    local_a8 = 0xe57d;
    local_a4 = 0x62d;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_ac);
  local_ac = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_64,0);
  if (local_ac == (undefined *)0x0) {
    local_a8 = 0xe580;
    local_a4 = 0x62d;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  local_b0 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_ac,1,0);
  if (local_b0 == (undefined *)0x0) {
    local_a8 = 0xe582;
    local_a4 = 0x62d;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_ac);
  local_ac = (undefined *)PyObject_RichCompare(puVar8,local_b0,4);
  if (local_ac == (undefined *)0x0) {
    local_a8 = 0xe585;
    local_a4 = 0x62d;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(local_b0);
  local_b0 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_64,1,0);
  if (local_b0 == (undefined *)0x0) {
    local_a8 = 0xe588;
    local_a4 = 0x62d;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_b0,0);
  if (puVar8 == (undefined *)0x0) {
    local_a8 = 0xe58a;
    local_a4 = 0x62d;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_b0);
  local_b0 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_64,1,0);
  if (local_b0 == (undefined *)0x0) {
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    local_a8 = 0xe58d;
    local_a4 = 0x62d;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar9 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_b0,1,0);
  if (puVar9 == (undefined *)0x0) {
    local_a8 = 0xe58f;
    local_a4 = 0x62d;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_b0);
  local_b0 = (undefined *)PyObject_RichCompare(puVar8,puVar9,4);
  if (local_b0 == (undefined *)0x0) {
    local_a8 = 0xe592;
    local_a4 = 0x62d;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(puVar9);
  puVar9 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_64,2,0);
  if (puVar9 == (undefined *)0x0) {
    local_a8 = 0xe595;
    local_a4 = 0x62d;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar9,0);
  if (puVar8 == (undefined *)0x0) {
    local_a8 = 0xe597;
    local_a4 = 0x62d;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar9);
  puVar9 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_64,2,0);
  if (puVar9 == (undefined *)0x0) {
    local_a8 = 0xe59a;
    local_a4 = 0x62d;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar10 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar9,1,0);
  if (puVar10 == (undefined *)0x0) {
    local_a8 = 0xe59c;
    local_a4 = 0x62d;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar9);
  puVar9 = (undefined *)PyObject_RichCompare(puVar8,puVar10,4);
  if (puVar9 == (undefined *)0x0) {
    local_a8 = 0xe59f;
    local_a4 = 0x62d;
    local_b4 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar12 + 4),&PyMethod_Type);
  puVar3 = puVar12;
  if (iVar5 == 0) {
    puVar10 = (undefined *)0x0;
    iVar5 = 0;
  }
  else {
    puVar10 = *(undefined **)(puVar12 + 0xc);
    if (puVar10 == (undefined *)0x0) {
      iVar5 = 0;
    }
    else {
      puVar3 = *(undefined **)(puVar12 + 8);
      FUN_00027a8c/*=Py_INCREF*/(puVar10);
      FUN_00027a8c/*=Py_INCREF*/(puVar3);
      iVar5 = 1;
      FUN_00026bb0/*=Py_DECREF*/(puVar12);
    }
  }
  uVar15 = *(undefined4 *)(puVar3 + 4);
  iVar13 = iVar5 + 3;
  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyFunction_Type);
  puVar12 = puVar3;
  if (iVar6 == 0) {
    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyCFunction_Type);
    if (((iVar6 != 0) || (iVar6 = PyType_IsSubtype(uVar15,&PyCFunction_Type), iVar6 != 0)) &&
       ((*(uint *)(*(int *)(puVar3 + 8) + 8) & 0xffffff8d) == 0x80)) {
      local_38[0] = local_ac;
      local_38[1] = local_b0;
      local_38[2] = puVar9;
      local_b4 = (undefined *)FUN_000260b8(puVar3,local_38 + -iVar5,iVar13);
      if (local_b4 == (undefined *)0x0) {
        local_a8 = 0xe5bc;
        local_a4 = 0x62c;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        local_7c = (undefined *)0x0;
        local_78 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        local_6c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      goto LAB_00066d74;
    }
    puVar8 = (undefined *)PyTuple_New(iVar13);
    if (puVar8 == (undefined *)0x0) {
      local_a8 = 0xe5c5;
      local_a4 = 0x62c;
      local_b4 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    if (puVar10 != (undefined *)0x0) {
      *(undefined **)(puVar8 + 0xc) = puVar10;
    }
    *(undefined **)(puVar8 + iVar5 * 4 + 0xc) = local_ac;
    *(undefined **)(puVar8 + iVar5 * 4 + 0x14) = puVar9;
    *(undefined **)(puVar8 + iVar5 * 4 + 0x10) = local_b0;
    local_b4 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar3,puVar8,0);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xe5d3;
      local_a4 = 0x62c;
      puVar10 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
  }
  else {
    local_38[0] = local_ac;
    local_38[1] = local_b0;
    local_38[2] = puVar9;
    local_b4 = (undefined *)FUN_0002e684(puVar3,local_38 + -iVar5,iVar13);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xe5b1;
      local_a4 = 0x62c;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      goto LAB_00065a30;
    }
LAB_00066d74:
    FUN_00027104/*=Py_XDECREF*/(puVar10);
    FUN_00026bb0/*=Py_DECREF*/(local_ac);
    FUN_00026bb0/*=Py_DECREF*/(local_b0);
    FUN_00026bb0/*=Py_DECREF*/(puVar9);
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar3);
  puVar12 = (undefined *)PyList_New(1);
  if (puVar12 == (undefined *)0x0) {
    local_a8 = 0xe5e0;
    local_a4 = 0x62c;
    puVar10 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  **(undefined4 **)(puVar12 + 0xc) = local_b4;
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar4 + 4),&PyMethod_Type);
  if (iVar5 == 0) {
    iVar5 = 0;
    local_b4 = (undefined *)0x0;
  }
  else {
    local_b4 = *(undefined **)(puVar4 + 0xc);
    if (local_b4 == (undefined *)0x0) {
      iVar5 = 0;
    }
    else {
      puVar10 = *(undefined **)(puVar4 + 8);
      FUN_00027a8c/*=Py_INCREF*/(local_b4);
      FUN_00027a8c/*=Py_INCREF*/(puVar10);
      iVar5 = 1;
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      puVar4 = puVar10;
    }
  }
  uVar15 = *(undefined4 *)(puVar4 + 4);
  iVar13 = iVar5 + 4;
  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyFunction_Type);
  if (iVar6 == 0) {
    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyCFunction_Type);
    if (((iVar6 != 0) || (iVar6 = PyType_IsSubtype(uVar15,&PyCFunction_Type), iVar6 != 0)) &&
       ((*(uint *)(*(int *)(puVar4 + 8) + 8) & 0xffffff8d) == 0x80)) {
      local_38[1] = DAT_0015dd60/*=PR_ERR_CODE_NEED_RESET_XYZ*/;
      local_38[0] = puVar2;
      local_38[2] = puVar7;
      local_38[3] = puVar12;
      iVar5 = FUN_000260b8(puVar4,local_38 + -iVar5,iVar13);
      if (iVar5 == 0) {
        local_a8 = 0xe5ff;
        local_a4 = 0x62c;
        puVar10 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        local_7c = (undefined *)0x0;
        local_78 = (undefined *)0x0;
        local_74 = (undefined *)0x0;
        local_70 = (undefined *)0x0;
        local_6c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      goto LAB_00067020;
    }
    puVar8 = (undefined *)PyTuple_New(iVar13);
    if (puVar8 == (undefined *)0x0) {
      local_a8 = 0xe608;
      local_a4 = 0x62c;
      puVar10 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    if (local_b4 != (undefined *)0x0) {
      *(undefined **)(puVar8 + 0xc) = local_b4;
    }
    *(undefined **)(puVar8 + iVar5 * 4 + 0xc) = puVar2;
    FUN_00027a8c/*=Py_INCREF*/(DAT_0015dd60/*=PR_ERR_CODE_NEED_RESET_XYZ*/);
    puVar2 = DAT_0015dd60/*=PR_ERR_CODE_NEED_RESET_XYZ*/;
    *(undefined **)(puVar8 + iVar5 * 4 + 0x18) = puVar12;
    *(undefined **)(puVar8 + iVar5 * 4 + 0x10) = puVar2;
    *(undefined **)(puVar8 + iVar5 * 4 + 0x14) = puVar7;
    iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar4,puVar8,0);
    if (iVar5 == 0) {
      local_a8 = 0xe619;
      local_a4 = 0x62c;
      puVar7 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
  }
  else {
    local_38[1] = DAT_0015dd60/*=PR_ERR_CODE_NEED_RESET_XYZ*/;
    local_38[0] = puVar2;
    local_38[2] = puVar7;
    local_38[3] = puVar12;
    iVar5 = FUN_0002e684(puVar4,local_38 + -iVar5,iVar13);
    if (iVar5 == 0) {
      local_a8 = 0xe5f4;
      local_a4 = 0x62c;
      puVar10 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      local_6c = (undefined *)0x0;
      goto LAB_00065a30;
    }
LAB_00067020:
    FUN_00027104/*=Py_XDECREF*/(local_b4);
    FUN_00026bb0/*=Py_DECREF*/(puVar2);
    FUN_00026bb0/*=Py_DECREF*/(puVar7);
    FUN_00026bb0/*=Py_DECREF*/(puVar12);
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  FUN_00026bb0/*=Py_DECREF*/(iVar5);
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dcdc/*=bed_mesh*/);
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe627;
    local_a4 = 0x630;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar4,DAT_0015e22c/*=get_mesh*/);
  if (puVar8 == (undefined *)0x0) {
    local_a8 = 0xe629;
    local_a4 = 0x630;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    local_6c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyMethod_Type);
  if ((iVar5 == 0) || (iVar5 = *(int *)(puVar8 + 0xc), iVar5 == 0)) {
    iVar5 = 0;
    local_6c = (undefined *)FUN_0004adcc(puVar8);
  }
  else {
    puVar2 = *(undefined **)(puVar8 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar5);
    FUN_00027a8c/*=Py_INCREF*/(puVar2);
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    local_6c = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar2,iVar5);
    puVar8 = puVar2;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  if (local_6c == (undefined *)0x0) {
    local_b0 = local_6c;
    local_ac = local_6c;
    local_b4 = local_6c;
    local_78 = local_6c;
    local_9c = local_6c;
    local_94 = local_6c;
    local_98 = local_6c;
    local_a0 = local_6c;
    local_8c = local_6c;
    local_90 = local_6c;
    local_88 = local_6c;
    local_80 = local_6c;
    local_84 = local_6c;
    local_7c = local_6c;
    local_74 = local_6c;
    local_70 = local_6c;
    local_a8 = 0xe638;
    local_a4 = 0x630;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  if (local_6c != &_Py_NoneStruct) {
    puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
    if (puVar8 == (undefined *)0x0) {
      local_a8 = 0xe650;
      local_a4 = 0x633;
      puVar7 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyMethod_Type);
    if ((iVar5 == 0) || (iVar5 = *(int *)(puVar8 + 0xc), iVar5 == 0)) {
      iVar5 = 0;
      iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e214/*=BED_MESH_CLEAR*/);
    }
    else {
      puVar2 = *(undefined **)(puVar8 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar5);
      FUN_00027a8c/*=Py_INCREF*/(puVar2);
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e214/*=BED_MESH_CLEAR*/);
      puVar8 = puVar2;
    }
    FUN_00027104/*=Py_XDECREF*/(iVar5);
    if (iVar6 == 0) {
      local_a8 = 0xe65e;
      local_a4 = 0x633;
      puVar7 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    FUN_00026bb0/*=Py_DECREF*/(iVar6);
  }
  puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dc80/*=heater*/);
  if (puVar3 == (undefined *)0x0) {
    local_a8 = 0xe673;
    local_a4 = 0x636;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar3,DAT_0015e580/*=smoothed_temp*/);
  if (puVar8 == (undefined *)0x0) {
    local_a8 = 0xe675;
    local_a4 = 0x636;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar3);
  puVar3 = (undefined *)PyObject_RichCompare(puVar8,local_50,5);
  if (puVar3 == (undefined *)0x0) {
    local_a8 = 59000;
    local_a4 = 0x636;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar3);
  if (iVar5 < 0) {
    puVar10 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_a8 = 0xe67a;
    local_a4 = 0x636;
    local_ac = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar3);
  if (iVar5 == 0) {
    puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
    if (puVar8 == (undefined *)0x0) {
      local_a8 = 0xe6c4;
      local_a4 = 0x63a;
      puVar7 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyMethod_Type);
    if ((iVar5 == 0) || (iVar5 = *(int *)(puVar8 + 0xc), iVar5 == 0)) {
      iVar5 = 0;
      iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e58c/*=M106 S0*/);
    }
    else {
      puVar2 = *(undefined **)(puVar8 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar5);
      FUN_00027a8c/*=Py_INCREF*/(puVar2);
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e58c/*=M106 S0*/);
      puVar8 = puVar2;
    }
    FUN_00027104/*=Py_XDECREF*/(iVar5);
    if (iVar6 == 0) {
      local_a8 = 0xe6d2;
      local_a4 = 0x63a;
      puVar7 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    FUN_00026bb0/*=Py_DECREF*/(iVar6);
    puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
    if (puVar8 == (undefined *)0x0) {
      local_a8 = 0xe6de;
      local_a4 = 0x63b;
      puVar7 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyMethod_Type);
    if ((iVar5 == 0) || (iVar5 = *(int *)(puVar8 + 0xc), iVar5 == 0)) {
      iVar5 = 0;
      iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e590/*=M106 P2 S0*/);
    }
    else {
      puVar2 = *(undefined **)(puVar8 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar5);
      FUN_00027a8c/*=Py_INCREF*/(puVar2);
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e590/*=M106 P2 S0*/);
      puVar8 = puVar2;
    }
    FUN_00027104/*=Py_XDECREF*/(iVar5);
    if (iVar6 == 0) {
      local_a8 = 0xe6ec;
      local_a4 = 0x63b;
      puVar7 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      goto LAB_00065a30;
    }
  }
  else {
    puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
    if (puVar8 == (undefined *)0x0) {
      local_a8 = 0xe685;
      local_a4 = 0x637;
      puVar7 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyMethod_Type);
    if ((iVar5 == 0) || (iVar5 = *(int *)(puVar8 + 0xc), iVar5 == 0)) {
      iVar5 = 0;
      iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e584/*=M106 S255*/);
    }
    else {
      puVar2 = *(undefined **)(puVar8 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar5);
      FUN_00027a8c/*=Py_INCREF*/(puVar2);
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e584/*=M106 S255*/);
      puVar8 = puVar2;
    }
    FUN_00027104/*=Py_XDECREF*/(iVar5);
    if (iVar6 == 0) {
      local_a8 = 0xe693;
      local_a4 = 0x637;
      puVar7 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    FUN_00026bb0/*=Py_DECREF*/(iVar6);
    puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
    if (puVar8 == (undefined *)0x0) {
      local_a8 = 0xe69f;
      local_a4 = 0x638;
      puVar7 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyMethod_Type);
    if ((iVar5 == 0) || (iVar5 = *(int *)(puVar8 + 0xc), iVar5 == 0)) {
      iVar5 = 0;
      iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e588/*=M106 P2 S255*/);
    }
    else {
      puVar2 = *(undefined **)(puVar8 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar5);
      FUN_00027a8c/*=Py_INCREF*/(puVar2);
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e588/*=M106 P2 S255*/);
      puVar8 = puVar2;
    }
    FUN_00027104/*=Py_XDECREF*/(iVar5);
    if (iVar6 == 0) {
      local_a8 = 0xe6ad;
      local_a4 = 0x638;
      puVar7 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      local_70 = (undefined *)0x0;
      goto LAB_00065a30;
    }
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(iVar6);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
  if (puVar8 == (undefined *)0x0) {
    local_a8 = 0xe6fa;
    local_a4 = 0x63c;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyMethod_Type);
  if ((iVar5 == 0) || (iVar5 = *(int *)(puVar8 + 0xc), iVar5 == 0)) {
    iVar5 = 0;
    iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e594/*=BOX_GO_TO_EXTRUDE_POS*/);
  }
  else {
    puVar2 = *(undefined **)(puVar8 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar5);
    FUN_00027a8c/*=Py_INCREF*/(puVar2);
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e594/*=BOX_GO_TO_EXTRUDE_POS*/);
    puVar8 = puVar2;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  if (iVar6 == 0) {
    local_a8 = 0xe708;
    local_a4 = 0x63c;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(iVar6);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
  puVar2 = DAT_0015e598/*=M104 S%d*/;
  if (puVar8 == (undefined *)0x0) {
    local_a8 = 0xe714;
    local_a4 = 0x63d;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  if (DAT_0015e598/*=M104 S%d*/ == &_Py_NoneStruct) {
LAB_00067db0:
    iVar5 = PyNumber_Remainder(puVar2,local_50);
  }
  else {
    iVar6 = *(int *)(local_50 + 4);
    iVar5 = FUN_00029378(*(undefined4 *)(iVar6 + 0x54),0x10000000);
    if ((iVar5 != 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyUnicode_Type), iVar5 == 0))
    goto LAB_00067db0;
    iVar5 = PyUnicode_Format(puVar2,local_50);
  }
  if (iVar5 == 0) {
    local_a8 = 0xe716;
    local_a4 = 0x63d;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyMethod_Type);
  if ((iVar6 == 0) || (iVar6 = *(int *)(puVar8 + 0xc), iVar6 == 0)) {
    iVar6 = 0;
    iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,iVar5);
  }
  else {
    puVar2 = *(undefined **)(puVar8 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar6);
    FUN_00027a8c/*=Py_INCREF*/(puVar2);
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar6,iVar5);
    puVar8 = puVar2;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar6);
  FUN_00026bb0/*=Py_DECREF*/(iVar5);
  if (iVar13 == 0) {
    local_a8 = 0xe725;
    local_a4 = 0x63d;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(iVar13);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
  if (puVar8 == (undefined *)0x0) {
    local_a8 = 0xe731;
    local_a4 = 0x63e;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar4 = (undefined *)FUN_0002a26c(local_50,DAT_0015ccc8,5,0);
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe733;
    local_a4 = 0x63e;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar12 = (undefined *)FUN_0002a030(local_50,DAT_0015ccc8,5,0);
  if (puVar12 == (undefined *)0x0) {
    local_a8 = 0xe735;
    local_a4 = 0x63e;
    puVar7 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar7 = (undefined *)PyTuple_New(2);
  if (puVar7 == (undefined *)0x0) {
    local_a8 = 0xe737;
    local_a4 = 0x63e;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  *(undefined **)(puVar7 + 0xc) = puVar4;
  *(undefined **)(puVar7 + 0x10) = puVar12;
  iVar5 = PyUnicode_Format(DAT_0015e59c/*=TEMPERATURE_WAIT SENSOR=extruder MINIMUM=%d MAXIMUM=%d*/,puVar7);
  if (iVar5 == 0) {
    local_a8 = 0xe73f;
    local_a4 = 0x63e;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyMethod_Type);
  if ((iVar6 == 0) || (iVar6 = *(int *)(puVar8 + 0xc), iVar6 == 0)) {
    iVar6 = 0;
    iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,iVar5);
  }
  else {
    puVar2 = *(undefined **)(puVar8 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar6);
    FUN_00027a8c/*=Py_INCREF*/(puVar2);
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar6,iVar5);
    puVar8 = puVar2;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar6);
  FUN_00026bb0/*=Py_DECREF*/(iVar5);
  if (iVar13 == 0) {
    local_a8 = 0xe74f;
    local_a4 = 0x63e;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(iVar13);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
  if (puVar8 == (undefined *)0x0) {
    local_a8 = 0xe75b;
    local_a4 = 0x63f;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyMethod_Type);
  if ((iVar5 == 0) || (iVar5 = *(int *)(puVar8 + 0xc), iVar5 == 0)) {
    iVar5 = 0;
    iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e58c/*=M106 S0*/);
  }
  else {
    puVar2 = *(undefined **)(puVar8 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar5);
    FUN_00027a8c/*=Py_INCREF*/(puVar2);
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e58c/*=M106 S0*/);
    puVar8 = puVar2;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  if (iVar6 == 0) {
    local_a8 = 0xe769;
    local_a4 = 0x63f;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(iVar6);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
  if (puVar8 == (undefined *)0x0) {
    local_a8 = 0xe775;
    local_a4 = 0x640;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyMethod_Type);
  if ((iVar5 == 0) || (iVar5 = *(int *)(puVar8 + 0xc), iVar5 == 0)) {
    iVar5 = 0;
    iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e590/*=M106 P2 S0*/);
  }
  else {
    puVar2 = *(undefined **)(puVar8 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar5);
    FUN_00027a8c/*=Py_INCREF*/(puVar2);
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e590/*=M106 P2 S0*/);
    puVar8 = puVar2;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  if (iVar6 == 0) {
    local_a8 = 0xe783;
    local_a4 = 0x640;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(iVar6);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
  if (puVar8 == (undefined *)0x0) {
    local_a8 = 0xe78f;
    local_a4 = 0x641;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyMethod_Type);
  if ((iVar5 == 0) || (iVar5 = *(int *)(puVar8 + 0xc), iVar5 == 0)) {
    iVar5 = 0;
    iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e5a0/*=BOX_NOZZLE_CLEAN*/);
  }
  else {
    puVar2 = *(undefined **)(puVar8 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar5);
    FUN_00027a8c/*=Py_INCREF*/(puVar2);
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e5a0/*=BOX_NOZZLE_CLEAN*/);
    puVar8 = puVar2;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  if (iVar6 == 0) {
    local_a8 = 0xe79d;
    local_a4 = 0x641;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(iVar6);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
  if (puVar8 == (undefined *)0x0) {
    local_a8 = 0xe7a9;
    local_a4 = 0x642;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyMethod_Type);
  if ((iVar5 == 0) || (iVar5 = *(int *)(puVar8 + 0xc), iVar5 == 0)) {
    iVar5 = 0;
    iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar8,DAT_0015e5a4/*=SET_LIMITS*/);
  }
  else {
    puVar2 = *(undefined **)(puVar8 + 8);
    FUN_00027a8c/*=Py_INCREF*/(iVar5);
    FUN_00027a8c/*=Py_INCREF*/(puVar2);
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e5a4/*=SET_LIMITS*/);
    puVar8 = puVar2;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar5);
  if (iVar6 == 0) {
    local_a8 = 0xe7b7;
    local_a4 = 0x642;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    local_70 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(iVar6);
  local_70 = (undefined *)PyList_New(0);
  if (local_70 == (undefined *)0x0) {
    local_a8 = 0xe7c3;
    local_a4 = 0x644;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd00/*=gcode*/);
  if (puVar8 == (undefined *)0x0) {
    local_a8 = 0xe7cf;
    local_a4 = 0x645;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar8,DAT_0015e494/*=create_gcode_command*/);
  if (puVar12 == (undefined *)0x0) {
    local_a8 = 0xe7d1;
    local_a4 = 0x645;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)PyDict_New();
  if (puVar8 == (undefined *)0x0) {
    local_a8 = 0xe7d4;
    local_a4 = 0x645;
    puVar7 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
  if (puVar7 == (undefined *)0x0) {
    local_a8 = 0xe7d6;
    local_a4 = 0x645;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar7,DAT_0015cd60/*=speed*/);
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe7d8;
    local_a4 = 0x645;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  puVar2 = DAT_0015e498/*=%.3f*/;
  if (DAT_0015e498/*=%.3f*/ == &_Py_NoneStruct) {
LAB_00067e80:
    puVar7 = (undefined *)PyNumber_Remainder(puVar2,puVar4);
  }
  else {
    iVar6 = *(int *)(puVar4 + 4);
    iVar5 = FUN_00029378(*(undefined4 *)(iVar6 + 0x54),0x10000000);
    if ((iVar5 != 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyUnicode_Type), iVar5 == 0))
    goto LAB_00067e80;
    puVar7 = (undefined *)PyUnicode_Format(puVar2,puVar4);
  }
  if (puVar7 == (undefined *)0x0) {
    local_a8 = 0xe7db;
    local_a4 = 0x645;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  iVar5 = PyDict_SetItem(puVar8,DAT_0015e49c/*=PROBE_SPEED*/,puVar7);
  if (iVar5 < 0) {
    puVar10 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_a8 = 0xe7de;
    local_a4 = 0x645;
    local_ac = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
  if (puVar7 == (undefined *)0x0) {
    local_a8 = 0xe7e0;
    local_a4 = 0x645;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar7,DAT_0015e4a0/*=lift_speed*/);
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe7e2;
    local_a4 = 0x645;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  puVar2 = DAT_0015e498/*=%.3f*/;
  if (DAT_0015e498/*=%.3f*/ == &_Py_NoneStruct) {
LAB_00067e90:
    puVar7 = (undefined *)PyNumber_Remainder(puVar2,puVar4);
  }
  else {
    iVar6 = *(int *)(puVar4 + 4);
    iVar5 = FUN_00029378(*(undefined4 *)(iVar6 + 0x54),0x10000000);
    if ((iVar5 != 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyUnicode_Type), iVar5 == 0))
    goto LAB_00067e90;
    puVar7 = (undefined *)PyUnicode_Format(puVar2,puVar4);
  }
  if (puVar7 == (undefined *)0x0) {
    local_a8 = 0xe7e5;
    local_a4 = 0x645;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  iVar5 = PyDict_SetItem(puVar8,DAT_0015e4a4/*=LIFT_SPEED*/,puVar7);
  if (iVar5 < 0) {
    local_a8 = 0xe7e8;
    local_a4 = 0x645;
    puVar10 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  iVar5 = PyDict_SetItem(puVar8,DAT_0015e4ac/*=SAMPLES*/,DAT_0015e4a8/*=1*/);
  if (iVar5 < 0) {
    puVar10 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_a8 = 0xe7ea;
    local_a4 = 0x645;
    local_ac = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    local_78 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_7c = (undefined *)0x0;
    local_74 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar12 + 4),&PyMethod_Type);
  puVar2 = puVar12;
  if (iVar5 == 0) {
    puVar7 = (undefined *)0x0;
    iVar5 = 0;
  }
  else {
    puVar7 = *(undefined **)(puVar12 + 0xc);
    if (puVar7 == (undefined *)0x0) {
      iVar5 = 0;
    }
    else {
      puVar2 = *(undefined **)(puVar12 + 8);
      FUN_00027a8c/*=Py_INCREF*/(puVar7);
      FUN_00027a8c/*=Py_INCREF*/(puVar2);
      iVar5 = 1;
      FUN_00026bb0/*=Py_DECREF*/(puVar12);
    }
  }
  iVar13 = iVar5 + 3;
  uVar15 = *(undefined4 *)(puVar2 + 4);
  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyFunction_Type);
  puVar12 = puVar2;
  if (iVar6 == 0) {
    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyCFunction_Type);
    if (((iVar6 != 0) || (iVar6 = PyType_IsSubtype(uVar15,&PyCFunction_Type), iVar6 != 0)) &&
       ((*(uint *)(*(int *)(puVar2 + 8) + 8) & 0xffffff8d) == 0x80)) {
      local_38[0] = DAT_0015e4b0/*=PROBE*/;
      local_38[1] = local_38[0];
      local_38[2] = puVar8;
      local_74 = (undefined *)FUN_000260b8(puVar2,local_38 + -iVar5,iVar13);
      if (local_74 == (undefined *)0x0) {
        local_a8 = 0xe803;
        local_a4 = 0x645;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        local_7c = (undefined *)0x0;
        local_78 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      goto LAB_00067fec;
    }
    puVar4 = (undefined *)PyTuple_New(iVar13);
    if (puVar4 == (undefined *)0x0) {
      local_a8 = 0xe80a;
      local_a4 = 0x645;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      local_74 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    if (puVar7 != (undefined *)0x0) {
      *(undefined **)(puVar4 + 0xc) = puVar7;
    }
    FUN_00027a8c/*=Py_INCREF*/(DAT_0015e4b0/*=PROBE*/);
    *(undefined **)(puVar4 + iVar5 * 4 + 0xc) = DAT_0015e4b0/*=PROBE*/;
    FUN_00027a8c/*=Py_INCREF*/();
    puVar7 = DAT_0015e4b0/*=PROBE*/;
    *(undefined **)(puVar4 + iVar5 * 4 + 0x14) = puVar8;
    *(undefined **)(puVar4 + iVar5 * 4 + 0x10) = puVar7;
    local_74 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar2,puVar4,0);
    if (local_74 == (undefined *)0x0) {
      local_a8 = 0xe818;
      local_a4 = 0x645;
      puVar7 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      goto LAB_00065a30;
    }
  }
  else {
    local_38[0] = DAT_0015e4b0/*=PROBE*/;
    local_38[1] = local_38[0];
    local_38[2] = puVar8;
    local_74 = (undefined *)FUN_0002e684(puVar2,local_38 + -iVar5,iVar13);
    if (local_74 == (undefined *)0x0) {
      local_a8 = 0xe7fa;
      local_a4 = 0x645;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
      goto LAB_00065a30;
    }
LAB_00067fec:
    FUN_00027104/*=Py_XDECREF*/(puVar7);
    puVar4 = puVar8;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  FUN_00026bb0/*=Py_DECREF*/(puVar2);
  local_7c = (undefined *)PyList_New(0);
  puVar3 = local_7c;
  if (local_7c == (undefined *)0x0) {
    local_a8 = 0xe827;
    local_a4 = 0x646;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = local_7c;
    puVar2 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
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
  }
  else {
    puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
    if (puVar12 == (undefined *)0x0) {
      local_a8 = 0xe829;
      local_a4 = 0x646;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
    }
    else {
      puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar12,DAT_0015e50c/*=tri_hold*/);
      if (puVar4 != (undefined *)0x0) {
        FUN_00026bb0/*=Py_DECREF*/(puVar12);
        uVar15 = *(undefined4 *)(puVar4 + 4);
        iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyList_Type);
        if ((iVar5 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyTuple_Type), iVar5 == 0)) {
          puVar12 = (undefined *)PyObject_GetIter(puVar4);
          if (puVar12 == (undefined *)0x0) {
            local_a8 = 0xe832;
            local_a4 = 0x646;
            puVar10 = (undefined *)0x0;
            local_b4 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            puVar2 = (undefined *)0x0;
            puVar8 = (undefined *)0x0;
            puVar9 = (undefined *)0x0;
            local_b0 = (undefined *)0x0;
            local_ac = (undefined *)0x0;
            local_a0 = (undefined *)0x0;
            local_9c = (undefined *)0x0;
            local_98 = (undefined *)0x0;
            local_94 = (undefined *)0x0;
            local_90 = (undefined *)0x0;
            local_8c = (undefined *)0x0;
            local_88 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_80 = (undefined *)0x0;
            local_7c = (undefined *)0x0;
            local_78 = (undefined *)0x0;
            goto LAB_00065a30;
          }
          pcVar14 = *(code **)(*(int *)(puVar12 + 4) + 0x70);
          if (pcVar14 == (code *)0x0) {
            local_a8 = 0xe834;
            local_a4 = 0x646;
            puVar10 = (undefined *)0x0;
            local_b4 = (undefined *)0x0;
            puVar7 = (undefined *)0x0;
            puVar2 = (undefined *)0x0;
            puVar8 = (undefined *)0x0;
            puVar9 = (undefined *)0x0;
            local_b0 = (undefined *)0x0;
            local_ac = (undefined *)0x0;
            local_a0 = (undefined *)0x0;
            local_9c = (undefined *)0x0;
            local_98 = (undefined *)0x0;
            local_94 = (undefined *)0x0;
            local_90 = (undefined *)0x0;
            local_8c = (undefined *)0x0;
            local_88 = (undefined *)0x0;
            local_84 = (undefined *)0x0;
            local_80 = (undefined *)0x0;
            local_7c = (undefined *)0x0;
            local_78 = (undefined *)0x0;
            goto LAB_00065a30;
          }
          iVar5 = -1;
        }
        else {
          pcVar14 = (code *)0x0;
          iVar5 = 0;
          FUN_00027a8c/*=Py_INCREF*/(puVar4);
          puVar12 = puVar4;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar4);
        local_78 = (undefined *)0x0;
LAB_000680c0:
        if (pcVar14 == (code *)0x0) {
          iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar12 + 4),&PyList_Type);
          if (iVar6 == 0) {
            if (*(int *)(puVar12 + 8) <= iVar5) goto LAB_000681f8;
            puVar2 = *(undefined **)(puVar12 + iVar5 * 4 + 0xc);
          }
          else {
            if (*(int *)(puVar12 + 8) <= iVar5) goto LAB_000681f8;
            puVar2 = *(undefined **)(*(int *)(puVar12 + 0xc) + iVar5 * 4);
          }
          iVar5 = iVar5 + 1;
          FUN_00027a8c/*=Py_INCREF*/(puVar2);
        }
        else {
          puVar2 = (undefined *)(*pcVar14)(puVar12);
          if (puVar2 == (undefined *)0x0) {
            iVar5 = PyErr_Occurred();
            if (iVar5 == 0) goto LAB_000681f8;
            iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
            if (iVar5 == 0) {
              local_a8 = 0xe850;
              local_a4 = 0x646;
              puVar4 = (undefined *)0x0;
              puVar10 = (undefined *)0x0;
              local_b4 = (undefined *)0x0;
              puVar7 = (undefined *)0x0;
              puVar2 = (undefined *)0x0;
              puVar8 = (undefined *)0x0;
              puVar9 = (undefined *)0x0;
              local_b0 = (undefined *)0x0;
              local_ac = (undefined *)0x0;
              local_a0 = (undefined *)0x0;
              local_9c = (undefined *)0x0;
              local_98 = (undefined *)0x0;
              local_94 = (undefined *)0x0;
              local_90 = (undefined *)0x0;
              local_8c = (undefined *)0x0;
              local_88 = (undefined *)0x0;
              local_84 = (undefined *)0x0;
              local_80 = (undefined *)0x0;
              local_7c = (undefined *)0x0;
              goto LAB_00065a30;
            }
            PyErr_Clear();
LAB_000681f8:
            FUN_00026bb0/*=Py_DECREF*/(puVar12);
            puVar3 = (undefined *)PyList_New(0);
            if (puVar3 == (undefined *)0x0) {
              local_a8 = 0xe865;
              local_a4 = 0x647;
              puVar4 = (undefined *)0x0;
              puVar10 = (undefined *)0x0;
              local_b4 = (undefined *)0x0;
              puVar12 = (undefined *)0x0;
              puVar7 = (undefined *)0x0;
              puVar2 = (undefined *)0x0;
              puVar8 = (undefined *)0x0;
              puVar9 = (undefined *)0x0;
              local_b0 = (undefined *)0x0;
              local_ac = (undefined *)0x0;
              local_a0 = (undefined *)0x0;
              local_9c = (undefined *)0x0;
              local_98 = (undefined *)0x0;
              local_94 = (undefined *)0x0;
              local_90 = (undefined *)0x0;
              local_8c = (undefined *)0x0;
              local_88 = (undefined *)0x0;
              local_84 = (undefined *)0x0;
              local_80 = (undefined *)0x0;
              goto LAB_00065a30;
            }
            puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
            if (puVar12 == (undefined *)0x0) {
              local_a8 = 0xe867;
              local_a4 = 0x647;
              puVar4 = (undefined *)0x0;
              puVar10 = (undefined *)0x0;
              local_b4 = (undefined *)0x0;
              puVar7 = (undefined *)0x0;
              puVar2 = (undefined *)0x0;
              puVar8 = (undefined *)0x0;
              puVar9 = (undefined *)0x0;
              local_b0 = (undefined *)0x0;
              local_ac = (undefined *)0x0;
              local_a0 = (undefined *)0x0;
              local_9c = (undefined *)0x0;
              local_98 = (undefined *)0x0;
              local_94 = (undefined *)0x0;
              local_90 = (undefined *)0x0;
              local_8c = (undefined *)0x0;
              local_88 = (undefined *)0x0;
              local_84 = (undefined *)0x0;
              local_80 = (undefined *)0x0;
              goto LAB_00065a30;
            }
            puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar12,DAT_0015e50c/*=tri_hold*/);
            if (puVar4 == (undefined *)0x0) {
              local_a8 = 0xe869;
              local_a4 = 0x647;
              puVar10 = (undefined *)0x0;
              local_b4 = (undefined *)0x0;
              puVar7 = (undefined *)0x0;
              puVar2 = (undefined *)0x0;
              puVar8 = (undefined *)0x0;
              puVar9 = (undefined *)0x0;
              local_b0 = (undefined *)0x0;
              local_ac = (undefined *)0x0;
              local_a0 = (undefined *)0x0;
              local_9c = (undefined *)0x0;
              local_98 = (undefined *)0x0;
              local_94 = (undefined *)0x0;
              local_90 = (undefined *)0x0;
              local_8c = (undefined *)0x0;
              local_88 = (undefined *)0x0;
              local_84 = (undefined *)0x0;
              local_80 = (undefined *)0x0;
              goto LAB_00065a30;
            }
            FUN_00026bb0/*=Py_DECREF*/(puVar12);
            uVar15 = *(undefined4 *)(puVar4 + 4);
            iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyList_Type);
            if ((iVar5 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyTuple_Type), iVar5 == 0)) {
              puVar12 = (undefined *)PyObject_GetIter(puVar4);
              if (puVar12 == (undefined *)0x0) {
                local_a8 = 0xe870;
                local_a4 = 0x647;
                puVar10 = (undefined *)0x0;
                local_b4 = (undefined *)0x0;
                puVar7 = (undefined *)0x0;
                puVar2 = (undefined *)0x0;
                puVar8 = (undefined *)0x0;
                puVar9 = (undefined *)0x0;
                local_b0 = (undefined *)0x0;
                local_ac = (undefined *)0x0;
                local_a0 = (undefined *)0x0;
                local_9c = (undefined *)0x0;
                local_98 = (undefined *)0x0;
                local_94 = (undefined *)0x0;
                local_90 = (undefined *)0x0;
                local_8c = (undefined *)0x0;
                local_88 = (undefined *)0x0;
                local_84 = (undefined *)0x0;
                local_80 = (undefined *)0x0;
                goto LAB_00065a30;
              }
              pcVar14 = *(code **)(*(int *)(puVar12 + 4) + 0x70);
              if (pcVar14 == (code *)0x0) {
                local_a8 = 0xe872;
                local_a4 = 0x647;
                puVar10 = (undefined *)0x0;
                local_b4 = (undefined *)0x0;
                puVar7 = (undefined *)0x0;
                puVar2 = (undefined *)0x0;
                puVar8 = (undefined *)0x0;
                puVar9 = (undefined *)0x0;
                local_b0 = (undefined *)0x0;
                local_ac = (undefined *)0x0;
                local_a0 = (undefined *)0x0;
                local_9c = (undefined *)0x0;
                local_98 = (undefined *)0x0;
                local_94 = (undefined *)0x0;
                local_90 = (undefined *)0x0;
                local_8c = (undefined *)0x0;
                local_88 = (undefined *)0x0;
                local_84 = (undefined *)0x0;
                local_80 = (undefined *)0x0;
                goto LAB_00065a30;
              }
              iVar5 = -1;
            }
            else {
              pcVar14 = (code *)0x0;
              iVar5 = 0;
              FUN_00027a8c/*=Py_INCREF*/(puVar4);
              puVar12 = puVar4;
            }
            FUN_00026bb0/*=Py_DECREF*/(puVar4);
            goto LAB_000682a4;
          }
        }
        FUN_00027104/*=Py_XDECREF*/(local_78);
        iVar6 = FUN_00027f04(local_7c,puVar2);
        local_78 = puVar2;
        if (iVar6 != 0) goto code_r0x0006811c;
        goto LAB_000680c0;
      }
      local_a8 = 0xe82b;
      local_a4 = 0x646;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      local_7c = (undefined *)0x0;
      local_78 = (undefined *)0x0;
    }
  }
  goto LAB_00065a30;
LAB_000682a4:
  if (pcVar14 == (code *)0x0) {
    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar12 + 4),&PyList_Type);
    if (iVar6 == 0) {
      if (*(int *)(puVar12 + 8) <= iVar5) goto LAB_000683ec;
      puVar2 = *(undefined **)(puVar12 + iVar5 * 4 + 0xc);
    }
    else {
      if (*(int *)(puVar12 + 8) <= iVar5) goto LAB_000683ec;
      puVar2 = *(undefined **)(*(int *)(puVar12 + 0xc) + iVar5 * 4);
    }
    iVar5 = iVar5 + 1;
    FUN_00027a8c/*=Py_INCREF*/(puVar2);
  }
  else {
    puVar2 = (undefined *)(*pcVar14)(puVar12);
    if (puVar2 == (undefined *)0x0) {
      iVar5 = PyErr_Occurred();
      if (iVar5 == 0) goto LAB_000683ec;
      iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
      if (iVar5 == 0) {
        local_a8 = 0xe88e;
        local_a4 = 0x647;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      PyErr_Clear();
LAB_000683ec:
      FUN_00026bb0/*=Py_DECREF*/(puVar12);
      puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
      if (puVar12 == (undefined *)0x0) {
        local_a8 = 0xe8a2;
        local_a4 = 0x647;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar5 = FUN_000265b0/*=__Pyx_SetAttrStr*/(puVar12,DAT_0015e50c/*=tri_hold*/,puVar3);
      if (iVar5 < 0) {
        puVar10 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_a8 = 0xe8a4;
        local_a4 = 0x647;
        local_ac = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar3);
      FUN_00026bb0/*=Py_DECREF*/(puVar12);
      iVar5 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e5ac/*=isCalibrateFlg*/,&_Py_TrueStruct);
      if (iVar5 < 0) {
        puVar10 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_a8 = 0xe8af;
        local_a4 = 0x649;
        local_ac = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6d4/*=gcode_move*/);
      if (puVar3 == (undefined *)0x0) {
        local_a8 = 0xe8b8;
        local_a4 = 0x64b;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar4 = (undefined *)FUN_00027cb4(local_60,0,2);
      if (puVar4 == (undefined *)0x0) {
        local_a8 = 0xe8ba;
        local_a4 = 0x64b;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e56c/*=def_hmvz*/);
      if (puVar8 == (undefined *)0x0) {
        local_a8 = 0xe8bc;
        local_a4 = 0x64b;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar7 = (undefined *)PyList_New(1);
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xe8be;
        local_a4 = 0x64b;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      **(undefined4 **)(puVar7 + 0xc) = puVar8;
      puVar8 = (undefined *)PyNumber_Add(puVar4,puVar7);
      if (puVar8 == (undefined *)0x0) {
        local_a8 = 0xe8c3;
        local_a4 = 0x64b;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
      FUN_00026bb0/*=Py_DECREF*/(puVar7);
      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5b0/*=rdy_sped*/);
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xe8c7;
        local_a4 = 0x64b;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar3 + 4),&PyMethod_Type);
      puVar12 = puVar3;
      if (iVar5 == 0) {
        puVar4 = (undefined *)0x0;
        iVar5 = 0;
      }
      else {
        puVar4 = *(undefined **)(puVar3 + 0xc);
        if (puVar4 == (undefined *)0x0) {
          iVar5 = 0;
        }
        else {
          puVar12 = *(undefined **)(puVar3 + 8);
          FUN_00027a8c/*=Py_INCREF*/(puVar4);
          FUN_00027a8c/*=Py_INCREF*/(puVar12);
          iVar5 = 1;
          FUN_00026bb0/*=Py_DECREF*/(puVar3);
        }
      }
      uVar15 = *(undefined4 *)(puVar12 + 4);
      iVar13 = iVar5 + 2;
      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyFunction_Type);
      puVar3 = puVar12;
      if (iVar6 == 0) {
        iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyCFunction_Type);
        if (((iVar6 != 0) || (iVar6 = PyType_IsSubtype(uVar15,&PyCFunction_Type), iVar6 != 0)) &&
           ((*(uint *)(*(int *)(puVar12 + 8) + 8) & 0xffffff8d) == 0x80)) {
          local_38[0] = puVar8;
          local_38[1] = puVar7;
          iVar5 = FUN_000260b8(puVar12,local_38 + -iVar5,iVar13);
          if (iVar5 != 0) goto LAB_0006882c;
          local_a8 = 0xe8e2;
          local_a4 = 0x64b;
          puVar10 = (undefined *)0x0;
          local_b4 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          puVar2 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (undefined *)0x0;
          local_9c = (undefined *)0x0;
          local_98 = (undefined *)0x0;
          local_94 = (undefined *)0x0;
          local_90 = (undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          goto LAB_00065a30;
        }
        puVar2 = (undefined *)PyTuple_New(iVar13);
        if (puVar2 == (undefined *)0x0) {
          local_a8 = 0xe8ea;
          local_a4 = 0x64b;
          puVar10 = (undefined *)0x0;
          local_b4 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (undefined *)0x0;
          local_9c = (undefined *)0x0;
          local_98 = (undefined *)0x0;
          local_94 = (undefined *)0x0;
          local_90 = (undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          goto LAB_00065a30;
        }
        if (puVar4 != (undefined *)0x0) {
          *(undefined **)(puVar2 + 0xc) = puVar4;
        }
        *(undefined **)(puVar2 + iVar5 * 4 + 0xc) = puVar8;
        *(undefined **)(puVar2 + iVar5 * 4 + 0x10) = puVar7;
        iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar12,puVar2,0);
        if (iVar5 == 0) {
          local_a8 = 0xe8f5;
          local_a4 = 0x64b;
          puVar4 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_b4 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (undefined *)0x0;
          local_9c = (undefined *)0x0;
          local_98 = (undefined *)0x0;
          local_94 = (undefined *)0x0;
          local_90 = (undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          goto LAB_00065a30;
        }
      }
      else {
        local_38[0] = puVar8;
        local_38[1] = puVar7;
        iVar5 = FUN_0002e684(puVar12,local_38 + -iVar5,iVar13);
        if (iVar5 == 0) {
          local_a8 = 0xe8d8;
          local_a4 = 0x64b;
          puVar10 = (undefined *)0x0;
          local_b4 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          puVar2 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (undefined *)0x0;
          local_9c = (undefined *)0x0;
          local_98 = (undefined *)0x0;
          local_94 = (undefined *)0x0;
          local_90 = (undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_88 = (undefined *)0x0;
          local_84 = (undefined *)0x0;
          local_80 = (undefined *)0x0;
          goto LAB_00065a30;
        }
LAB_0006882c:
        FUN_00027104/*=Py_XDECREF*/(puVar4);
        FUN_00026bb0/*=Py_DECREF*/(puVar8);
        puVar2 = puVar7;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar2);
      FUN_00026bb0/*=Py_DECREF*/(puVar12);
      FUN_00026bb0/*=Py_DECREF*/(iVar5);
      puVar12 = DAT_0015cc98;
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
      puVar3 = (undefined *)PyList_New(2);
      uVar15 = DAT_0015cca0;
      if (puVar3 == (undefined *)0x0) {
        local_a8 = 0xe905;
        local_a4 = 0x64c;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015cca0);
      **(undefined4 **)(puVar3 + 0xc) = uVar15;
      puVar2 = DAT_0015cc98;
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
      *(undefined **)(*(int *)(puVar3 + 0xc) + 4) = puVar2;
      puVar2 = (undefined *)PyList_New(2);
      uVar15 = DAT_0015dbb4;
      if (puVar2 == (undefined *)0x0) {
        local_a8 = 0xe90d;
        local_a4 = 0x64c;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015dbb4);
      **(undefined4 **)(puVar2 + 0xc) = uVar15;
      puVar7 = DAT_0015cc98;
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
      *(undefined **)(*(int *)(puVar2 + 0xc) + 4) = puVar7;
      puVar7 = (undefined *)PyList_New(2);
      uVar15 = DAT_0015dbbc;
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xe915;
        local_a4 = 0x64c;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015dbbc);
      **(undefined4 **)(puVar7 + 0xc) = uVar15;
      puVar4 = DAT_0015cc98;
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015cc98);
      *(undefined **)(*(int *)(puVar7 + 0xc) + 4) = puVar4;
      puVar10 = (undefined *)PyList_New(3);
      if (puVar10 == (undefined *)0x0) {
        local_a8 = 0xe91d;
        local_a4 = 0x64c;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        local_88 = (undefined *)0x0;
        local_84 = (undefined *)0x0;
        local_80 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar11 = *(undefined4 **)(puVar10 + 0xc);
      puVar11[1] = puVar2;
      puVar11[2] = puVar7;
      *puVar11 = puVar3;
      FUN_00027a8c/*=Py_INCREF*/();
      FUN_00026bb0/*=Py_DECREF*/(puVar10);
      local_b0 = (undefined *)0x0;
      local_54 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      goto LAB_0006896c;
    }
  }
  FUN_00027104/*=Py_XDECREF*/(local_78);
  puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5a8/*=clr_rhld*/);
  local_78 = puVar2;
  if (puVar4 == (undefined *)0x0) {
    local_a8 = 0xe896;
    local_a4 = 0x647;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar8 = (undefined *)PyNumber_Multiply(puVar2,puVar4);
  if (puVar8 == (undefined *)0x0) {
    local_a8 = 0xe898;
    local_a4 = 0x647;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_88 = (undefined *)0x0;
    local_84 = (undefined *)0x0;
    local_80 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyLong_Type);
  if (iVar6 == 0) {
    puVar4 = (undefined *)PyNumber_Long(puVar8);
    if (puVar4 == (undefined *)0x0) {
      local_a8 = 0xe89b;
      local_a4 = 0x647;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_88 = (undefined *)0x0;
      local_84 = (undefined *)0x0;
      local_80 = (undefined *)0x0;
      goto LAB_00065a30;
    }
  }
  else {
    FUN_00027a8c/*=Py_INCREF*/();
    puVar4 = puVar8;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  iVar6 = FUN_00027f04(puVar3,puVar4);
  if (iVar6 != 0) goto LAB_0006f670;
  FUN_00026bb0/*=Py_DECREF*/(puVar4);
  goto LAB_000682a4;
LAB_00069a10:
  if (pcVar14 == (code *)0x0) {
    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyList_Type);
    if (iVar6 == 0) {
      if (*(int *)(puVar8 + 8) <= iVar5) goto LAB_00069d30;
      local_54 = *(undefined **)(puVar8 + iVar5 * 4 + 0xc);
    }
    else {
      if (*(int *)(puVar8 + 8) <= iVar5) goto LAB_00069d30;
      local_54 = *(undefined **)(*(int *)(puVar8 + 0xc) + iVar5 * 4);
    }
    iVar5 = iVar5 + 1;
    FUN_00027a8c/*=Py_INCREF*/(local_54);
  }
  else {
    local_54 = (undefined *)(*pcVar14)(puVar8);
    if (local_54 == (undefined *)0x0) {
      iVar5 = PyErr_Occurred();
      if (iVar5 == 0) goto LAB_00069d30;
      iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
      if (iVar5 == 0) {
        local_a8 = 0xeb63;
        local_a4 = 0x660;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      PyErr_Clear();
LAB_00069d30:
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
      if (puVar9 == (undefined *)0x0) {
        local_a8 = 0xebe7;
        local_a4 = 0x666;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
      if ((iVar5 == 0) || (iVar5 = *(int *)(puVar9 + 0xc), iVar5 == 0)) {
        iVar5 = 0;
        iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,DAT_0015e5c8/*=M106 S127*/);
      }
      else {
        puVar2 = *(undefined **)(puVar9 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar5);
        FUN_00027a8c/*=Py_INCREF*/(puVar2);
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e5c8/*=M106 S127*/);
        puVar9 = puVar2;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar5);
      if (iVar6 == 0) {
        local_a8 = 0xebf5;
        local_a4 = 0x666;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      FUN_00026bb0/*=Py_DECREF*/(iVar6);
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
      if (puVar9 == (undefined *)0x0) {
        local_a8 = 0xec01;
        local_a4 = 0x667;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
      if ((iVar5 == 0) || (iVar5 = *(int *)(puVar9 + 0xc), iVar5 == 0)) {
        iVar5 = 0;
        iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,DAT_0015e588/*=M106 P2 S255*/);
      }
      else {
        puVar2 = *(undefined **)(puVar9 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar5);
        FUN_00027a8c/*=Py_INCREF*/(puVar2);
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e588/*=M106 P2 S255*/);
        puVar9 = puVar2;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar5);
      if (iVar6 == 0) {
        local_a8 = 0xec0f;
        local_a4 = 0x667;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      FUN_00026bb0/*=Py_DECREF*/(iVar6);
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
      if (puVar9 == (undefined *)0x0) {
        local_a8 = 0xec1b;
        local_a4 = 0x668;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar7 = (undefined *)FUN_0002a26c(local_50,DAT_0015d1b4,10,0);
      puVar2 = DAT_0015e5cc/*=M109 S%d*/;
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xec1d;
        local_a4 = 0x668;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      if (DAT_0015e5cc/*=M109 S%d*/ == &_Py_NoneStruct) {
LAB_0006a61c:
        iVar5 = PyNumber_Remainder(puVar2,puVar7);
      }
      else {
        iVar6 = *(int *)(puVar7 + 4);
        iVar5 = FUN_00029378(*(undefined4 *)(iVar6 + 0x54),0x10000000);
        if ((iVar5 != 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyUnicode_Type), iVar5 == 0))
        goto LAB_0006a61c;
        iVar5 = PyUnicode_Format(puVar2,puVar7);
      }
      if (iVar5 == 0) {
        local_a8 = 0xec1f;
        local_a4 = 0x668;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar7);
      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
      if ((iVar6 == 0) || (iVar6 = *(int *)(puVar9 + 0xc), iVar6 == 0)) {
        iVar6 = 0;
        iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,iVar5);
      }
      else {
        puVar2 = *(undefined **)(puVar9 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar6);
        FUN_00027a8c/*=Py_INCREF*/(puVar2);
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar6,iVar5);
        puVar9 = puVar2;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar6);
      FUN_00026bb0/*=Py_DECREF*/(iVar5);
      if (iVar13 == 0) {
        local_a8 = 0xec2f;
        local_a4 = 0x668;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      FUN_00026bb0/*=Py_DECREF*/(iVar13);
      puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6d4/*=gcode_move*/);
      if (puVar8 == (undefined *)0x0) {
        local_a8 = 0xec3b;
        local_a4 = 0x669;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar9 = (undefined *)FUN_0002d7f8(local_90,0);
      if (puVar9 == (undefined *)0x0) {
        local_a8 = 0xec3d;
        local_a4 = 0x669;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar12 = (undefined *)FUN_0002d7f8(local_90,1,0);
      if (puVar12 == (undefined *)0x0) {
        local_a8 = 0xec3f;
        local_a4 = 0x669;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e56c/*=def_hmvz*/);
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xec41;
        local_a4 = 0x669;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      local_b4 = (undefined *)PyList_New(3);
      if (local_b4 == (undefined *)0x0) {
        local_a8 = 0xec43;
        local_a4 = 0x669;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar11 = *(undefined4 **)(local_b4 + 0xc);
      *puVar11 = puVar9;
      puVar11[1] = puVar12;
      puVar11[2] = puVar7;
      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5b0/*=rdy_sped*/);
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xec4e;
        local_a4 = 0x669;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar12 = (undefined *)PyTuple_New(2);
      if (puVar12 == (undefined *)0x0) {
        local_a8 = 0xec50;
        local_a4 = 0x669;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      *(undefined **)(puVar12 + 0x10) = puVar7;
      *(undefined **)(puVar12 + 0xc) = local_b4;
      puVar7 = (undefined *)PyDict_New();
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xec58;
        local_a4 = 0x669;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar5 = PyDict_SetItem(puVar7,DAT_0015d6d0/*=wait*/,&_Py_FalseStruct);
      if (iVar5 < 0) {
        local_a8 = 0xec5a;
        local_a4 = 0x669;
        puVar10 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar5 = PyDict_SetItem(puVar7,DAT_0015d680/*=showlog*/,&_Py_FalseStruct);
      if (iVar5 < 0) {
        puVar10 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_a8 = 0xec5b;
        local_a4 = 0x669;
        local_ac = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar4 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar8,puVar12,puVar7);
      if (iVar5 == 0) {
        local_a8 = 0xec5c;
        local_a4 = 0x669;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      FUN_00026bb0/*=Py_DECREF*/(puVar12);
      FUN_00026bb0/*=Py_DECREF*/(puVar7);
      FUN_00026bb0/*=Py_DECREF*/(iVar5);
      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xec6a;
        local_a4 = 0x66a;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar7 + 4),&PyMethod_Type);
      if ((iVar5 == 0) || (iVar5 = *(int *)(puVar7 + 0xc), iVar5 == 0)) {
        iVar5 = 0;
        iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar7,DAT_0015e594/*=BOX_GO_TO_EXTRUDE_POS*/);
      }
      else {
        puVar2 = *(undefined **)(puVar7 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar5);
        FUN_00027a8c/*=Py_INCREF*/(puVar2);
        FUN_00026bb0/*=Py_DECREF*/(puVar7);
        iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e594/*=BOX_GO_TO_EXTRUDE_POS*/);
        puVar7 = puVar2;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar5);
      if (iVar6 == 0) {
        local_a8 = 0xec78;
        local_a4 = 0x66a;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar7);
      FUN_00026bb0/*=Py_DECREF*/(iVar6);
      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xec84;
        local_a4 = 0x66b;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar7 + 4),&PyMethod_Type);
      if ((iVar5 == 0) || (iVar5 = *(int *)(puVar7 + 0xc), iVar5 == 0)) {
        iVar5 = 0;
        iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar7,DAT_0015e5a4/*=SET_LIMITS*/);
      }
      else {
        puVar2 = *(undefined **)(puVar7 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar5);
        FUN_00027a8c/*=Py_INCREF*/(puVar2);
        FUN_00026bb0/*=Py_DECREF*/(puVar7);
        iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e5a4/*=SET_LIMITS*/);
        puVar7 = puVar2;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar5);
      if (iVar6 == 0) {
        local_a8 = 0xec92;
        local_a4 = 0x66b;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar7);
      FUN_00026bb0/*=Py_DECREF*/(iVar6);
      local_b4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5c0/*=clr_cnt*/);
      if (local_b4 == (undefined *)0x0) {
        local_a8 = 0xec9e;
        local_a4 = 0x66d;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      local_9c = (undefined *)PyNumber_TrueDivide(DAT_0015dbb8,local_b4);
      if (local_9c == (undefined *)0x0) {
        local_a8 = 0xeca0;
        local_a4 = 0x66d;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_b4);
      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5c0/*=clr_cnt*/);
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xecad;
        local_a4 = 0x66e;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      local_b4 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc04,puVar7);
      if (local_b4 == (undefined *)0x0) {
        local_a8 = 0xecaf;
        local_a4 = 0x66e;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar7);
      uVar15 = *(undefined4 *)(local_b4 + 4);
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyList_Type);
      if ((iVar5 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyTuple_Type), iVar5 == 0)) {
        puVar7 = (undefined *)PyObject_GetIter(local_b4);
        if (puVar7 == (undefined *)0x0) {
          local_a8 = 0xecb6;
          local_a4 = 0x66e;
          puVar4 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          puVar2 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          goto LAB_00065a30;
        }
        pcVar14 = *(code **)(*(int *)(puVar7 + 4) + 0x70);
        if (pcVar14 == (code *)0x0) {
          local_a8 = 0xecb8;
          local_a4 = 0x66e;
          puVar4 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          puVar2 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          goto LAB_00065a30;
        }
        iVar5 = -1;
      }
      else {
        pcVar14 = (code *)0x0;
        iVar5 = 0;
        FUN_00027a8c/*=Py_INCREF*/(local_b4);
        puVar7 = local_b4;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_b4);
      goto LAB_0006a310;
    }
  }
  FUN_00027104/*=Py_XDECREF*/(local_a0);
  puVar7 = (undefined *)FUN_0002d5b4(local_54,DAT_0015d0b4);
  if (puVar7 == (undefined *)0x0) {
    local_a0 = local_54;
    local_a8 = 0xeb73;
    local_a4 = 0x661;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar9 = (undefined *)FUN_00029ee4(puVar7,DAT_0015cc98,0);
  if (puVar9 == (undefined *)0x0) {
    local_a0 = local_54;
    local_a8 = 0xeb75;
    local_a4 = 0x661;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  iVar6 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar9);
  if (iVar6 < 0) {
    puVar10 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_a0 = local_54;
    local_a8 = 0xeb78;
    local_a4 = 0x661;
    local_ac = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar9);
  if (iVar6 == 0) {
    puVar12 = (undefined *)FUN_0002d7f8(local_90,0,0);
    if (puVar12 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xeb8d;
      local_a4 = 0x661;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar9 = (undefined *)FUN_0002d7f8(local_90,1,0);
    if (puVar9 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xeb8f;
      local_a4 = 0x661;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    local_a0 = (undefined *)PyList_New(2);
    if (local_a0 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xeb91;
      local_a4 = 0x661;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar11 = *(undefined4 **)(local_a0 + 0xc);
    *puVar11 = puVar12;
    puVar11[1] = puVar9;
  }
  else {
    puVar9 = (undefined *)FUN_0002d7f8(local_90,0);
    if (puVar9 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xeb7b;
      local_a4 = 0x661;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar7 = (undefined *)PyNumber_Add(puVar9,local_8c);
    if (puVar7 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xeb7d;
      local_a4 = 0x661;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar9);
    puVar9 = (undefined *)FUN_0002d7f8(local_90,1,0);
    if (puVar9 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xeb80;
      local_a4 = 0x661;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    local_a0 = (undefined *)PyList_New(2);
    if (local_a0 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xeb82;
      local_a4 = 0x661;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar11 = *(undefined4 **)(local_a0 + 0xc);
    *puVar11 = puVar7;
    puVar11[1] = puVar9;
  }
  FUN_00027104/*=Py_XDECREF*/(local_98);
  puVar2 = (undefined *)FUN_0002d7f8(local_90,2,0);
  if (puVar2 == (undefined *)0x0) {
    local_98 = local_a0;
    local_a0 = local_54;
    local_a8 = 0xeba6;
    local_a4 = 0x662;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00027104/*=Py_XDECREF*/(local_94);
  local_b4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6d4/*=gcode_move*/);
  local_94 = puVar2;
  if (local_b4 == (undefined *)0x0) {
    local_98 = local_a0;
    local_a0 = local_54;
    local_a8 = 0xebb2;
    local_a4 = 0x663;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5b8/*=clr_zpre*/);
  if (puVar7 == (undefined *)0x0) {
    local_98 = local_a0;
    local_a0 = local_54;
    local_a8 = 0xebb4;
    local_a4 = 0x663;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar9 = (undefined *)PyNumber_Add(puVar2,puVar7);
  if (puVar9 == (undefined *)0x0) {
    local_98 = local_a0;
    local_a0 = local_54;
    local_a8 = 0xebb6;
    local_a4 = 0x663;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  puVar7 = (undefined *)PyList_New(1);
  if (puVar7 == (undefined *)0x0) {
    local_98 = local_a0;
    local_a0 = local_54;
    local_a8 = 0xebb9;
    local_a4 = 0x663;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  **(undefined4 **)(puVar7 + 0xc) = puVar9;
  puVar9 = (undefined *)PyNumber_Add(local_a0,puVar7);
  if (puVar9 == (undefined *)0x0) {
    local_98 = local_a0;
    local_a0 = local_54;
    local_a8 = 0xebbe;
    local_a4 = 0x663;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5c4/*=clr_sped*/);
  if (puVar7 == (undefined *)0x0) {
    local_98 = local_a0;
    local_a0 = local_54;
    local_a8 = 0xebc1;
    local_a4 = 0x663;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar12 = (undefined *)PyTuple_New(2);
  if (puVar12 == (undefined *)0x0) {
    local_98 = local_a0;
    local_a0 = local_54;
    local_a8 = 0xebc3;
    local_a4 = 0x663;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  *(undefined **)(puVar12 + 0x10) = puVar7;
  *(undefined **)(puVar12 + 0xc) = puVar9;
  puVar7 = (undefined *)PyDict_New();
  if (puVar7 == (undefined *)0x0) {
    local_98 = local_a0;
    local_a0 = local_54;
    local_a8 = 0xebcb;
    local_a4 = 0x663;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    goto LAB_00065a30;
  }
  iVar6 = PyDict_SetItem(puVar7,DAT_0015d6d0/*=wait*/,&_Py_FalseStruct);
  if (iVar6 < 0) {
    local_98 = local_a0;
    local_a8 = 0xebcd;
    local_a4 = 0x663;
    local_a0 = local_54;
    puVar10 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  iVar6 = PyDict_SetItem(puVar7,DAT_0015d680/*=showlog*/,&_Py_FalseStruct);
  if (iVar6 < 0) {
    puVar10 = (undefined *)0x0;
    local_98 = local_a0;
    local_a8 = 0xebce;
    local_a4 = 0x663;
    local_a0 = local_54;
    puVar4 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  iVar6 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_b4,puVar12,puVar7);
  if (iVar6 == 0) goto LAB_00071450;
  FUN_00026bb0/*=Py_DECREF*/(local_b4);
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  FUN_00026bb0/*=Py_DECREF*/(iVar6);
  local_98 = local_a0;
  local_a0 = local_54;
  goto LAB_00069a10;
LAB_0006a310:
  puVar2 = local_a0;
  if (pcVar14 == (code *)0x0) {
    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar7 + 4),&PyList_Type);
    if (iVar6 == 0) {
      if (*(int *)(puVar7 + 8) <= iVar5) goto LAB_0006a810;
      puVar12 = *(undefined **)(puVar7 + iVar5 * 4 + 0xc);
    }
    else {
      if (*(int *)(puVar7 + 8) <= iVar5) goto LAB_0006a810;
      puVar12 = *(undefined **)(*(int *)(puVar7 + 0xc) + iVar5 * 4);
    }
    iVar5 = iVar5 + 1;
    FUN_00027a8c/*=Py_INCREF*/(puVar12);
  }
  else {
    puVar12 = (undefined *)(*pcVar14)(puVar7);
    if (puVar12 == (undefined *)0x0) {
      iVar5 = PyErr_Occurred();
      if (iVar5 == 0) goto LAB_0006a810;
      iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
      if (iVar5 == 0) {
        local_a8 = 0xecd4;
        local_a4 = 0x66e;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      PyErr_Clear();
LAB_0006a810:
      FUN_00026bb0/*=Py_DECREF*/(puVar7);
      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5c0/*=clr_cnt*/);
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xed83;
        local_a4 = 0x675;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      local_b4 = (undefined *)PyTuple_New(3);
      uVar15 = DAT_0015ccc4;
      if (local_b4 == (undefined *)0x0) {
        local_a8 = 0xed85;
        local_a4 = 0x675;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00027a8c/*=Py_INCREF*/(DAT_0015ccc4);
      *(undefined4 *)(local_b4 + 0xc) = uVar15;
      *(undefined **)(local_b4 + 0x10) = puVar7;
      FUN_00027a8c/*=Py_INCREF*/();
      uVar1 = DAT_0015cc04;
      *(undefined4 *)(local_b4 + 0x14) = uVar15;
      puVar7 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(uVar1,local_b4,0);
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xed90;
        local_a4 = 0x675;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_b4);
      uVar15 = *(undefined4 *)(puVar7 + 4);
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyList_Type);
      if ((iVar5 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyTuple_Type), iVar5 == 0)) {
        local_b4 = (undefined *)PyObject_GetIter(puVar7);
        if (local_b4 == (undefined *)0x0) {
          local_a8 = 0xed97;
          local_a4 = 0x675;
          puVar4 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          puVar2 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          goto LAB_00065a30;
        }
        pcVar14 = *(code **)(*(int *)(local_b4 + 4) + 0x70);
        if (pcVar14 == (code *)0x0) {
          local_a8 = 0xed99;
          local_a4 = 0x675;
          puVar4 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          puVar2 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          goto LAB_00065a30;
        }
        iVar5 = -1;
      }
      else {
        pcVar14 = (code *)0x0;
        iVar5 = 0;
        FUN_00027a8c/*=Py_INCREF*/(puVar7);
        local_b4 = puVar7;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar7);
      goto LAB_0006a90c;
    }
  }
  local_a0 = puVar12;
  FUN_00027104/*=Py_XDECREF*/(puVar2);
  local_b4 = (undefined *)FUN_0002d5b4(local_a0,DAT_0015d0b4);
  if (local_b4 == (undefined *)0x0) {
    local_a8 = 0xece4;
    local_a4 = 0x66f;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar12 = (undefined *)FUN_00029ee4(local_b4,DAT_0015cc98,0);
  if (puVar12 == (undefined *)0x0) {
    local_a8 = 0xece6;
    local_a4 = 0x66f;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(local_b4);
  iVar6 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar12);
  if (iVar6 < 0) {
    puVar10 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_a8 = 0xece9;
    local_a4 = 0x66f;
    local_ac = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  if (iVar6 == 0) {
    puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6d4/*=gcode_move*/);
    if (puVar8 == (undefined *)0x0) {
      local_a8 = 0xed38;
      local_a4 = 0x672;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5d0/*=clr_brush_pos*/);
    if (puVar3 == (undefined *)0x0) {
      local_a8 = 0xed3a;
      local_a4 = 0x672;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    local_b4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar3,0,0);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xed3c;
      local_a4 = 0x672;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar3);
    puVar3 = (undefined *)FUN_0002a030(local_b4,DAT_0015ccc8,5,0);
    if (puVar3 == (undefined *)0x0) {
      local_a8 = 0xed3f;
      local_a4 = 0x672;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_b4);
    local_b4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5d0/*=clr_brush_pos*/);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xed42;
      local_a4 = 0x672;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar12 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_b4,1,0);
    if (puVar12 == (undefined *)0x0) {
      puVar10 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      local_a8 = 0xed44;
      local_a4 = 0x672;
      puVar2 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_b4);
    local_b4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5c0/*=clr_cnt*/);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xed47;
      local_a4 = 0x672;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar9 = (undefined *)PyNumber_TrueDivide(DAT_0015dbb8,local_b4);
    if (puVar9 == (undefined *)0x0) {
      local_a8 = 0xed49;
      local_a4 = 0x672;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_b4);
    local_b4 = (undefined *)PyNumber_Multiply(local_a0,puVar9);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xed4c;
      local_a4 = 0x672;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar9);
    puVar9 = (undefined *)PyNumber_Subtract(puVar12,local_b4);
    if (puVar9 == (undefined *)0x0) {
      local_a8 = 0xed4f;
      local_a4 = 0x672;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar12);
    FUN_00026bb0/*=Py_DECREF*/(local_b4);
    local_b4 = (undefined *)PyList_New(2);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xed53;
      local_a4 = 0x672;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar11 = *(undefined4 **)(local_b4 + 0xc);
    *puVar11 = puVar3;
    puVar11[1] = puVar9;
    puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5c4/*=clr_sped*/);
    if (puVar9 == (undefined *)0x0) {
      local_a8 = 0xed5b;
      local_a4 = 0x672;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar3 = (undefined *)PyTuple_New(2);
    if (puVar3 == (undefined *)0x0) {
      local_a8 = 0xed5d;
      local_a4 = 0x672;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    *(undefined **)(puVar3 + 0x10) = puVar9;
    *(undefined **)(puVar3 + 0xc) = local_b4;
    puVar9 = (undefined *)PyDict_New();
    if (puVar9 == (undefined *)0x0) {
      local_a8 = 0xed65;
      local_a4 = 0x672;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    iVar6 = PyDict_SetItem(puVar9,DAT_0015d6d0/*=wait*/,&_Py_FalseStruct);
    if (iVar6 < 0) {
      puVar10 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_a8 = 0xed67;
      local_a4 = 0x672;
      local_ac = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    iVar6 = PyDict_SetItem(puVar9,DAT_0015d680/*=showlog*/,&_Py_FalseStruct);
    if (iVar6 < 0) {
      puVar10 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_a8 = 0xed68;
      local_a4 = 0x672;
      local_ac = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    iVar6 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar8,puVar3,puVar9);
    if (iVar6 == 0) {
      local_a8 = 0xed69;
      local_a4 = 0x672;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    FUN_00026bb0/*=Py_DECREF*/(puVar3);
    FUN_00026bb0/*=Py_DECREF*/(puVar9);
  }
  else {
    puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6d4/*=gcode_move*/);
    if (puVar12 == (undefined *)0x0) {
      local_a8 = 0xecf4;
      local_a4 = 0x670;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    local_b4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5d0/*=clr_brush_pos*/);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xecf6;
      local_a4 = 0x670;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_b4,0);
    if (puVar8 == (undefined *)0x0) {
      local_a8 = 0xecf8;
      local_a4 = 0x670;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_b4);
    local_b4 = (undefined *)FUN_0002a26c(puVar8,DAT_0015ccc8,5,0);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xecfb;
      local_a4 = 0x670;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5d0/*=clr_brush_pos*/);
    if (puVar8 == (undefined *)0x0) {
      local_a8 = 0xecfe;
      local_a4 = 0x670;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar9 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar8,1,0);
    if (puVar9 == (undefined *)0x0) {
      puVar10 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      local_a8 = 0xed00;
      local_a4 = 0x670;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    puVar8 = (undefined *)PyNumber_Multiply(local_a0,local_9c);
    if (puVar8 == (undefined *)0x0) {
      local_a8 = 0xed03;
      local_a4 = 0x670;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar3 = (undefined *)PyNumber_Subtract(puVar9,puVar8);
    if (puVar3 == (undefined *)0x0) {
      local_a8 = 0xed05;
      local_a4 = 0x670;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar9);
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    puVar8 = (undefined *)PyList_New(2);
    if (puVar8 == (undefined *)0x0) {
      local_a8 = 0xed09;
      local_a4 = 0x670;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar11 = *(undefined4 **)(puVar8 + 0xc);
    *puVar11 = local_b4;
    puVar11[1] = puVar3;
    puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5c4/*=clr_sped*/);
    if (puVar3 == (undefined *)0x0) {
      local_a8 = 0xed11;
      local_a4 = 0x670;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    local_b4 = (undefined *)PyTuple_New(2);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xed13;
      local_a4 = 0x670;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    *(undefined **)(local_b4 + 0x10) = puVar3;
    *(undefined **)(local_b4 + 0xc) = puVar8;
    puVar3 = (undefined *)PyDict_New();
    if (puVar3 == (undefined *)0x0) {
      local_a8 = 0xed1b;
      local_a4 = 0x670;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    iVar6 = PyDict_SetItem(puVar3,DAT_0015d6d0/*=wait*/,&_Py_FalseStruct);
    if (iVar6 < 0) {
      local_a8 = 0xed1d;
      local_a4 = 0x670;
      local_b0 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    iVar6 = PyDict_SetItem(puVar3,DAT_0015d680/*=showlog*/,&_Py_FalseStruct);
    if (iVar6 < 0) {
      local_b0 = (undefined *)0x0;
      local_a8 = 0xed1e;
      local_a4 = 0x670;
      local_ac = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    iVar6 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar12,local_b4,puVar3);
    if (iVar6 == 0) goto LAB_00071de0;
    FUN_00026bb0/*=Py_DECREF*/(puVar12);
    FUN_00026bb0/*=Py_DECREF*/(local_b4);
    FUN_00026bb0/*=Py_DECREF*/(puVar3);
  }
  FUN_00026bb0/*=Py_DECREF*/(iVar6);
  goto LAB_0006a310;
LAB_0006a90c:
  if (pcVar14 == (code *)0x0) {
    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_b4 + 4),&PyList_Type);
    if (iVar6 == 0) {
      if (*(int *)(local_b4 + 8) <= iVar5) goto LAB_0006ae40;
      local_54 = *(undefined **)(local_b4 + iVar5 * 4 + 0xc);
    }
    else {
      if (*(int *)(local_b4 + 8) <= iVar5) goto LAB_0006ae40;
      local_54 = *(undefined **)(*(int *)(local_b4 + 0xc) + iVar5 * 4);
    }
    iVar5 = iVar5 + 1;
    FUN_00027a8c/*=Py_INCREF*/(local_54);
  }
  else {
    local_54 = (undefined *)(*pcVar14)(local_b4);
    if (local_54 == (undefined *)0x0) {
      iVar5 = PyErr_Occurred();
      if (iVar5 == 0) goto LAB_0006ae40;
      iVar5 = FUN_000299c8/*=PyErr_GivenExceptionMatches*/(iVar5,PyExc_StopIteration);
      if (iVar5 == 0) {
        local_a8 = 0xedb5;
        local_a4 = 0x675;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      PyErr_Clear();
LAB_0006ae40:
      FUN_00026bb0/*=Py_DECREF*/(local_b4);
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
      puVar2 = DAT_0015e5cc/*=M109 S%d*/;
      if (puVar9 == (undefined *)0x0) {
        local_a8 = 0xee42;
        local_a4 = 0x679;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      if (DAT_0015e5cc/*=M109 S%d*/ == &_Py_NoneStruct) {
LAB_0006b394:
        iVar5 = PyNumber_Remainder(puVar2,local_68);
      }
      else {
        iVar6 = *(int *)(local_68 + 4);
        iVar5 = FUN_00029378(*(undefined4 *)(iVar6 + 0x54),0x10000000);
        if ((iVar5 != 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(iVar6,&PyUnicode_Type), iVar5 == 0))
        goto LAB_0006b394;
        iVar5 = PyUnicode_Format(puVar2,local_68);
      }
      if (iVar5 == 0) {
        local_a8 = 0xee44;
        local_a4 = 0x679;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
      if ((iVar6 == 0) || (iVar6 = *(int *)(puVar9 + 0xc), iVar6 == 0)) {
        iVar6 = 0;
        iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,iVar5);
      }
      else {
        puVar2 = *(undefined **)(puVar9 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar6);
        FUN_00027a8c/*=Py_INCREF*/(puVar2);
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar6,iVar5);
        puVar9 = puVar2;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar6);
      FUN_00026bb0/*=Py_DECREF*/(iVar5);
      if (iVar13 == 0) {
        local_a8 = 0xee53;
        local_a4 = 0x679;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      FUN_00026bb0/*=Py_DECREF*/(iVar13);
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
      if (puVar9 == (undefined *)0x0) {
        local_a8 = 0xee5f;
        local_a4 = 0x67a;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
      if ((iVar5 == 0) || (iVar5 = *(int *)(puVar9 + 0xc), iVar5 == 0)) {
        iVar5 = 0;
        iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,DAT_0015e58c/*=M106 S0*/);
      }
      else {
        puVar2 = *(undefined **)(puVar9 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar5);
        FUN_00027a8c/*=Py_INCREF*/(puVar2);
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e58c/*=M106 S0*/);
        puVar9 = puVar2;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar5);
      if (iVar6 == 0) {
        local_a8 = 0xee6d;
        local_a4 = 0x67a;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      FUN_00026bb0/*=Py_DECREF*/(iVar6);
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
      if (puVar9 == (undefined *)0x0) {
        local_a8 = 0xee79;
        local_a4 = 0x67b;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
      if ((iVar5 == 0) || (iVar5 = *(int *)(puVar9 + 0xc), iVar5 == 0)) {
        iVar5 = 0;
        iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,DAT_0015e590/*=M106 P2 S0*/);
      }
      else {
        puVar2 = *(undefined **)(puVar9 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar5);
        FUN_00027a8c/*=Py_INCREF*/(puVar2);
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e590/*=M106 P2 S0*/);
        puVar9 = puVar2;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar5);
      if (iVar6 == 0) {
        local_a8 = 0xee87;
        local_a4 = 0x67b;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      FUN_00026bb0/*=Py_DECREF*/(iVar6);
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6d4/*=gcode_move*/);
      if (puVar9 == (undefined *)0x0) {
        local_a8 = 0xee93;
        local_a4 = 0x67d;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
      if (puVar3 == (undefined *)0x0) {
        local_a8 = 0xee95;
        local_a4 = 0x67d;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar3,DAT_0015e3ec/*=get_position*/);
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xee97;
        local_a4 = 0x67d;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar3);
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar7 + 4),&PyMethod_Type);
      if ((iVar5 == 0) || (iVar5 = *(int *)(puVar7 + 0xc), iVar5 == 0)) {
        iVar5 = 0;
        puVar8 = (undefined *)FUN_0004adcc(puVar7);
      }
      else {
        puVar2 = *(undefined **)(puVar7 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar5);
        FUN_00027a8c/*=Py_INCREF*/(puVar2);
        FUN_00026bb0/*=Py_DECREF*/(puVar7);
        puVar8 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar2,iVar5);
        puVar7 = puVar2;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar5);
      if (puVar8 == (undefined *)0x0) {
        local_a8 = 0xeea6;
        local_a4 = 0x67d;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar7);
      puVar7 = (undefined *)FUN_0002a7b4(puVar8,0,2,0,0,&DAT_0015d0b8,0,1);
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xeea9;
        local_a4 = 0x67d;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar8);
      puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e56c/*=def_hmvz*/);
      if (puVar8 == (undefined *)0x0) {
        local_a8 = 0xeeac;
        local_a4 = 0x67d;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar3 = (undefined *)PyList_New(1);
      if (puVar3 == (undefined *)0x0) {
        local_a8 = 0xeeae;
        local_a4 = 0x67d;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      **(undefined4 **)(puVar3 + 0xc) = puVar8;
      puVar8 = (undefined *)PyNumber_Add(puVar7,puVar3);
      if (puVar8 == (undefined *)0x0) {
        local_a8 = 0xeeb3;
        local_a4 = 0x67d;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar7);
      FUN_00026bb0/*=Py_DECREF*/(puVar3);
      puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
      if (puVar3 == (undefined *)0x0) {
        local_a8 = 0xeeb7;
        local_a4 = 0x67d;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar3,DAT_0015cd60/*=speed*/);
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xeeb9;
        local_a4 = 0x67d;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar3);
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
      puVar2 = puVar9;
      if (iVar5 == 0) {
        iVar5 = 0;
        puVar3 = (undefined *)0x0;
      }
      else {
        puVar3 = *(undefined **)(puVar9 + 0xc);
        if (puVar3 == (undefined *)0x0) {
          iVar5 = 0;
        }
        else {
          puVar2 = *(undefined **)(puVar9 + 8);
          FUN_00027a8c/*=Py_INCREF*/(puVar3);
          FUN_00027a8c/*=Py_INCREF*/(puVar2);
          iVar5 = 1;
          FUN_00026bb0/*=Py_DECREF*/(puVar9);
        }
      }
      iVar13 = iVar5 + 2;
      uVar15 = *(undefined4 *)(puVar2 + 4);
      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyFunction_Type);
      puVar9 = puVar2;
      if (iVar6 == 0) {
        iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyCFunction_Type);
        if (((iVar6 != 0) || (iVar6 = PyType_IsSubtype(uVar15,&PyCFunction_Type), iVar6 != 0)) &&
           ((*(uint *)(*(int *)(puVar2 + 8) + 8) & 0xffffff8d) == 0x80)) {
          local_38[0] = puVar8;
          local_38[1] = puVar7;
          iVar5 = FUN_000260b8(puVar2,local_38 + -iVar5,iVar13);
          if (iVar5 != 0) goto LAB_0006b504;
          local_a8 = 0xeed5;
          local_a4 = 0x67d;
          puVar4 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_b4 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          puVar2 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          goto LAB_00065a30;
        }
        puVar12 = (undefined *)PyTuple_New(iVar13);
        if (puVar12 == (undefined *)0x0) {
          local_a8 = 0xeedd;
          local_a4 = 0x67d;
          puVar4 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_b4 = (undefined *)0x0;
          puVar2 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          goto LAB_00065a30;
        }
        if (puVar3 != (undefined *)0x0) {
          *(undefined **)(puVar12 + 0xc) = puVar3;
        }
        *(undefined **)(puVar12 + iVar5 * 4 + 0xc) = puVar8;
        *(undefined **)(puVar12 + iVar5 * 4 + 0x10) = puVar7;
        iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar2,puVar12,0);
        if (iVar5 == 0) {
          local_a8 = 0xeee8;
          local_a4 = 0x67d;
          puVar4 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_b4 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          puVar2 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          goto LAB_00065a30;
        }
      }
      else {
        local_38[0] = puVar8;
        local_38[1] = puVar7;
        iVar5 = FUN_0002e684(puVar2,local_38 + -iVar5,iVar13);
        if (iVar5 == 0) {
          local_a8 = 0xeecb;
          local_a4 = 0x67d;
          puVar4 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_b4 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          puVar2 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          goto LAB_00065a30;
        }
LAB_0006b504:
        FUN_00027104/*=Py_XDECREF*/(puVar3);
        FUN_00026bb0/*=Py_DECREF*/(puVar8);
        puVar12 = puVar7;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar12);
      FUN_00026bb0/*=Py_DECREF*/(puVar2);
      FUN_00026bb0/*=Py_DECREF*/(iVar5);
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
      if (puVar9 == (undefined *)0x0) {
        local_a8 = 0xeef6;
        local_a4 = 0x680;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e554/*=bak_acc*/);
      if (puVar12 == (undefined *)0x0) {
        local_a8 = 0xef00;
        local_a4 = 0x682;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar7 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar12,0);
      if (puVar7 == (undefined *)0x0) {
        local_a8 = 0xef02;
        local_a4 = 0x682;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar12);
      puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e554/*=bak_acc*/);
      if (puVar12 == (undefined *)0x0) {
        local_a8 = 0xef05;
        local_a4 = 0x682;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar8 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar12,1,0);
      if (puVar8 == (undefined *)0x0) {
        local_a8 = 0xef07;
        local_a4 = 0x682;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar12);
      puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e554/*=bak_acc*/);
      if (puVar12 == (undefined *)0x0) {
        local_a8 = 0xef0a;
        local_a4 = 0x682;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar3 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar12,2,0);
      if (puVar3 == (undefined *)0x0) {
        local_a8 = 0xef0c;
        local_a4 = 0x682;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar12);
      puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd04/*=toolhead*/);
      if (puVar12 == (undefined *)0x0) {
        local_a8 = 0xef0f;
        local_a4 = 0x682;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar12,DAT_0015d19c/*=square_corner_velocity*/);
      if (puVar4 == (undefined *)0x0) {
        local_a8 = 0xef11;
        local_a4 = 0x682;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar12);
      puVar12 = (undefined *)PyTuple_New(4);
      if (puVar12 == (undefined *)0x0) {
        puVar10 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        local_a8 = 0xef14;
        local_a4 = 0x682;
        puVar2 = (undefined *)0x0;
        goto LAB_00065a30;
      }
      *(undefined **)(puVar12 + 0xc) = puVar7;
      *(undefined **)(puVar12 + 0x10) = puVar8;
      *(undefined **)(puVar12 + 0x14) = puVar3;
      *(undefined **)(puVar12 + 0x18) = puVar4;
      iVar5 = PyUnicode_Format(DAT_0015e5d4/*=SET_VELOCITY_LIMIT ACCEL=%.3f ACCEL_TO_DECEL=%.3f VELOCIT...*/,puVar12);
      if (iVar5 == 0) {
        local_a8 = 0xef22;
        local_a4 = 0x682;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar12);
      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
      if ((iVar6 == 0) || (iVar6 = *(int *)(puVar9 + 0xc), iVar6 == 0)) {
        iVar6 = 0;
        iVar13 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,iVar5);
      }
      else {
        puVar2 = *(undefined **)(puVar9 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar6);
        FUN_00027a8c/*=Py_INCREF*/(puVar2);
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar13 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar6,iVar5);
        puVar9 = puVar2;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar6);
      FUN_00026bb0/*=Py_DECREF*/(iVar5);
      if (iVar13 == 0) {
        local_a8 = 0xef32;
        local_a4 = 0x680;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      FUN_00026bb0/*=Py_DECREF*/(iVar13);
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
      if (puVar9 == (undefined *)0x0) {
        local_a8 = 0xef3e;
        local_a4 = 0x685;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
      if ((iVar5 == 0) || (iVar5 = *(int *)(puVar9 + 0xc), iVar5 == 0)) {
        iVar5 = 0;
        iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,DAT_0015e594/*=BOX_GO_TO_EXTRUDE_POS*/);
      }
      else {
        puVar2 = *(undefined **)(puVar9 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar5);
        FUN_00027a8c/*=Py_INCREF*/(puVar2);
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e594/*=BOX_GO_TO_EXTRUDE_POS*/);
        puVar9 = puVar2;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar5);
      if (iVar6 == 0) {
        local_a8 = 0xef4c;
        local_a4 = 0x685;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      FUN_00026bb0/*=Py_DECREF*/(iVar6);
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
      if (puVar9 == (undefined *)0x0) {
        local_a8 = 0xef58;
        local_a4 = 0x686;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
      if ((iVar5 == 0) || (iVar5 = *(int *)(puVar9 + 0xc), iVar5 == 0)) {
        iVar5 = 0;
        iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,DAT_0015e5a0/*=BOX_NOZZLE_CLEAN*/);
      }
      else {
        puVar2 = *(undefined **)(puVar9 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar5);
        FUN_00027a8c/*=Py_INCREF*/(puVar2);
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e5a0/*=BOX_NOZZLE_CLEAN*/);
        puVar9 = puVar2;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar5);
      if (iVar6 == 0) {
        local_a8 = 0xef66;
        local_a4 = 0x686;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      FUN_00026bb0/*=Py_DECREF*/(iVar6);
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
      if (puVar9 == (undefined *)0x0) {
        local_a8 = 0xef72;
        local_a4 = 0x687;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
      if ((iVar5 == 0) || (iVar5 = *(int *)(puVar9 + 0xc), iVar5 == 0)) {
        iVar5 = 0;
        iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,DAT_0015e5d8/*=RESTORE_LIMITS*/);
      }
      else {
        puVar2 = *(undefined **)(puVar9 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar5);
        FUN_00027a8c/*=Py_INCREF*/(puVar2);
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e5d8/*=RESTORE_LIMITS*/);
        puVar9 = puVar2;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar5);
      if (iVar6 == 0) {
        local_a8 = 0xef80;
        local_a4 = 0x687;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      FUN_00026bb0/*=Py_DECREF*/(iVar6);
      puVar12 = &_Py_NoneStruct;
      if (local_6c != &_Py_NoneStruct) {
        puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d688/*=run_script_from_command*/);
        if (puVar9 == (undefined *)0x0) {
          local_a8 = 0xef97;
          local_a4 = 0x689;
          puVar4 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_b4 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          puVar2 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          goto LAB_00065a30;
        }
        iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar9 + 4),&PyMethod_Type);
        if ((iVar5 == 0) || (iVar5 = *(int *)(puVar9 + 0xc), iVar5 == 0)) {
          iVar5 = 0;
          iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar9,DAT_0015e5dc/*=BED_MESH_PROFILE LOAD="default"*/);
        }
        else {
          puVar2 = *(undefined **)(puVar9 + 8);
          FUN_00027a8c/*=Py_INCREF*/(iVar5);
          FUN_00027a8c/*=Py_INCREF*/(puVar2);
          FUN_00026bb0/*=Py_DECREF*/(puVar9);
          iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e5dc/*=BED_MESH_PROFILE LOAD="default"*/);
          puVar9 = puVar2;
        }
        FUN_00027104/*=Py_XDECREF*/(iVar5);
        if (iVar6 == 0) {
          local_a8 = 0xefa5;
          local_a4 = 0x689;
          puVar4 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_b4 = (undefined *)0x0;
          puVar12 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          puVar2 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          goto LAB_00065a30;
        }
        FUN_00026bb0/*=Py_DECREF*/(puVar9);
        FUN_00026bb0/*=Py_DECREF*/(iVar6);
      }
      local_b4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/);
      if (local_b4 == (undefined *)0x0) {
        local_a8 = 0xefba;
        local_a4 = 0x68b;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(local_b4,DAT_0015d1c8,0);
      if (iVar5 == 0) {
        local_a8 = 0xefbc;
        local_a4 = 0x68b;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar7 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_b4);
      FUN_00026bb0/*=Py_DECREF*/(iVar5);
      FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
      goto LAB_0006b990;
    }
  }
  FUN_00027104/*=Py_XDECREF*/(local_a0);
  puVar9 = (undefined *)FUN_0002d5b4(local_54,DAT_0015d0b4);
  if (puVar9 == (undefined *)0x0) {
    local_a0 = local_54;
    local_a8 = 0xedc5;
    local_a4 = 0x676;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar3 = (undefined *)FUN_00029ee4(puVar9,DAT_0015cc98,0);
  if (puVar3 == (undefined *)0x0) {
    local_a0 = local_54;
    local_a8 = 0xedc7;
    local_a4 = 0x676;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar9);
  iVar6 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/(puVar3);
  if (iVar6 < 0) {
    puVar10 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_a0 = local_54;
    local_a8 = 0xedca;
    local_a4 = 0x676;
    local_ac = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar3);
  if (iVar6 == 0) {
    puVar8 = (undefined *)FUN_0002d7f8(local_90,0,0);
    if (puVar8 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xede2;
      local_a4 = 0x676;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar9 = (undefined *)PyNumber_Multiply(local_8c,DAT_0015d0b4);
    if (puVar9 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xede4;
      local_a4 = 0x676;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar3 = (undefined *)PyNumber_Add(puVar8,puVar9);
    if (puVar3 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xede6;
      local_a4 = 0x676;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    FUN_00026bb0/*=Py_DECREF*/(puVar9);
    puVar9 = (undefined *)FUN_0002d7f8(local_90,1,0);
    if (puVar9 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xedea;
      local_a4 = 0x676;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar2 = (undefined *)PyList_New(2);
    if (puVar2 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xedec;
      local_a4 = 0x676;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
  }
  else {
    puVar3 = (undefined *)FUN_0002d7f8(local_90,0);
    if (puVar3 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xedcd;
      local_a4 = 0x676;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar9 = (undefined *)PyNumber_Add(puVar3,local_8c);
    if (puVar9 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xedcf;
      local_a4 = 0x676;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar3);
    puVar3 = (undefined *)FUN_0002a030(puVar9,DAT_0015ccc8,5,0);
    if (puVar3 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xedd2;
      local_a4 = 0x676;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar9);
    puVar9 = (undefined *)FUN_0002d7f8(local_90,1,0);
    if (puVar9 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xedd5;
      local_a4 = 0x676;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar2 = (undefined *)PyList_New(2);
    if (puVar2 == (undefined *)0x0) {
      local_a0 = local_54;
      local_a8 = 0xedd7;
      local_a4 = 0x676;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar7 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      goto LAB_00065a30;
    }
  }
  puVar11 = *(undefined4 **)(puVar2 + 0xc);
  *puVar11 = puVar3;
  puVar11[1] = puVar9;
  FUN_00027104/*=Py_XDECREF*/(local_98);
  puVar12 = (undefined *)FUN_0002d7f8(local_90,2,0);
  local_98 = puVar2;
  if (puVar12 == (undefined *)0x0) {
    local_a0 = local_54;
    local_a8 = 0xee01;
    local_a4 = 0x677;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00027104/*=Py_XDECREF*/(local_94);
  puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6d4/*=gcode_move*/);
  local_94 = puVar12;
  if (puVar7 == (undefined *)0x0) {
    local_a0 = local_54;
    local_a8 = 0xee0d;
    local_a4 = 0x678;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5b8/*=clr_zpre*/);
  if (puVar8 == (undefined *)0x0) {
    local_a0 = local_54;
    local_a8 = 0xee0f;
    local_a4 = 0x678;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar9 = (undefined *)PyNumber_Add(puVar12,puVar8);
  if (puVar9 == (undefined *)0x0) {
    local_a0 = local_54;
    local_a8 = 0xee11;
    local_a4 = 0x678;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)PyList_New(1);
  if (puVar8 == (undefined *)0x0) {
    local_a0 = local_54;
    local_a8 = 0xee14;
    local_a4 = 0x678;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    goto LAB_00065a30;
  }
  **(undefined4 **)(puVar8 + 0xc) = puVar9;
  puVar9 = (undefined *)PyNumber_Add(puVar2,puVar8);
  if (puVar9 == (undefined *)0x0) {
    local_a0 = local_54;
    local_a8 = 0xee19;
    local_a4 = 0x678;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    goto LAB_00065a30;
  }
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5c4/*=clr_sped*/);
  if (puVar8 == (undefined *)0x0) {
    local_a0 = local_54;
    local_a8 = 0xee1c;
    local_a4 = 0x678;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    goto LAB_00065a30;
  }
  puVar3 = (undefined *)PyTuple_New(2);
  if (puVar3 == (undefined *)0x0) {
    local_a0 = local_54;
    local_a8 = 0xee1e;
    local_a4 = 0x678;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    goto LAB_00065a30;
  }
  *(undefined **)(puVar3 + 0x10) = puVar8;
  *(undefined **)(puVar3 + 0xc) = puVar9;
  puVar8 = (undefined *)PyDict_New();
  if (puVar8 == (undefined *)0x0) {
    local_a0 = local_54;
    local_a8 = 0xee26;
    local_a4 = 0x678;
    puVar4 = (undefined *)0x0;
    puVar10 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    goto LAB_00065a30;
  }
  iVar6 = PyDict_SetItem(puVar8,DAT_0015d6d0/*=wait*/,&_Py_FalseStruct);
  if (iVar6 < 0) {
    puVar10 = (undefined *)0x0;
    local_a0 = local_54;
    local_a8 = 0xee28;
    local_a4 = 0x678;
    local_b0 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  iVar6 = PyDict_SetItem(puVar8,DAT_0015d680/*=showlog*/,&_Py_FalseStruct);
  if (iVar6 < 0) {
    puVar10 = (undefined *)0x0;
    local_a8 = 0xee29;
    local_a4 = 0x678;
    local_a0 = local_54;
    local_b0 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_ac = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
    goto LAB_00065a30;
  }
  iVar6 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar7,puVar3,puVar8);
  if (iVar6 == 0) goto LAB_00072778;
  FUN_00026bb0/*=Py_DECREF*/(puVar7);
  FUN_00026bb0/*=Py_DECREF*/(puVar3);
  FUN_00026bb0/*=Py_DECREF*/(puVar8);
  FUN_00026bb0/*=Py_DECREF*/(iVar6);
  local_a0 = local_54;
  goto LAB_0006a90c;
LAB_00072778:
  local_a0 = local_54;
  local_a8 = 0xee2a;
  local_a4 = 0x678;
  puVar4 = (undefined *)0x0;
  puVar10 = (undefined *)0x0;
  puVar12 = (undefined *)0x0;
  puVar2 = (undefined *)0x0;
  puVar9 = (undefined *)0x0;
  local_b0 = (undefined *)0x0;
  local_ac = (undefined *)0x0;
  goto LAB_00065a30;
LAB_00071de0:
  local_a8 = 0xed1f;
  local_a4 = 0x670;
  puVar4 = (undefined *)0x0;
  puVar10 = (undefined *)0x0;
  puVar2 = (undefined *)0x0;
  puVar8 = (undefined *)0x0;
  puVar9 = (undefined *)0x0;
  local_b0 = (undefined *)0x0;
  local_ac = (undefined *)0x0;
  goto LAB_00065a30;
LAB_00071450:
  local_98 = local_a0;
  local_a0 = local_54;
  local_a8 = 0xebcf;
  local_a4 = 0x663;
  puVar4 = (undefined *)0x0;
  puVar10 = (undefined *)0x0;
  puVar2 = (undefined *)0x0;
  puVar3 = (undefined *)0x0;
  puVar9 = (undefined *)0x0;
  local_b0 = (undefined *)0x0;
  local_ac = (undefined *)0x0;
  local_9c = (undefined *)0x0;
  goto LAB_00065a30;
LAB_0006f670:
  puVar10 = (undefined *)0x0;
  local_b0 = (undefined *)0x0;
  local_ac = (undefined *)0x0;
  local_a8 = 0xe89e;
  local_a4 = 0x647;
  local_b4 = (undefined *)0x0;
  local_9c = (undefined *)0x0;
  local_94 = (undefined *)0x0;
  local_98 = (undefined *)0x0;
  local_a0 = (undefined *)0x0;
  local_8c = (undefined *)0x0;
  local_90 = (undefined *)0x0;
  local_88 = (undefined *)0x0;
  local_80 = (undefined *)0x0;
  local_84 = (undefined *)0x0;
  puVar7 = (undefined *)0x0;
  puVar2 = (undefined *)0x0;
  puVar8 = (undefined *)0x0;
  puVar9 = (undefined *)0x0;
  goto LAB_00065a30;
code_r0x0006811c:
  puVar10 = (undefined *)0x0;
  local_b0 = (undefined *)0x0;
  local_a8 = 0xe858;
  local_a4 = 0x646;
  local_ac = (undefined *)0x0;
  local_b4 = (undefined *)0x0;
  local_9c = (undefined *)0x0;
  local_94 = (undefined *)0x0;
  puVar4 = (undefined *)0x0;
  local_98 = (undefined *)0x0;
  local_a0 = (undefined *)0x0;
  local_8c = (undefined *)0x0;
  local_90 = (undefined *)0x0;
  local_88 = (undefined *)0x0;
  local_80 = (undefined *)0x0;
  local_84 = (undefined *)0x0;
  local_7c = (undefined *)0x0;
  puVar7 = (undefined *)0x0;
  puVar2 = (undefined *)0x0;
  puVar8 = (undefined *)0x0;
  puVar9 = (undefined *)0x0;
  goto LAB_00065a30;
LAB_0006896c:
  do {
    local_84 = puVar12;
    local_80 = *(undefined **)(*(int *)(puVar10 + 0xc) + (int)local_b0);
    FUN_00027a8c/*=Py_INCREF*/(local_80);
    FUN_00027104/*=Py_XDECREF*/(puVar7);
    FUN_00027a8c/*=Py_INCREF*/(local_84);
    FUN_00027104/*=Py_XDECREF*/(puVar2);
    puVar12 = (undefined *)FUN_0002a030(local_84,DAT_0015ccc4,1,0);
    puVar7 = puVar10;
    if (puVar12 == (undefined *)0x0) {
      local_88 = local_54;
      local_a8 = 0xe936;
      local_a4 = 0x64c;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = local_84;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_84);
    puVar2 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
    if (puVar2 == (undefined *)0x0) {
      local_88 = local_54;
      local_a8 = 0xe943;
      local_a4 = 0x64d;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar2,DAT_0015e4b4/*=run_probe*/);
    if (puVar3 == (undefined *)0x0) {
      local_88 = local_54;
      local_a8 = 0xe945;
      local_a4 = 0x64d;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar2);
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar3 + 4),&PyMethod_Type);
    if ((iVar5 == 0) || (iVar5 = *(int *)(puVar3 + 0xc), iVar5 == 0)) {
      iVar5 = 0;
      puVar8 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar3,local_74);
    }
    else {
      puVar2 = *(undefined **)(puVar3 + 8);
      FUN_00027a8c/*=Py_INCREF*/(iVar5);
      FUN_00027a8c/*=Py_INCREF*/(puVar2);
      FUN_00026bb0/*=Py_DECREF*/(puVar3);
      puVar8 = (undefined *)FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,local_74);
      puVar3 = puVar2;
    }
    FUN_00027104/*=Py_XDECREF*/(iVar5);
    if (puVar8 == (undefined *)0x0) {
      local_88 = local_54;
      local_a8 = 0xe954;
      local_a4 = 0x64d;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar3);
    local_88 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar8,2,0);
    if (local_88 == (undefined *)0x0) {
      local_88 = local_54;
      local_a8 = 0xe957;
      local_a4 = 0x64d;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar8);
    FUN_00027104/*=Py_XDECREF*/(local_54);
    iVar5 = FUN_00027ea4(local_70,local_88);
    if (iVar5 == -1) {
      puVar10 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_a8 = 0xe964;
      local_a4 = 0x64e;
      local_ac = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6d4/*=gcode_move*/);
    if (puVar8 == (undefined *)0x0) {
      local_a8 = 0xe96d;
      local_a4 = 0x64f;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar2 = (undefined *)FUN_0002d7f8(local_60,0);
    if (puVar2 == (undefined *)0x0) {
      local_a8 = 0xe96f;
      local_a4 = 0x64f;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar4 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_80,0);
    if (puVar4 == (undefined *)0x0) {
      local_a8 = 0xe971;
      local_a4 = 0x64f;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    local_b4 = (undefined *)PyNumber_Add(puVar2,puVar4);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xe973;
      local_a4 = 0x64f;
      puVar10 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar2);
    FUN_00026bb0/*=Py_DECREF*/(puVar4);
    puVar4 = (undefined *)FUN_0002d7f8(local_60,1,0);
    if (puVar4 == (undefined *)0x0) {
      local_a8 = 0xe977;
      local_a4 = 0x64f;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar2 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(local_80,1,0);
    if (puVar2 == (undefined *)0x0) {
      local_a8 = 0xe979;
      local_a4 = 0x64f;
      puVar10 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar9 = (undefined *)PyNumber_Add(puVar4,puVar2);
    if (puVar9 == (undefined *)0x0) {
      puVar10 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_a8 = 0xe97b;
      local_a4 = 0x64f;
      puVar3 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar4);
    FUN_00026bb0/*=Py_DECREF*/(puVar2);
    puVar2 = (undefined *)PyList_New(2);
    if (puVar2 == (undefined *)0x0) {
      local_a8 = 0xe97f;
      local_a4 = 0x64f;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar11 = *(undefined4 **)(puVar2 + 0xc);
    *puVar11 = local_b4;
    puVar11[1] = puVar9;
    local_b4 = (undefined *)FUN_00029ee4(local_84,DAT_0015d0b4,2);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xe987;
      local_a4 = 0x64f;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    iVar5 = FUN_00026a6c/*=__Pyx_PyObject_IsTrue*/();
    if (iVar5 < 0) {
      local_b0 = (undefined *)0x0;
      local_a8 = 0xe989;
      local_a4 = 0x64f;
      local_ac = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      puVar4 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_b4);
    if (iVar5 == 0) {
      local_b4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e4d0/*=g2x_ahig*/);
      if (local_b4 == (undefined *)0x0) {
        local_a8 = 0xe991;
        local_a4 = 0x64f;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar4 = (undefined *)PyNumber_Multiply(local_b4,DAT_0015d0b4);
      if (puVar4 == (undefined *)0x0) {
        local_a8 = 0xe993;
        local_a4 = 0x64f;
        puVar10 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(local_b4);
      puVar9 = (undefined *)PyNumber_Add(local_88,puVar4);
      if (puVar9 == (undefined *)0x0) {
        local_a8 = 0xe996;
        local_a4 = 0x64f;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
    }
    else {
      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e56c/*=def_hmvz*/);
      if (puVar9 == (undefined *)0x0) {
        local_a8 = 0xe98c;
        local_a4 = 0x64f;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        goto LAB_00065a30;
      }
    }
    local_b4 = (undefined *)PyList_New(1);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xe99c;
      local_a4 = 0x64f;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    **(undefined4 **)(local_b4 + 0xc) = puVar9;
    puVar9 = (undefined *)PyNumber_Add(puVar2,local_b4);
    if (puVar9 == (undefined *)0x0) {
      local_a8 = 0xe9a1;
      local_a4 = 0x64f;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar2);
    FUN_00026bb0/*=Py_DECREF*/(local_b4);
    local_b4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d080/*=probe*/);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xe9a5;
      local_a4 = 0x64f;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    puVar2 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(local_b4,DAT_0015e4a0/*=lift_speed*/);
    if (puVar2 == (undefined *)0x0) {
      local_a8 = 0xe9a7;
      local_a4 = 0x64f;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(local_b4);
    local_b4 = (undefined *)PyNumber_Multiply(puVar2,DAT_0015d0b4);
    if (local_b4 == (undefined *)0x0) {
      local_a8 = 0xe9aa;
      local_a4 = 0x64f;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
      goto LAB_00065a30;
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar2);
    iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar8 + 4),&PyMethod_Type);
    puVar3 = puVar8;
    if (iVar5 == 0) {
      puVar2 = (undefined *)0x0;
      iVar5 = 0;
    }
    else {
      puVar2 = *(undefined **)(puVar8 + 0xc);
      if (puVar2 == (undefined *)0x0) {
        iVar5 = 0;
      }
      else {
        puVar3 = *(undefined **)(puVar8 + 8);
        iVar5 = 1;
        FUN_00027a8c/*=Py_INCREF*/(puVar2);
        FUN_00027a8c/*=Py_INCREF*/(puVar3);
        FUN_00026bb0/*=Py_DECREF*/(puVar8);
      }
    }
    iVar13 = iVar5 + 2;
    uVar15 = *(undefined4 *)(puVar3 + 4);
    iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyFunction_Type);
    puVar8 = puVar3;
    if (iVar6 == 0) {
      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyCFunction_Type);
      if (((iVar6 != 0) || (iVar6 = PyType_IsSubtype(uVar15,&PyCFunction_Type), iVar6 != 0)) &&
         ((*(uint *)(*(int *)(puVar3 + 8) + 8) & 0xffffff8d) == 0x80)) {
        local_38[0] = puVar9;
        local_38[1] = local_b4;
        iVar5 = FUN_000260b8(puVar3,local_38 + -iVar5,iVar13);
        if (iVar5 != 0) goto LAB_00068f28;
        local_a8 = 0xe9c6;
        local_a4 = 0x64f;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      puVar4 = (undefined *)PyTuple_New(iVar13);
      if (puVar4 == (undefined *)0x0) {
        local_a8 = 0xe9ce;
        local_a4 = 0x64f;
        puVar10 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      if (puVar2 != (undefined *)0x0) {
        *(undefined **)(puVar4 + 0xc) = puVar2;
      }
      *(undefined **)(puVar4 + iVar5 * 4 + 0xc) = puVar9;
      *(undefined **)(puVar4 + iVar5 * 4 + 0x10) = local_b4;
      iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar3,puVar4,0);
      if (iVar5 == 0) {
        local_a8 = 0xe9d9;
        local_a4 = 0x64f;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        goto LAB_00065a30;
      }
      FUN_00026bb0/*=Py_DECREF*/(puVar4);
    }
    else {
      local_38[0] = puVar9;
      local_38[1] = local_b4;
      iVar5 = FUN_0002e684(puVar3,local_38 + -iVar5,iVar13);
      if (iVar5 == 0) {
        local_a8 = 0xe9bc;
        local_a4 = 0x64f;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
        goto LAB_00065a30;
      }
LAB_00068f28:
      FUN_00027104/*=Py_XDECREF*/(puVar2);
      FUN_00026bb0/*=Py_DECREF*/(puVar9);
      FUN_00026bb0/*=Py_DECREF*/(local_b4);
    }
    FUN_00026bb0/*=Py_DECREF*/(puVar3);
    FUN_00026bb0/*=Py_DECREF*/(iVar5);
    local_b0 = (undefined *)((int)local_b0 + 4);
    puVar2 = local_84;
    puVar7 = local_80;
    local_54 = local_88;
  } while (local_b0 != (undefined *)0xc);
  FUN_00026bb0/*=Py_DECREF*/(puVar10);
  FUN_00026bb0/*=Py_DECREF*/(puVar12);
  iVar5 = FUN_000265b0/*=__Pyx_SetAttrStr*/(param_1,DAT_0015e5ac/*=isCalibrateFlg*/,&_Py_FalseStruct);
  if (iVar5 < 0) {
    puVar10 = (undefined *)0x0;
    local_b0 = (undefined *)0x0;
    local_a8 = 0xe9f2;
    local_a4 = 0x651;
    local_ac = (undefined *)0x0;
    local_b4 = (undefined *)0x0;
    local_9c = (undefined *)0x0;
    local_94 = (undefined *)0x0;
    puVar4 = (undefined *)0x0;
    local_98 = (undefined *)0x0;
    local_a0 = (undefined *)0x0;
    local_8c = (undefined *)0x0;
    local_90 = (undefined *)0x0;
    puVar12 = (undefined *)0x0;
    puVar7 = (undefined *)0x0;
    puVar2 = (undefined *)0x0;
    puVar3 = (undefined *)0x0;
    puVar8 = (undefined *)0x0;
    puVar9 = (undefined *)0x0;
  }
  else {
    puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d618/*=disturb_ctl*/);
    if (puVar7 == (undefined *)0x0) {
      local_a8 = 0xe9fb;
      local_a4 = 0x652;
      puVar4 = (undefined *)0x0;
      puVar10 = (undefined *)0x0;
      local_b4 = (undefined *)0x0;
      puVar12 = (undefined *)0x0;
      puVar2 = (undefined *)0x0;
      puVar3 = (undefined *)0x0;
      puVar8 = (undefined *)0x0;
      puVar9 = (undefined *)0x0;
      local_b0 = (undefined *)0x0;
      local_ac = (undefined *)0x0;
      local_a0 = (undefined *)0x0;
      local_9c = (undefined *)0x0;
      local_98 = (undefined *)0x0;
      local_94 = (undefined *)0x0;
      local_90 = (undefined *)0x0;
      local_8c = (undefined *)0x0;
    }
    else {
      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar7 + 4),&PyMethod_Type);
      if ((iVar5 == 0) || (iVar5 = *(int *)(puVar7 + 0xc), iVar5 == 0)) {
        iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(puVar7,&_Py_FalseStruct);
        iVar5 = 0;
      }
      else {
        puVar2 = *(undefined **)(puVar7 + 8);
        FUN_00027a8c/*=Py_INCREF*/(iVar5);
        FUN_00027a8c/*=Py_INCREF*/(puVar2);
        FUN_00026bb0/*=Py_DECREF*/(puVar7);
        iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,&_Py_FalseStruct);
        puVar7 = puVar2;
      }
      FUN_00027104/*=Py_XDECREF*/(iVar5);
      if (iVar6 == 0) {
        local_a8 = 0xea09;
        local_a4 = 0x652;
        puVar4 = (undefined *)0x0;
        puVar10 = (undefined *)0x0;
        local_b4 = (undefined *)0x0;
        puVar12 = (undefined *)0x0;
        puVar2 = (undefined *)0x0;
        puVar3 = (undefined *)0x0;
        puVar8 = (undefined *)0x0;
        puVar9 = (undefined *)0x0;
        local_b0 = (undefined *)0x0;
        local_ac = (undefined *)0x0;
        local_a0 = (undefined *)0x0;
        local_9c = (undefined *)0x0;
        local_98 = (undefined *)0x0;
        local_94 = (undefined *)0x0;
        local_90 = (undefined *)0x0;
        local_8c = (undefined *)0x0;
      }
      else {
        FUN_00026bb0/*=Py_DECREF*/(puVar7);
        FUN_00026bb0/*=Py_DECREF*/(iVar6);
        puVar12 = (undefined *)FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(DAT_0015cc24,local_70);
        if (puVar12 == (undefined *)0x0) {
          local_a8 = 0xea15;
          local_a4 = 0x654;
          puVar4 = (undefined *)0x0;
          puVar10 = (undefined *)0x0;
          local_b4 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          puVar2 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_ac = (undefined *)0x0;
          local_a0 = (undefined *)0x0;
          local_9c = (undefined *)0x0;
          local_98 = (undefined *)0x0;
          local_94 = (undefined *)0x0;
          local_90 = (undefined *)0x0;
          local_8c = (undefined *)0x0;
        }
        else if (*(int *)(local_70 + 8) == -1) {
          puVar10 = (undefined *)0x0;
          local_b0 = (undefined *)0x0;
          local_a8 = 0xea17;
          local_a4 = 0x654;
          local_ac = (undefined *)0x0;
          local_b4 = (undefined *)0x0;
          local_9c = (undefined *)0x0;
          local_94 = (undefined *)0x0;
          puVar4 = (undefined *)0x0;
          local_98 = (undefined *)0x0;
          local_a0 = (undefined *)0x0;
          local_8c = (undefined *)0x0;
          local_90 = (undefined *)0x0;
          puVar7 = (undefined *)0x0;
          puVar2 = (undefined *)0x0;
          puVar3 = (undefined *)0x0;
          puVar8 = (undefined *)0x0;
          puVar9 = (undefined *)0x0;
        }
        else {
          puVar7 = (undefined *)PyLong_FromSsize_t();
          if (puVar7 == (undefined *)0x0) {
            local_a8 = 0xea18;
            local_a4 = 0x654;
            puVar4 = (undefined *)0x0;
            puVar10 = (undefined *)0x0;
            local_b4 = (undefined *)0x0;
            puVar2 = (undefined *)0x0;
            puVar3 = (undefined *)0x0;
            puVar8 = (undefined *)0x0;
            puVar9 = (undefined *)0x0;
            local_b0 = (undefined *)0x0;
            local_ac = (undefined *)0x0;
            local_a0 = (undefined *)0x0;
            local_9c = (undefined *)0x0;
            local_98 = (undefined *)0x0;
            local_94 = (undefined *)0x0;
            local_90 = (undefined *)0x0;
            local_8c = (undefined *)0x0;
          }
          else {
            puVar3 = (undefined *)PyNumber_TrueDivide(puVar12,puVar7);
            if (puVar3 == (undefined *)0x0) {
              local_a8 = 0xea1a;
              local_a4 = 0x654;
              puVar4 = (undefined *)0x0;
              puVar10 = (undefined *)0x0;
              local_b4 = (undefined *)0x0;
              puVar2 = (undefined *)0x0;
              puVar8 = (undefined *)0x0;
              puVar9 = (undefined *)0x0;
              local_b0 = (undefined *)0x0;
              local_ac = (undefined *)0x0;
              local_a0 = (undefined *)0x0;
              local_9c = (undefined *)0x0;
              local_98 = (undefined *)0x0;
              local_94 = (undefined *)0x0;
              local_90 = (undefined *)0x0;
              local_8c = (undefined *)0x0;
            }
            else {
              puVar10 = (undefined *)0x0;
              FUN_00026bb0/*=Py_DECREF*/(puVar12);
              FUN_00026bb0/*=Py_DECREF*/(puVar7);
              iVar5 = FUN_0002d850(local_60,2,puVar3,1,0);
              if (iVar5 < 0) {
                local_b0 = (undefined *)0x0;
                local_ac = (undefined *)0x0;
                local_a8 = 0xea1e;
                local_a4 = 0x654;
                local_b4 = (undefined *)0x0;
                local_9c = (undefined *)0x0;
                local_94 = (undefined *)0x0;
                local_98 = (undefined *)0x0;
                puVar4 = (undefined *)0x0;
                local_a0 = (undefined *)0x0;
                local_8c = (undefined *)0x0;
                local_90 = (undefined *)0x0;
                puVar12 = (undefined *)0x0;
                puVar7 = (undefined *)0x0;
                puVar2 = (undefined *)0x0;
                puVar8 = (undefined *)0x0;
                puVar9 = (undefined *)0x0;
              }
              else {
                FUN_00026bb0/*=Py_DECREF*/(puVar3);
                puVar3 = (undefined *)PyList_New(0);
                if (puVar3 == (undefined *)0x0) {
                  local_a8 = 0xea28;
                  local_a4 = 0x655;
                  puVar4 = (undefined *)0x0;
                  puVar10 = (undefined *)0x0;
                  local_b4 = (undefined *)0x0;
                  puVar12 = (undefined *)0x0;
                  puVar7 = (undefined *)0x0;
                  puVar2 = (undefined *)0x0;
                  puVar8 = (undefined *)0x0;
                  puVar9 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a0 = (undefined *)0x0;
                  local_9c = (undefined *)0x0;
                  local_98 = (undefined *)0x0;
                  local_94 = (undefined *)0x0;
                  local_90 = (undefined *)0x0;
                  local_8c = (undefined *)0x0;
                }
                else {
                  FUN_00027a8c/*=Py_INCREF*/(local_7c);
                  do {
                    if (*(int *)(local_7c + 8) <= (int)puVar10) {
                      FUN_00026bb0/*=Py_DECREF*/(local_7c);
                      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e040/*=pres*/);
                      if (puVar7 == (undefined *)0x0) {
                        local_a8 = 0xea38;
                        local_a4 = 0x655;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_90 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      iVar5 = FUN_000265b0/*=__Pyx_SetAttrStr*/(puVar7,DAT_0015e50c/*=tri_hold*/,puVar3);
                      if (iVar5 < 0) {
                        puVar10 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_a8 = 0xea3a;
                        local_a4 = 0x655;
                        local_ac = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        puVar4 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        local_90 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(puVar3);
                      FUN_00026bb0/*=Py_DECREF*/(puVar7);
                      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5b4/*=clr_pose*/);
                      if (puVar7 == (undefined *)0x0) {
                        local_a8 = 0xea45;
                        local_a4 = 0x657;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar3 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_90 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      puVar3 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar7,0);
                      if (puVar3 == (undefined *)0x0) {
                        local_a8 = 0xea47;
                        local_a4 = 0x657;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_90 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(puVar7);
                      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5b4/*=clr_pose*/);
                      if (puVar7 == (undefined *)0x0) {
                        local_a8 = 0xea4a;
                        local_a4 = 0x657;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_90 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      puVar12 = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar7,1,0);
                      if (puVar12 == (undefined *)0x0) {
                        local_a8 = 0xea4c;
                        local_a4 = 0x657;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_90 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(puVar7);
                      puVar7 = (undefined *)FUN_0002d7f8(local_60,2,0);
                      if (puVar7 == (undefined *)0x0) {
                        local_a8 = 0xea4f;
                        local_a4 = 0x657;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_90 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      local_90 = (undefined *)PyList_New(3);
                      if (local_90 == (undefined *)0x0) {
                        local_a8 = 0xea51;
                        local_a4 = 0x657;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      puVar11 = *(undefined4 **)(local_90 + 0xc);
                      puVar11[1] = puVar12;
                      puVar11[2] = puVar7;
                      *puVar11 = puVar3;
                      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6d4/*=gcode_move*/);
                      if (puVar7 == (undefined *)0x0) {
                        puVar10 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        puVar4 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        local_a8 = 0xea66;
                        local_a4 = 0x659;
                        puVar12 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar3 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      puVar12 = (undefined *)FUN_0002d7f8(local_90,0);
                      if (puVar12 == (undefined *)0x0) {
                        local_a8 = 0xea68;
                        local_a4 = 0x659;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar3 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      puVar3 = (undefined *)FUN_0002d7f8(local_90,1,0);
                      if (puVar3 == (undefined *)0x0) {
                        local_a8 = 0xea6a;
                        local_a4 = 0x659;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      puVar4 = (undefined *)PyList_New(2);
                      if (puVar4 == (undefined *)0x0) {
                        local_a8 = 0xea6c;
                        local_a4 = 0x659;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      puVar11 = *(undefined4 **)(puVar4 + 0xc);
                      *puVar11 = puVar12;
                      puVar11[1] = puVar3;
                      puVar3 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5b0/*=rdy_sped*/);
                      if (puVar3 == (undefined *)0x0) {
                        local_a8 = 0xea74;
                        local_a4 = 0x659;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar7 + 4),&PyMethod_Type);
                      puVar2 = puVar7;
                      if (iVar5 == 0) {
                        puVar12 = (undefined *)0x0;
                        iVar5 = 0;
                      }
                      else {
                        puVar12 = *(undefined **)(puVar7 + 0xc);
                        if (puVar12 == (undefined *)0x0) {
                          iVar5 = 0;
                        }
                        else {
                          puVar2 = *(undefined **)(puVar7 + 8);
                          FUN_00027a8c/*=Py_INCREF*/(puVar12);
                          FUN_00027a8c/*=Py_INCREF*/(puVar2);
                          iVar5 = 1;
                          FUN_00026bb0/*=Py_DECREF*/(puVar7);
                        }
                      }
                      uVar15 = *(undefined4 *)(puVar2 + 4);
                      iVar13 = iVar5 + 2;
                      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyFunction_Type);
                      puVar7 = puVar2;
                      if (iVar6 == 0) {
                        iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyCFunction_Type);
                        if (((iVar6 != 0) ||
                            (iVar6 = PyType_IsSubtype(uVar15,&PyCFunction_Type), iVar6 != 0)) &&
                           ((*(uint *)(*(int *)(puVar2 + 8) + 8) & 0xffffff8d) == 0x80)) {
                          local_38[0] = puVar4;
                          local_38[1] = puVar3;
                          iVar5 = FUN_000260b8(puVar2,local_38 + -iVar5,iVar13);
                          if (iVar5 != 0) goto LAB_000694e4;
                          local_a8 = 0xea8f;
                          local_a4 = 0x659;
                          puVar10 = (undefined *)0x0;
                          local_b4 = (undefined *)0x0;
                          puVar2 = (undefined *)0x0;
                          puVar8 = (undefined *)0x0;
                          puVar9 = (undefined *)0x0;
                          local_b0 = (undefined *)0x0;
                          local_ac = (undefined *)0x0;
                          local_a0 = (undefined *)0x0;
                          local_9c = (undefined *)0x0;
                          local_98 = (undefined *)0x0;
                          local_94 = (undefined *)0x0;
                          local_8c = (undefined *)0x0;
                          goto LAB_00065a30;
                        }
                        local_b4 = (undefined *)PyTuple_New(iVar13);
                        if (local_b4 == (undefined *)0x0) {
                          local_a8 = 0xea97;
                          local_a4 = 0x659;
                          puVar10 = (undefined *)0x0;
                          puVar2 = (undefined *)0x0;
                          puVar8 = (undefined *)0x0;
                          puVar9 = (undefined *)0x0;
                          local_b0 = (undefined *)0x0;
                          local_ac = (undefined *)0x0;
                          local_a0 = (undefined *)0x0;
                          local_9c = (undefined *)0x0;
                          local_98 = (undefined *)0x0;
                          local_94 = (undefined *)0x0;
                          local_8c = (undefined *)0x0;
                          goto LAB_00065a30;
                        }
                        if (puVar12 != (undefined *)0x0) {
                          *(undefined **)(local_b4 + 0xc) = puVar12;
                        }
                        *(undefined **)(local_b4 + iVar5 * 4 + 0xc) = puVar4;
                        *(undefined **)(local_b4 + iVar5 * 4 + 0x10) = puVar3;
                        iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar2,local_b4,0);
                        if (iVar5 == 0) {
                          local_a8 = 0xeaa2;
                          local_a4 = 0x659;
                          puVar4 = (undefined *)0x0;
                          puVar10 = (undefined *)0x0;
                          puVar12 = (undefined *)0x0;
                          puVar2 = (undefined *)0x0;
                          puVar3 = (undefined *)0x0;
                          puVar8 = (undefined *)0x0;
                          puVar9 = (undefined *)0x0;
                          local_b0 = (undefined *)0x0;
                          local_ac = (undefined *)0x0;
                          local_a0 = (undefined *)0x0;
                          local_9c = (undefined *)0x0;
                          local_98 = (undefined *)0x0;
                          local_94 = (undefined *)0x0;
                          local_8c = (undefined *)0x0;
                          goto LAB_00065a30;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(local_b4);
                      }
                      else {
                        local_38[0] = puVar4;
                        local_38[1] = puVar3;
                        iVar5 = FUN_0002e684(puVar2,local_38 + -iVar5,iVar13);
                        if (iVar5 == 0) {
                          local_a8 = 0xea85;
                          local_a4 = 0x659;
                          puVar10 = (undefined *)0x0;
                          local_b4 = (undefined *)0x0;
                          puVar2 = (undefined *)0x0;
                          puVar8 = (undefined *)0x0;
                          puVar9 = (undefined *)0x0;
                          local_b0 = (undefined *)0x0;
                          local_ac = (undefined *)0x0;
                          local_a0 = (undefined *)0x0;
                          local_9c = (undefined *)0x0;
                          local_98 = (undefined *)0x0;
                          local_94 = (undefined *)0x0;
                          local_8c = (undefined *)0x0;
                          goto LAB_00065a30;
                        }
LAB_000694e4:
                        FUN_00027104/*=Py_XDECREF*/(puVar12);
                        FUN_00026bb0/*=Py_DECREF*/(puVar4);
                        FUN_00026bb0/*=Py_DECREF*/(puVar3);
                      }
                      FUN_00026bb0/*=Py_DECREF*/(puVar2);
                      FUN_00026bb0/*=Py_DECREF*/(iVar5);
                      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6d4/*=gcode_move*/);
                      if (puVar7 == (undefined *)0x0) {
                        local_a8 = 0xeab0;
                        local_a4 = 0x65a;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar3 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      local_b4 = (undefined *)FUN_0002d7f8(local_90,0);
                      if (local_b4 == (undefined *)0x0) {
                        local_a8 = 0xeab2;
                        local_a4 = 0x65a;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar3 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      puVar3 = (undefined *)FUN_0002d7f8(local_90,1,0);
                      if (puVar3 == (undefined *)0x0) {
                        local_a8 = 0xeab4;
                        local_a4 = 0x65a;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      puVar4 = (undefined *)FUN_0002d7f8(local_90,2,0);
                      if (puVar4 == (undefined *)0x0) {
                        local_a8 = 0xeab6;
                        local_a4 = 0x65a;
                        puVar10 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      puVar12 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5b8/*=clr_zpre*/);
                      if (puVar12 == (undefined *)0x0) {
                        local_a8 = 0xeab8;
                        local_a4 = 0x65a;
                        puVar10 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      puVar9 = (undefined *)PyNumber_Add(puVar4,puVar12);
                      if (puVar9 == (undefined *)0x0) {
                        local_a8 = 0xeaba;
                        local_a4 = 0x65a;
                        puVar10 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(puVar4);
                      FUN_00026bb0/*=Py_DECREF*/(puVar12);
                      puVar12 = (undefined *)PyList_New(3);
                      if (puVar12 == (undefined *)0x0) {
                        local_a8 = 0xeabe;
                        local_a4 = 0x65a;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      puVar11 = *(undefined4 **)(puVar12 + 0xc);
                      *puVar11 = local_b4;
                      puVar11[1] = puVar3;
                      puVar11[2] = puVar9;
                      puVar9 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5b0/*=rdy_sped*/);
                      if (puVar9 == (undefined *)0x0) {
                        local_a8 = 0xeac9;
                        local_a4 = 0x65a;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar3 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(puVar7 + 4),&PyMethod_Type);
                      puVar2 = puVar7;
                      if (iVar5 == 0) {
                        iVar5 = 0;
                        puVar3 = (undefined *)0x0;
                      }
                      else {
                        puVar3 = *(undefined **)(puVar7 + 0xc);
                        if (puVar3 == (undefined *)0x0) {
                          iVar5 = 0;
                        }
                        else {
                          puVar2 = *(undefined **)(puVar7 + 8);
                          FUN_00027a8c/*=Py_INCREF*/(puVar3);
                          FUN_00027a8c/*=Py_INCREF*/(puVar2);
                          iVar5 = 1;
                          FUN_00026bb0/*=Py_DECREF*/(puVar7);
                        }
                      }
                      iVar13 = iVar5 + 2;
                      uVar15 = *(undefined4 *)(puVar2 + 4);
                      iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyFunction_Type);
                      puVar7 = puVar2;
                      if (iVar6 == 0) {
                        iVar6 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyCFunction_Type);
                        if (((iVar6 != 0) ||
                            (iVar6 = PyType_IsSubtype(uVar15,&PyCFunction_Type), iVar6 != 0)) &&
                           ((*(uint *)(*(int *)(puVar2 + 8) + 8) & 0xffffff8d) == 0x80)) {
                          local_38[0] = puVar12;
                          local_38[1] = puVar9;
                          iVar5 = FUN_000260b8(puVar2,local_38 + -iVar5,iVar13);
                          if (iVar5 != 0) goto LAB_000697e4;
                          local_a8 = 0xeae4;
                          local_a4 = 0x65a;
                          puVar4 = (undefined *)0x0;
                          puVar10 = (undefined *)0x0;
                          local_b4 = (undefined *)0x0;
                          puVar2 = (undefined *)0x0;
                          puVar8 = (undefined *)0x0;
                          local_b0 = (undefined *)0x0;
                          local_ac = (undefined *)0x0;
                          local_a0 = (undefined *)0x0;
                          local_9c = (undefined *)0x0;
                          local_98 = (undefined *)0x0;
                          local_94 = (undefined *)0x0;
                          local_8c = (undefined *)0x0;
                          goto LAB_00065a30;
                        }
                        local_b4 = (undefined *)PyTuple_New(iVar13);
                        if (local_b4 == (undefined *)0x0) {
                          local_a8 = 0xeaec;
                          local_a4 = 0x65a;
                          puVar4 = (undefined *)0x0;
                          puVar10 = (undefined *)0x0;
                          puVar2 = (undefined *)0x0;
                          puVar8 = (undefined *)0x0;
                          local_b0 = (undefined *)0x0;
                          local_ac = (undefined *)0x0;
                          local_a0 = (undefined *)0x0;
                          local_9c = (undefined *)0x0;
                          local_98 = (undefined *)0x0;
                          local_94 = (undefined *)0x0;
                          local_8c = (undefined *)0x0;
                          goto LAB_00065a30;
                        }
                        if (puVar3 != (undefined *)0x0) {
                          *(undefined **)(local_b4 + 0xc) = puVar3;
                        }
                        *(undefined **)(local_b4 + iVar5 * 4 + 0xc) = puVar12;
                        *(undefined **)(local_b4 + iVar5 * 4 + 0x10) = puVar9;
                        iVar5 = FUN_000269c4/*=__Pyx_PyObject_Call*/(puVar2,local_b4,0);
                        if (iVar5 == 0) {
                          local_a8 = 0xeaf7;
                          local_a4 = 0x65a;
                          puVar4 = (undefined *)0x0;
                          puVar10 = (undefined *)0x0;
                          puVar12 = (undefined *)0x0;
                          puVar2 = (undefined *)0x0;
                          puVar3 = (undefined *)0x0;
                          puVar8 = (undefined *)0x0;
                          puVar9 = (undefined *)0x0;
                          local_b0 = (undefined *)0x0;
                          local_ac = (undefined *)0x0;
                          local_a0 = (undefined *)0x0;
                          local_9c = (undefined *)0x0;
                          local_98 = (undefined *)0x0;
                          local_94 = (undefined *)0x0;
                          local_8c = (undefined *)0x0;
                          goto LAB_00065a30;
                        }
                        FUN_00026bb0/*=Py_DECREF*/(local_b4);
                      }
                      else {
                        local_38[0] = puVar12;
                        local_38[1] = puVar9;
                        iVar5 = FUN_0002e684(puVar2,local_38 + -iVar5,iVar13);
                        if (iVar5 == 0) {
                          local_a8 = 0xeada;
                          local_a4 = 0x65a;
                          puVar4 = (undefined *)0x0;
                          puVar10 = (undefined *)0x0;
                          local_b4 = (undefined *)0x0;
                          puVar2 = (undefined *)0x0;
                          puVar8 = (undefined *)0x0;
                          local_b0 = (undefined *)0x0;
                          local_ac = (undefined *)0x0;
                          local_a0 = (undefined *)0x0;
                          local_9c = (undefined *)0x0;
                          local_98 = (undefined *)0x0;
                          local_94 = (undefined *)0x0;
                          local_8c = (undefined *)0x0;
                          goto LAB_00065a30;
                        }
LAB_000697e4:
                        FUN_00027104/*=Py_XDECREF*/(puVar3);
                        FUN_00026bb0/*=Py_DECREF*/(puVar12);
                        FUN_00026bb0/*=Py_DECREF*/(puVar9);
                      }
                      FUN_00026bb0/*=Py_DECREF*/(puVar2);
                      FUN_00026bb0/*=Py_DECREF*/(iVar5);
                      puVar7 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015dd00/*=gcode*/);
                      if (puVar7 == (undefined *)0x0) {
                        local_a8 = 0xeb05;
                        local_a4 = 0x65c;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar3 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      local_b4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(puVar7,DAT_0015d688/*=run_script_from_command*/);
                      if (local_b4 == (undefined *)0x0) {
                        local_a8 = 0xeb07;
                        local_a4 = 0x65c;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar3 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(puVar7);
                      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(*(undefined4 *)(local_b4 + 4),&PyMethod_Type);
                      if ((iVar5 == 0) || (iVar5 = *(int *)(local_b4 + 0xc), iVar5 == 0)) {
                        iVar5 = 0;
                        iVar6 = FUN_00030290/*=__Pyx_PyObject_CallOneArg*/(local_b4,DAT_0015e5bc/*=SET_VELOCITY_LIMIT ACCEL=5000 ACCEL_TO_DECEL=30000*/);
                      }
                      else {
                        puVar2 = *(undefined **)(local_b4 + 8);
                        FUN_00027a8c/*=Py_INCREF*/(iVar5);
                        FUN_00027a8c/*=Py_INCREF*/(puVar2);
                        FUN_00026bb0/*=Py_DECREF*/(local_b4);
                        iVar6 = FUN_00030164/*=__Pyx_PyObject_Call2Args*/(puVar2,iVar5,DAT_0015e5bc/*=SET_VELOCITY_LIMIT ACCEL=5000 ACCEL_TO_DECEL=30000*/);
                        local_b4 = puVar2;
                      }
                      FUN_00027104/*=Py_XDECREF*/(iVar5);
                      if (iVar6 == 0) {
                        local_a8 = 0xeb16;
                        local_a4 = 0x65c;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar7 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar3 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(local_b4);
                      FUN_00026bb0/*=Py_DECREF*/(iVar6);
                      puVar8 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5b4/*=clr_pose*/);
                      if (puVar8 == (undefined *)0x0) {
                        local_a8 = 0xeb22;
                        local_a4 = 0x65e;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar7 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar3 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        local_8c = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      local_8c = (undefined *)FUN_0002d990/*=__Pyx_GetItemInt*/(puVar8,2,0);
                      if (local_8c == (undefined *)0x0) {
                        local_a8 = 0xeb24;
                        local_a4 = 0x65e;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        local_b4 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar7 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar3 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(puVar8);
                      local_b4 = (undefined *)FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015e5c0/*=clr_cnt*/);
                      if (local_b4 == (undefined *)0x0) {
                        local_a8 = 0xeb31;
                        local_a4 = 0x660;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar7 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar3 = (undefined *)0x0;
                        puVar8 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      puVar8 = (undefined *)PyTuple_New(3);
                      uVar15 = DAT_0015ccc4;
                      if (puVar8 == (undefined *)0x0) {
                        local_a8 = 0xeb33;
                        local_a4 = 0x660;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar7 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar3 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      FUN_00027a8c/*=Py_INCREF*/(DAT_0015ccc4);
                      *(undefined4 *)(puVar8 + 0xc) = uVar15;
                      *(undefined **)(puVar8 + 0x10) = local_b4;
                      FUN_00027a8c/*=Py_INCREF*/();
                      *(undefined4 *)(puVar8 + 0x14) = uVar15;
                      local_b4 = (undefined *)FUN_000269c4/*=__Pyx_PyObject_Call*/(DAT_0015cc04,puVar8,0);
                      if (local_b4 == (undefined *)0x0) {
                        local_a8 = 0xeb3e;
                        local_a4 = 0x660;
                        puVar4 = (undefined *)0x0;
                        puVar10 = (undefined *)0x0;
                        puVar12 = (undefined *)0x0;
                        puVar7 = (undefined *)0x0;
                        puVar2 = (undefined *)0x0;
                        puVar3 = (undefined *)0x0;
                        puVar9 = (undefined *)0x0;
                        local_b0 = (undefined *)0x0;
                        local_ac = (undefined *)0x0;
                        local_a0 = (undefined *)0x0;
                        local_9c = (undefined *)0x0;
                        local_98 = (undefined *)0x0;
                        local_94 = (undefined *)0x0;
                        goto LAB_00065a30;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(puVar8);
                      uVar15 = *(undefined4 *)(local_b4 + 4);
                      iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyList_Type);
                      if ((iVar5 == 0) && (iVar5 = FUN_00027688/*=Py_IS_TYPE*/(uVar15,&PyTuple_Type), iVar5 == 0))
                      {
                        puVar8 = (undefined *)PyObject_GetIter(local_b4);
                        if (puVar8 == (undefined *)0x0) {
                          local_a8 = 0xeb45;
                          local_a4 = 0x660;
                          puVar4 = (undefined *)0x0;
                          puVar10 = (undefined *)0x0;
                          puVar12 = (undefined *)0x0;
                          puVar7 = (undefined *)0x0;
                          puVar2 = (undefined *)0x0;
                          puVar3 = (undefined *)0x0;
                          puVar9 = (undefined *)0x0;
                          local_b0 = (undefined *)0x0;
                          local_ac = (undefined *)0x0;
                          local_a0 = (undefined *)0x0;
                          local_9c = (undefined *)0x0;
                          local_98 = (undefined *)0x0;
                          local_94 = (undefined *)0x0;
                          goto LAB_00065a30;
                        }
                        pcVar14 = *(code **)(*(int *)(puVar8 + 4) + 0x70);
                        if (pcVar14 == (code *)0x0) {
                          puVar10 = (undefined *)0x0;
                          local_b0 = (undefined *)0x0;
                          local_a8 = 0xeb47;
                          local_a4 = 0x660;
                          local_ac = (undefined *)0x0;
                          local_9c = (undefined *)0x0;
                          local_94 = (undefined *)0x0;
                          puVar4 = (undefined *)0x0;
                          local_98 = (undefined *)0x0;
                          local_a0 = (undefined *)0x0;
                          puVar12 = (undefined *)0x0;
                          puVar7 = (undefined *)0x0;
                          puVar2 = (undefined *)0x0;
                          puVar3 = (undefined *)0x0;
                          puVar9 = (undefined *)0x0;
                          goto LAB_00065a30;
                        }
                        iVar5 = -1;
                      }
                      else {
                        pcVar14 = (code *)0x0;
                        iVar5 = 0;
                        FUN_00027a8c/*=Py_INCREF*/(local_b4);
                        puVar8 = local_b4;
                      }
                      FUN_00026bb0/*=Py_DECREF*/(local_b4);
                      local_94 = (undefined *)0x0;
                      local_98 = (undefined *)0x0;
                      local_a0 = (undefined *)0x0;
                      goto LAB_00069a10;
                    }
                    puVar2 = *(undefined **)(*(int *)(local_7c + 0xc) + (int)puVar10 * 4);
                    puVar10 = puVar10 + 1;
                    FUN_00027a8c/*=Py_INCREF*/(puVar2);
                    FUN_00027104/*=Py_XDECREF*/(local_78);
                    iVar5 = FUN_00027f04(puVar3,puVar2);
                    local_78 = puVar2;
                  } while (iVar5 == 0);
                  puVar10 = (undefined *)0x0;
                  local_b0 = (undefined *)0x0;
                  local_ac = (undefined *)0x0;
                  local_a8 = 0xea35;
                  local_a4 = 0x655;
                  local_b4 = (undefined *)0x0;
                  local_9c = (undefined *)0x0;
                  local_94 = (undefined *)0x0;
                  puVar4 = (undefined *)0x0;
                  local_98 = (undefined *)0x0;
                  local_a0 = (undefined *)0x0;
                  local_8c = (undefined *)0x0;
                  local_90 = (undefined *)0x0;
                  puVar12 = (undefined *)0x0;
                  puVar7 = local_7c;
                  puVar2 = (undefined *)0x0;
                  puVar8 = (undefined *)0x0;
                  puVar9 = (undefined *)0x0;
                }
              }
            }
          }
        }
      }
    }
  }
LAB_00065a30:
  FUN_00027104/*=Py_XDECREF*/(puVar12);
  puVar12 = (undefined *)0x0;
  FUN_00027104/*=Py_XDECREF*/(puVar2);
  FUN_00027104/*=Py_XDECREF*/(puVar3);
  FUN_00027104/*=Py_XDECREF*/(puVar4);
  FUN_00027104/*=Py_XDECREF*/(puVar7);
  FUN_00027104/*=Py_XDECREF*/(local_b4);
  FUN_00027104/*=Py_XDECREF*/(local_ac);
  FUN_00027104/*=Py_XDECREF*/(puVar8);
  FUN_00027104/*=Py_XDECREF*/(local_b0);
  FUN_00027104/*=Py_XDECREF*/(puVar9);
  FUN_00027104/*=Py_XDECREF*/(puVar10);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.cmd_NOZZLE_CLEAR",local_a8,local_a4,
               "klippy/extras/prtouch_v3_wrapper.py");
LAB_0006b990:
  FUN_00027104/*=Py_XDECREF*/(local_68);
  FUN_00027104/*=Py_XDECREF*/(local_50);
  FUN_00027104/*=Py_XDECREF*/(local_5c);
  FUN_00027104/*=Py_XDECREF*/(local_58);
  FUN_00027104/*=Py_XDECREF*/(local_60);
  FUN_00027104/*=Py_XDECREF*/(local_64);
  FUN_00027104/*=Py_XDECREF*/(local_6c);
  FUN_00027104/*=Py_XDECREF*/(local_70);
  FUN_00027104/*=Py_XDECREF*/(local_74);
  FUN_00027104/*=Py_XDECREF*/(local_7c);
  FUN_00027104/*=Py_XDECREF*/(local_84);
  FUN_00027104/*=Py_XDECREF*/(local_80);
  FUN_00027104/*=Py_XDECREF*/(local_88);
  FUN_00027104/*=Py_XDECREF*/(local_90);
  FUN_00027104/*=Py_XDECREF*/(local_8c);
  FUN_00027104/*=Py_XDECREF*/(local_a0);
  FUN_00027104/*=Py_XDECREF*/(local_98);
  FUN_00027104/*=Py_XDECREF*/(local_94);
  FUN_00027104/*=Py_XDECREF*/(local_9c);
  FUN_00027104/*=Py_XDECREF*/(local_78);
  return puVar12;
}


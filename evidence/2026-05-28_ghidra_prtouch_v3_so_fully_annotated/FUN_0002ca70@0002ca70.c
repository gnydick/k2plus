/* FUN_0002ca70 @ 0002ca70 */

int FUN_0002ca70(undefined4 param_1)

{
  undefined *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  puVar1 = (undefined *)FUN_00028174(DAT_0015cc6c,DAT_0015d10c,0);
  if (puVar1 == (undefined *)0x0) {
    puVar1 = &_Py_NoneStruct;
    FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
    uVar3 = 0x96c9;
  }
  else {
    *(undefined4 *)(puVar1 + 8) = param_1;
    FUN_00027a8c/*=Py_INCREF*/(param_1);
    iVar2 = FUN_0002ca38(DAT_0015dac4,puVar1,DAT_0015d574/*=genexpr*/,DAT_0015dc5c/*=PRTouchEndstopWrapper.probe_outlier_check.<locals>.genexpr*/,DAT_0015dc60/*=extras.prtouch_v3_wrapper*/);
    if (iVar2 != 0) {
      FUN_00026bb0/*=Py_DECREF*/(puVar1);
      return iVar2;
    }
    uVar3 = 0x96d1;
  }
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper.probe_outlier_check.genexpr",uVar3,
               0x431,"klippy/extras/prtouch_v3_wrapper.py");
  FUN_00026bb0/*=Py_DECREF*/(puVar1);
  return 0;
}


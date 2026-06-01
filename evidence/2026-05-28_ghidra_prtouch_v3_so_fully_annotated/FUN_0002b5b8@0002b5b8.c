/* FUN_0002b5b8 @ 0002b5b8 */

undefined *
FUN_0002b5b8(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  undefined4 uVar4;
  
  iVar1 = FUN_00026ad8/*=__Pyx_GetAttrStr*/(param_1,DAT_0015d6ac/*=print_msg*/,param_3,param_4,param_1,param_2);
  if (iVar1 == 0) {
    uVar4 = 0x85a8;
  }
  else {
    iVar2 = FUN_000269c4/*=__Pyx_PyObject_Call*/(iVar1,DAT_0015d0a8,0);
    if (iVar2 != 0) {
      FUN_00026bb0/*=Py_DECREF*/(iVar1);
      FUN_00026bb0/*=Py_DECREF*/(iVar2);
      puVar3 = &_Py_NoneStruct;
      FUN_00027a8c/*=Py_INCREF*/(&_Py_NoneStruct);
      return puVar3;
    }
    uVar4 = 0x85aa;
  }
  FUN_00027104/*=Py_XDECREF*/(iVar1);
  FUN_00027104/*=Py_XDECREF*/(0);
  FUN_00028ae4("extras.prtouch_v3_wrapper.PRTouchEndstopWrapper._handle_homing_move_begin",uVar4,
               0x38b,"klippy/extras/prtouch_v3_wrapper.py");
  return (undefined *)0x0;
}


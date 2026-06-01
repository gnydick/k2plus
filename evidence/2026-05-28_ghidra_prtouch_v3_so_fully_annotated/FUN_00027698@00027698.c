/* FUN_00027698 @ 00027698 */

undefined4 FUN_00027698(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 auStack_3c [36];
  
  uVar2 = *(undefined4 *)(param_1 + 4);
  iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar2,&PyFloat_Type);
  if (iVar1 == 0) {
    iVar1 = FUN_00027688/*=Py_IS_TYPE*/(uVar2,&PyLong_Type);
    if (iVar1 == 0) {
      uVar2 = PyObject_Format(param_1,param_2);
      return uVar2;
    }
    _PyUnicodeWriter_Init(auStack_3c);
    iVar1 = _PyLong_FormatAdvancedWriter(auStack_3c,param_1,param_2,0,*(undefined4 *)(param_2 + 8));
  }
  else {
    _PyUnicodeWriter_Init(auStack_3c);
    iVar1 = _PyFloat_FormatAdvancedWriter(auStack_3c,param_1,param_2,0,*(undefined4 *)(param_2 + 8))
    ;
  }
  if (iVar1 == -1) {
    _PyUnicodeWriter_Dealloc();
    uVar2 = 0;
  }
  else {
    uVar2 = _PyUnicodeWriter_Finish(auStack_3c);
  }
  return uVar2;
}


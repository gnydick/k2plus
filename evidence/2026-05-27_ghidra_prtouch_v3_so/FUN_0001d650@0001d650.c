/* FUN_0001d650 @ 0001d650 */

int FUN_0001d650(void)

{
  int iVar1;
  longlong lVar2;
  
  iVar1 = PyThreadState_Get();
  lVar2 = PyInterpreterState_GetID(*(undefined4 *)(iVar1 + 8));
  if (DAT_0015500c == -1 && DAT_00155008 == -1) {
    DAT_00155008 = (int)lVar2;
    DAT_0015500c = (int)((ulonglong)lVar2 >> 0x20);
    return -(uint)(lVar2 == -1);
  }
  if (lVar2 == CONCAT44(DAT_0015500c,DAT_00155008)) {
    return 0;
  }
  PyErr_SetString(PyExc_ImportError,
                  "Interpreter change detected - this module can only be loaded into one interpreter per process."
                 );
  return -1;
}


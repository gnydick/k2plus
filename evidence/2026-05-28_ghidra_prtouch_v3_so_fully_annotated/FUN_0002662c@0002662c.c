/* FUN_0002662c @ 0002662c */

void FUN_0002662c(int param_1)

{
  char *pcVar1;
  
  if (param_1 == 1) {
    pcVar1 = "";
  }
  else {
    pcVar1 = "s";
  }
  PyErr_Format(PyExc_ValueError,"need more than %zd value%.1s to unpack",param_1,pcVar1);
  return;
}


/* FUN_0001934c @ 0001934c */

undefined4 FUN_0001934c(void)

{
  undefined4 uVar1;
  char local_e0 [2];
  char local_de;
  char local_dc [2];
  char local_da;
  undefined1 auStack_d8 [204];
  
  PyOS_snprintf(local_e0,4,"%d.%d",3,9);
  uVar1 = Py_GetVersion();
  PyOS_snprintf(local_dc,4,"%s",uVar1);
  if ((local_e0[0] == local_dc[0]) && (local_de == local_da)) {
    uVar1 = 0;
  }
  else {
    PyOS_snprintf(auStack_d8,200,
                  "compiletime version %s of module \'%.100s\' does not match runtime version %s",
                  local_e0,"extras.prtouch_v3_wrapper",local_dc);
    uVar1 = PyErr_WarnEx(0,auStack_d8,1);
  }
  return uVar1;
}


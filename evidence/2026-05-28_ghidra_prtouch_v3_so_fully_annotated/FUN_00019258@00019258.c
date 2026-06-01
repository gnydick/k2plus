/* FUN_00019258 @ 00019258 */

undefined4 FUN_00019258(void)

{
  int iVar1;
  
  iVar1 = PyType_Ready(&DAT_001550ac);
  if (-1 < iVar1) {
    DAT_0015cc58 = &DAT_001550ac;
    iVar1 = PyType_Ready(&DAT_00155178);
    if (-1 < iVar1) {
      DAT_0015cc5c = &DAT_00155178;
      iVar1 = PyType_Ready(&DAT_00155244);
      if (-1 < iVar1) {
        DAT_0015cc60 = &DAT_00155244;
        iVar1 = PyType_Ready(&DAT_00155310);
        if (-1 < iVar1) {
          DAT_0015cc64 = &DAT_00155310;
          iVar1 = PyType_Ready(&DAT_001553dc);
          if (-1 < iVar1) {
            DAT_0015cc68 = &DAT_001553dc;
            iVar1 = PyType_Ready(&DAT_001554a8);
            if (-1 < iVar1) {
              DAT_0015cc6c = &DAT_001554a8;
              iVar1 = PyType_Ready(&DAT_00155574);
              if (-1 < iVar1) {
                DAT_0015cc70 = &DAT_00155574;
                iVar1 = PyType_Ready(&DAT_00155640);
                if (-1 < iVar1) {
                  DAT_0015cc74 = &DAT_00155640;
                  return 0;
                }
              }
            }
          }
        }
      }
    }
  }
  return 0xffffffff;
}


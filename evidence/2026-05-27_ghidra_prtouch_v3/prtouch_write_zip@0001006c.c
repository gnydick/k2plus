/* prtouch_write_zip @ 0001006c */

/* WARNING: Unknown calling convention */

uint32_t prtouch_write_zip(syst_zip *zip,int32_t data)

{
  uint32_t uVar1;
  uint uVar2;
  size_t __n;
  int iVar3;
  int32_t oft;
  
  uVar2 = zip->idx_tile >> 2;
  if (data != -0x80000000) {
    oft = data - zip->lst_data;
    if (oft + 0x80U < 0x100) {
      iVar3 = 0;
      __n = 1;
    }
    else if (oft + 0x8000U < 0x10000) {
      iVar3 = 1;
      __n = 2;
    }
    else if (oft + 0x800000U < 0x1000000) {
      iVar3 = 2;
      __n = 3;
    }
    else {
      iVar3 = 3;
      __n = 4;
    }
    memcpy(zip->buf_data + zip->idx_data,&oft,__n);
    zip->buf_data[~uVar2] = (byte)(iVar3 << ((zip->idx_tile & 3) << 1)) | zip->buf_data[~uVar2];
    uVar1 = zip->idx_data + __n;
    zip->idx_data = uVar1;
    zip->lst_data = data;
    zip->idx_tile = zip->idx_tile + 1;
    return uVar1 + uVar2 + 2;
  }
  return zip->idx_data + 2 + uVar2;
}


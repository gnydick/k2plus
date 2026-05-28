/* prtouch_read_zip @ 00010108 */

/* WARNING: Unknown calling convention */

uint8_t * prtouch_read_zip(syst_zip *zip)

{
  uint8_t *puVar1;
  uint32_t uVar2;
  uint uVar3;
  
  uVar2 = zip->idx_tile;
  uVar3 = ~((uint)(uVar2 == 0) + (uVar2 + 3 >> 2));
  puVar1 = zip->buf_data;
  puVar1[uVar3] = (uint8_t)uVar2;
  memcpy(zip->tmp_data,puVar1 + uVar3,zip->idx_data + 2 + (zip->idx_tile >> 2));
  zip->idx_data = 0;
  zip->buf_data = zip->out_data + 0x10;
  zip->lst_data = 0;
  zip->idx_tile = 0;
  memset(zip->out_data,0,0x50);
  return zip->tmp_data;
}


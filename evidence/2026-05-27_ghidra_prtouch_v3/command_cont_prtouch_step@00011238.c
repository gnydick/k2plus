/* command_cont_prtouch_step @ 00011238 */

/* WARNING: Unknown calling convention */

void command_cont_prtouch_step(uint32_t *args)

{
  uint32_t uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  uVar2 = ctr_lookup_encoder("resault_prtouch_step_cnt oid=%c cnt_x=%i cnt_y=%i cnt_z=%i");
  uVar1 = pr_step.oid;
  uVar3 = step_prtouch_get_cnt(pr_step.oid_xyzs[0]);
  uVar4 = step_prtouch_get_cnt(pr_step.oid_xyzs[1]);
  uVar5 = step_prtouch_get_cnt(pr_step.oid_xyzs[2]);
  command_sendf(uVar2,uVar1,uVar3,uVar4,uVar5);
  return;
}


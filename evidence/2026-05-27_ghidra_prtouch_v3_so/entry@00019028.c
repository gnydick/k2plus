/* entry @ 00019028 */

bool processEntry entry(int param_1)

{
  char cVar1;
  char *pcVar2;
  int in_r1;
  char *pcVar3;
  
  pcVar2 = (char *)(param_1 + -1);
  pcVar3 = (char *)(in_r1 + -1);
  do {
    pcVar2 = pcVar2 + 1;
    cVar1 = *pcVar2;
    pcVar3 = pcVar3 + 1;
    if (cVar1 == '\0') break;
  } while (cVar1 == *pcVar3);
  return cVar1 == *pcVar3;
}


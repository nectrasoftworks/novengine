/* FindDialogIds auto-export 004aeda0 */
/* DO NOT paste into novengine */

void FUN_004aeda0(void)

{
  char cVar1;
  short sVar2;
  int iVar3;
  short sVar4;
  
  iVar3 = 0;
  sVar4 = 0;
  do {
    (&DAT_0085d27e)[iVar3] = 0xffff;
    (&DAT_0085d280)[iVar3] = 0xffff;
    (&DAT_0085d282)[iVar3] = 0xffff;
    (&DAT_0085d284)[iVar3] = 0xffff;
    (&DAT_0085d286)[iVar3] = 0xffff;
    (&DAT_0085d288)[iVar3] = 0xffff;
    sVar2 = sVar4 + 1;
    (&DAT_00591afc)[sVar4] = 0;
    (&DAT_005926fc)[sVar4] = 0;
    (&DAT_00593f00)[sVar4] = 0;
    (&DAT_00594b00)[sVar4] = 0;
    (&DAT_00595700)[sVar4] = 0;
    iVar3 = iVar3 + 6;
    (&DAT_005932fc)[sVar4] = 0;
    sVar4 = sVar2;
  } while (sVar2 < 0x300);
  sVar4 = 0;
  iVar3 = 0;
  do {
    FUN_004ab8d0(0);
    sVar2 = FUN_004b4ee0((int)sVar4);
    if (0 < sVar2) {
      FUN_004ab3b0(DAT_00575a90,DAT_00575a94);
      if ((&DAT_00596d44)[sVar4] == 0) {
        *(undefined2 *)(DAT_005912a4 + 0xa0c + iVar3) =
             *(undefined2 *)(DAT_005912a4 + 0xa08 + iVar3);
        if (sVar4 != 0x2ff) {
          cVar1 = FUN_004703c0();
          if ((cVar1 != '\0') && ((&DAT_00596d44)[*(short *)(DAT_005912a4 + 0xa0c + iVar3)] == 0)) {
            FUN_00470120("warning: ");
            FUN_00470150(DAT_005912a4 + iVar3 + 0x6c);
            FUN_00470120(&DAT_0056d57c);
            FUN_004701f0(sVar4 + 0x80);
            FUN_00470120(") lacks target picture\n");
          }
        }
      }
      else {
        *(short *)(DAT_005912a4 + 0xa0c + iVar3) = sVar4;
      }
      cVar1 = FUN_0047b7a0(0x50494354,(int)(short)(sVar4 + 5000));
      if (cVar1 == '\0') {
        *(short *)(DAT_005912a4 + 0xa0a + iVar3) = *(short *)(DAT_005912a4 + 0xa08 + iVar3) + 5000;
        cVar1 = FUN_004703c0();
        if ((cVar1 != '\0') &&
           ((*(short *)(DAT_005912a4 + 0xa28 + iVar3) != 0 ||
            (*(short *)(DAT_005912a4 + 0xa26 + iVar3) != 0)))) {
          cVar1 = FUN_0047b7a0(0x50494354,
                               (int)(short)(*(short *)(DAT_005912a4 + 0xa08 + iVar3) + 5000));
          if (cVar1 == '\0') {
            FUN_00470120("warning: ");
            FUN_00470150(DAT_005912a4 + iVar3 + 0x6c);
            FUN_00470120(&DAT_0056d57c);
            FUN_004701f0(sVar4 + 0x80);
            FUN_00470120(") lacks shipyard picture\n");
          }
        }
      }
      else {
        *(short *)(DAT_005912a4 + 0xa0a + iVar3) = sVar4 + 5000;
      }
    }
    FUN_00497500(1);
    sVar4 = sVar4 + 1;
    iVar3 = iVar3 + 0xabc;
  } while (sVar4 < 0x300);
  return;
}


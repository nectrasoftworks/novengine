/* pilot-file io auto-export 004cd3b0 */
/* DO NOT paste into novengine */

void FUN_004cd3b0(undefined4 param_1,undefined2 *param_2,undefined2 *param_3,undefined2 *param_4)

{
  int iVar1;
  short sVar2;
  
  DAT_00863d60 = (int *)FUN_004ce300(0x63688a72,param_1);
  if (DAT_00863d60 == (int *)0x0) {
    *param_2 = 0x7ffd;
    *param_3 = 0x2008;
    *param_4 = 10;
    param_3[1] = 0xffff;
    param_4[1] = 0;
    param_3[2] = 0xffff;
    param_4[2] = 0;
    param_3[3] = 0xffff;
    param_4[3] = 0;
  }
  else {
    *param_2 = *(undefined2 *)(*DAT_00863d60 + 0x30);
    sVar2 = 0;
    do {
      iVar1 = (int)sVar2;
      param_3[iVar1] = *(undefined2 *)(*DAT_00863d60 + 0x20 + iVar1 * 2);
      param_4[iVar1] = *(undefined2 *)(*DAT_00863d60 + 0x28 + iVar1 * 2);
      if ((short)param_3[iVar1] < 0x80) {
        param_3[iVar1] = 0xffff;
        param_4[iVar1] = 0;
      }
      else {
        if ((short)param_4[iVar1] < 0) {
          param_4[iVar1] = 0;
        }
        if (300 < (short)param_4[iVar1]) {
          param_4[iVar1] = 300;
        }
      }
      sVar2 = sVar2 + 1;
    } while (sVar2 < 4);
    FUN_004cd100(DAT_00863d60,0x16a);
    FUN_004ce370(DAT_00863d60);
  }
  return;
}


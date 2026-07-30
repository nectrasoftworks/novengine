/* control-bit expression evaluator auto-export 00449020 */
/* DO NOT paste into novengine */

int FUN_00449020(short *param_1)

{
  bool bVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  short sVar5;
  uint uVar6;
  int iVar7;
  short sVar8;
  int iVar9;
  int iVar10;
  short sVar11;
  int iVar12;
  char local_1c;
  short local_18;
  short local_12;
  
  local_12 = *param_1;
  sVar8 = *param_1;
  if (((&DAT_007c8a10)[sVar8] == '(') || ((&DAT_007c8a10)[sVar8] == '[')) {
    sVar5 = 0;
  }
  else {
    sVar5 = 1;
  }
  sVar11 = 0;
  local_18 = -1;
  uVar6 = (uint)sVar8;
  uVar3 = FUN_004eedb0(&DAT_007c8a10);
  if (uVar6 < uVar3) {
    do {
      cVar2 = (&DAT_007c8a10)[sVar8];
      if ((cVar2 == '(') || (cVar2 == '[')) {
        sVar5 = sVar5 + 1;
      }
      else if ((cVar2 == ')') || (cVar2 == ']')) {
        sVar11 = sVar11 + 1;
      }
      if (sVar11 == sVar5) {
        local_18 = (short)uVar6 + -1;
        break;
      }
      sVar8 = sVar8 + 1;
      uVar6 = (uint)sVar8;
      uVar3 = FUN_004eedb0(&DAT_007c8a10);
    } while (uVar6 < uVar3);
  }
  if (local_18 == -1) {
    local_18 = sVar8;
  }
  local_1c = '?';
  local_12 = *param_1;
  iVar9 = 0;
  bVar1 = false;
  iVar12 = 0;
  iVar7 = 1;
  uVar3 = FUN_004eedb0(&DAT_007c8a10);
  iVar10 = iVar9;
  if ((uint)(int)local_12 < uVar3) {
    do {
      iVar10 = iVar9;
      if ((&DAT_007c8a10)[local_12] == ' ') {
        FUN_00448ba0(&local_12);
      }
      else {
        cVar2 = FUN_00448be0(&local_12);
        if ((cVar2 == '(') || (cVar2 == '[')) {
          iVar4 = FUN_00449020(&local_12);
          if (bVar1) {
            bVar1 = false;
            if ((short)iVar4 == 0) {
              iVar4 = 1;
            }
            else {
              iVar4 = 0;
            }
          }
          if (local_1c == '&') {
            iVar7 = iVar9;
            if ((short)iVar4 == 0) {
              iVar7 = 0;
              iVar10 = 0;
            }
          }
          else {
            iVar10 = iVar4;
            if ((local_1c == '|') && (iVar7 = iVar9, iVar10 = iVar9, (short)iVar4 == 1)) {
              iVar7 = 1;
              iVar10 = iVar7;
            }
          }
        }
        else {
          if (cVar2 == ']') {
            local_1c = '+';
            iVar7 = iVar12;
            break;
          }
          if (cVar2 == ')') break;
          if (((cVar2 == '1') && (!bVar1)) || ((cVar2 == '0' && (bVar1)))) {
            iVar12 = iVar12 + 1;
            if (local_1c == '|') {
              iVar7 = 1;
            }
            if (bVar1) {
              bVar1 = false;
            }
            iVar10 = 1;
          }
          else if (((cVar2 == '0') && (!bVar1)) || ((cVar2 == '1' && (bVar1)))) {
            if (local_1c == '&') {
              iVar7 = 0;
            }
            if (bVar1) {
              bVar1 = false;
            }
            iVar10 = 0;
          }
          else if (cVar2 == '|') {
            local_1c = '|';
            iVar7 = iVar9;
          }
          else if (cVar2 == '&') {
            local_1c = '&';
            iVar7 = iVar9;
          }
          else if ((byte)(cVar2 - 0x3cU) < 3) {
            iVar7 = 0;
            local_1c = cVar2;
          }
          else if (cVar2 == '#') {
            sVar8 = (short)iVar9;
            if (local_1c == '<') {
              if (sVar8 < DAT_007caa10) {
                iVar7 = 1;
              }
              else {
                iVar7 = 0;
              }
            }
            else if (local_1c == '>') {
              if (DAT_007caa10 < sVar8) {
                iVar7 = 1;
              }
              else {
                iVar7 = 0;
              }
            }
            else if (local_1c == '=') {
              if (sVar8 == DAT_007caa10) {
                iVar7 = 1;
              }
              else {
                iVar7 = 0;
              }
            }
          }
          else if (cVar2 == '!') {
            bVar1 = true;
          }
        }
      }
      uVar3 = FUN_004eedb0(&DAT_007c8a10);
      iVar9 = iVar10;
    } while ((uint)(int)local_12 < uVar3);
  }
  if (local_1c == '?') {
    iVar7 = iVar10;
  }
  *param_1 = local_18 + 2;
  return iVar7;
}


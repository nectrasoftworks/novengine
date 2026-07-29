/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_004a2810
 * Entry: 004a2810
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004a2810(short param_1)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  short sVar4;
  undefined1 local_4c [48];
  char local_1c [8];
  undefined1 local_14 [6];
  undefined1 local_e [2];
  
  puVar2 = local_4c;
  puVar3 = local_4c;
  sVar4 = 0;
  do {
    FUN_004cf960(DAT_007d0690,sVar4 + 1,local_e,local_14,puVar2);
    sVar4 = sVar4 + 1;
    puVar2 = puVar2 + 8;
  } while (sVar4 < 6);
  builtin_strncpy(local_1c,"\x01\x01\x01",4);
  local_1c[4] = FUN_00468920();
  local_1c[5] = 0;
  DAT_007d831a = 0;
  _DAT_007d831c = 10;
  _DAT_007d831e = 0xb;
  _DAT_007d8322 = 0xc;
  FUN_004b6990(PTR_DAT_00575acc);
  sVar4 = 0;
  do {
    if (local_1c[sVar4] == '\0') {
      uVar1 = FUN_004d17c0(DAT_007d0690,puVar3,&DAT_007d83aa + (short)(&DAT_007d831a)[sVar4] * 0x100
                           ,0xffffffff,0,0);
      FUN_004a3340(uVar1);
    }
    else if (sVar4 == param_1) {
      uVar1 = FUN_004d17c0(DAT_007d0690,puVar3,&DAT_007d83aa + (short)(&DAT_007d831a)[sVar4] * 0x100
                           ,0,1,0);
      FUN_004a3340(uVar1);
    }
    else {
      uVar1 = FUN_004d17c0(DAT_007d0690,puVar3,&DAT_007d83aa + (short)(&DAT_007d831a)[sVar4] * 0x100
                           ,0,0,0);
      FUN_004a3340(uVar1);
    }
    sVar4 = sVar4 + 1;
    puVar3 = puVar3 + 8;
  } while (sVar4 < 6);
  return;
}


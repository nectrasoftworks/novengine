/*
 * Auto-exported by FindUiAnchors.java
 * Function: FUN_00416100
 * Entry: 00416100
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00416100(void)

{
  uint uVar1;
  uint uVar2;
  char *pcVar3;
  undefined4 uVar4;
  bool bVar5;
  byte bVar6;
  char cVar7;
  short sVar8;
  ushort uVar9;
  int iVar10;
  undefined4 uVar11;
  byte bVar12;
  undefined8 uVar13;
  undefined1 auStack_18c [256];
  bool abStack_8c [40];
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  byte bStack_50;
  byte bStack_4f;
  byte bStack_4e;
  char cStack_4d;
  byte bStack_4c;
  byte bStack_4b;
  byte bStack_4a;
  char cStack_49;
  char cStack_48;
  byte bStack_47;
  char cStack_46;
  byte bStack_45;
  byte bStack_44;
  byte bStack_43;
  byte bStack_42;
  char cStack_41;
  char cStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined1 uStack_2c;
  undefined2 uStack_2b;
  undefined1 uStack_29;
  float fStack_28;
  int local_24;
  uint uStack_20;
  byte bStack_11;
  
  DAT_00596d28 = 0;
  DAT_00596d27 = 0;
  DAT_007cab7c = 0;
  DAT_00596d1c = 0;
  DAT_00596d10 = 0;
  DAT_007354a8 = 0;
  FUN_004ab970();
  FUN_004d3163();
  FUN_004d7a80();
  FUN_004d7af0();
  FUN_004d7f20();
  FUN_004d9990();
  FUN_004bcfa0();
  FUN_00470000("debuglog.txt");
  FUN_00470120("game engine was compiled ");
  FUN_00470120("Jun 24 2006");
  FUN_00470120(&DAT_0056b1f4);
  DAT_007356e0 = FUN_004683b0(0x300);
  FUN_00470120("game engine version is ");
  FUN_00470120("1.0.A");
  FUN_00470120(" Windows");
  FUN_00470120(&DAT_0056b224);
  DAT_007356e2 = FUN_004683b0(0x300);
  FUN_00470390("opening data files & loading prefs");
  FUN_004bd0c0();
  FUN_00872310();
  uVar13 = FUN_004d3b08();
  DAT_007356dc = (undefined4)((ulonglong)uVar13 >> 0x20);
  DAT_007356d8 = (undefined4)uVar13;
  FUN_004d9c70(0x7174696d,&local_24);
  if (local_24 < 0x5000000) {
    FUN_0046ba10();
    FUN_004d9c90("QuickTime v5.0 or Newer Required",
                 "EV Nova requires QuickTime v5.0 or newer.  You can get the latest version of QuickTime from http://www.apple.com/quicktime/"
                );
    FUN_004bbd30();
  }
  uStack_64 = 0x696d6463;
  uStack_60 = 0x726c6520;
  uStack_5c = 0x6170706c;
  uStack_58 = 0;
  uStack_54 = 0x20000000;
  iVar10 = FUN_004d9e10(0,&uStack_64);
  if (iVar10 == 0) {
    FUN_0046ba10();
    FUN_004d9c90("QuickTime requires Internet Extras",
                 "EV Nova requires QuickTime v5.0 or newer with the Internet Extras component.  You can install the component from the QuickTime settings panel, under Update Check."
                );
    FUN_004bbd30();
  }
  FUN_00470390("initializing monitor");
  FUN_008721fc();
  FUN_004b42f0();
  FUN_00470390("initializing QuickTime");
  sVar8 = FUN_004d9e30();
  if (sVar8 != 0) {
    FUN_004b6760(0x15);
  }
  FUN_00470390("building trig table");
  FUN_00461830();
  if (6 < DAT_005914e4) {
    DAT_005914e4 = 3;
  }
  fStack_28 = (float)(int)DAT_005914e4 * (float)_DAT_005751e0 + (float)_DAT_005751e8;
  FUN_004bc310(fStack_28);
  DAT_00596d1c = 0;
  FUN_004c7820();
  FUN_00470390("opening platform tool");
  iVar10 = FUN_004d3163();
  if (iVar10 != 0) {
    FUN_00470120("Platform_Open returned ");
    FUN_004701f0(iVar10);
    FUN_00470120(&DAT_0056b1f4);
    FUN_004b6760(0x16);
  }
  FUN_00470390("opening file tool");
  iVar10 = FUN_004da12a();
  if (iVar10 != 0) {
    FUN_00470120("FT_Open returned ");
    FUN_004701f0(iVar10);
    FUN_00470120(&DAT_0056b1f4);
    FUN_004b6760(0x17);
  }
  FUN_00470390("opening draw tool");
  iVar10 = FUN_004db31b();
  if (iVar10 != 0) {
    FUN_00470120("DT_Open returned ");
    FUN_004701f0(iVar10);
    FUN_00470120(&DAT_0056b1f4);
    FUN_004b6760(0x18);
  }
  FUN_00470390("opening interface tool");
  iVar10 = FUN_004eaac3();
  if (iVar10 != 0) {
    FUN_00470120("IT_Open returned ");
    FUN_004701f0(iVar10);
    FUN_00470120(&DAT_0056b1f4);
    FUN_004b6760(0x19);
  }
  FUN_00470390("opening registration tool");
  iVar10 = FUN_004d4740(1,3,"EV Nova","EV Nova");
  if (iVar10 != 0) {
    FUN_00470120("RT3_Open returned ");
    FUN_004701f0(iVar10);
    FUN_00470120(&DAT_0056b1f4);
    FUN_004b6760(0x1a);
  }
  FUN_00470390("initializing arrays");
  FUN_004ac560();
  FUN_00497500(10);
  FUN_00470390("opening data files");
  uVar13 = FUN_004d4510();
  *(undefined8 *)(DAT_005912a0 + 0x4b7a0) = uVar13;
  FUN_0049e420();
  uVar11 = FUN_004d4500();
  *(undefined4 *)(DAT_005912a0 + 0xe26f8) = uVar11;
  FUN_00497500(10);
  uVar11 = FUN_004d44e0();
  *(undefined4 *)(DAT_005912a0 + 0x1d1760) = uVar11;
  FUN_004ad7c0();
  *(ushort *)(DAT_005912a4 + 0xab8 + DAT_007356e0 * 0xabc) =
       (ushort)(*(int *)(DAT_005912a0 + 0x1d1760) != 0);
  FUN_0049ed00();
  uVar1 = *(uint *)(DAT_005912a0 + 0x4b7a0);
  uVar2 = *(uint *)(DAT_005912a0 + 0x4b7a4);
  DAT_0059128a = FUN_0046f690("Nova Plug-Ins",&DAT_0056b414,0);
  FUN_004bd160();
  DAT_0059128a = FUN_0046f690("Nova Plug-Ins",&DAT_0056b414,0);
  if ((DAT_0059128a != 0) &&
     ((DAT_0059128a == 0) != (*(short *)(DAT_005912a4 + 0xab8 + DAT_007356e0 * 0xabc) == 0))) {
    FUN_0046ba10();
    FUN_004b8ca0(auStack_18c,0x8c,0x1b);
    FUN_004976b0(auStack_18c);
  }
  FUN_00467de0();
  abStack_8c[0] = ((uVar1 ^ 0x49262406) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x2848013) & 0x7bdfef7) == 0
  ;
  abStack_8c[1] = ((uVar1 ^ 0xb160ee02) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x101e057) & 0x7bdfef7) == 0
  ;
  abStack_8c[2] = ((uVar1 ^ 0xb23e131) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x7365c43) & 0x7bdfef7) == 0;
  abStack_8c[3] = ((uVar1 ^ 0xb23e131) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x7345d43) & 0x7bdfef7) == 0;
  abStack_8c[4] = ((uVar1 ^ 0x1123c94a) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x5d4013a) & 0x7bdfef7) == 0
  ;
  abStack_8c[5] = ((uVar1 ^ 0xa5a9ae47) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x8d22033) & 0x7bdfef7) == 0
  ;
  abStack_8c[6] = ((uVar1 ^ 0xa5a9ae47) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x8d02133) & 0x7bdfef7) == 0
  ;
  abStack_8c[7] = ((uVar1 ^ 0x7262d74) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x940f13e) & 0x7bdfef7) == 0;
  abStack_8c[8] = ((uVar1 ^ 0xa73a6b41) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x1e8616d) & 0x7bdfef7) == 0
  ;
  abStack_8c[9] = ((uVar1 ^ 0x2823e649) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x3395a95) & 0x7bdfef7) == 0
  ;
  abStack_8c[10] =
       ((uVar1 ^ 0x2803f64b) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x33b5a95) & 0x7bdfef7) == 0;
  abStack_8c[0xb] =
       ((uVar1 ^ 0x2803f64a) & 0xfbdfef78) == 0 && ((uVar2 ^ 0xb795a95) & 0x7bdfef7) == 0;
  abStack_8c[0xc] =
       ((uVar1 ^ 0x13f10475) & 0xfbdfef78) == 0 && ((uVar2 ^ 0xdd0214) & 0x7bdfef7) == 0;
  abStack_8c[0xd] =
       ((uVar1 ^ 0x13d11477) & 0xfbdfef78) == 0 && ((uVar2 ^ 0xdf0214) & 0x7bdfef7) == 0;
  abStack_8c[0xe] =
       ((uVar1 ^ 0x13d11476) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x9f0214) & 0x7bdfef7) == 0;
  abStack_8c[0xf] =
       ((uVar1 ^ 0x278cbf5b) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x9224585) & 0x7bdfef7) == 0;
  abStack_8c[0x10] =
       ((uVar1 ^ 0x709a3940) & 0xfbdfef78) == 0 && ((uVar2 ^ 0xbf35041) & 0x7bdfef7) == 0;
  abStack_8c[0x11] =
       ((uVar1 ^ 0x709a3946) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x3f15041) & 0x7bdfef7) == 0;
  abStack_8c[0x12] =
       ((uVar1 ^ 0x21b1cf03) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x125a4aa) & 0x7bdfef7) == 0;
  abStack_8c[0x13] =
       ((uVar1 ^ 0x3829d3d) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x3a31e5b) & 0x7bdfef7) == 0;
  abStack_8c[0x14] =
       ((uVar1 ^ 0xaac47814) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x9f8c40) & 0x7bdfef7) == 0;
  abStack_8c[0x15] =
       ((uVar1 ^ 0xfb08b36) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x45ac4b4) & 0x7bdfef7) == 0;
  abStack_8c[0x16] =
       ((uVar1 ^ 0xb909b37) & 0xfbdfef78) == 0 && ((uVar2 ^ 0xc1ac5bc) & 0x7bdfef7) == 0;
  abStack_8c[0x17] =
       ((uVar1 ^ 0xd644b4d) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x2a97414) & 0x7bdfef7) == 0;
  abStack_8c[0x18] =
       ((uVar1 ^ 0x9644b49) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x2a97414) & 0x7bdfef7) == 0;
  abStack_8c[0x19] =
       ((uVar1 ^ 0x9445b49) & 0xfbdfef78) == 0 && ((uVar2 ^ 0xaab751c) & 0x7bdfef7) == 0;
  abStack_8c[0x1a] =
       ((uVar1 ^ 0x9445b4a) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x2eb751c) & 0x7bdfef7) == 0;
  abStack_8c[0x1b] =
       ((uVar1 ^ 0x4b56f67e) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x1e24b6c) & 0x7bdfef7) == 0;
  abStack_8c[0x1c] =
       ((uVar1 ^ 0x1f489e43) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x48c30d7) & 0x7bdfef7) == 0;
  abStack_8c[0x1d] =
       ((uVar1 ^ 0x1f489e45) & 0xfbdfef78) == 0 && ((uVar2 ^ 0xc8c31d7) & 0x7bdfef7) == 0;
  abStack_8c[0x1e] =
       ((uVar1 ^ 0x1f489e46) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x4cc31d7) & 0x7bdfef7) == 0;
  abStack_8c[0x1f] =
       ((uVar1 ^ 0x1f489e47) & 0xfbdfef78) == 0 && ((uVar2 ^ 0xc8e31d7) & 0x7bdfef7) == 0;
  abStack_8c[0x20] =
       ((uVar1 ^ 0x1f489e40) & 0xfbdfef78) == 0 && ((uVar2 ^ 0xcce31d7) & 0x7bdfef7) == 0;
  abStack_8c[0x21] =
       ((uVar1 ^ 0x49b27666) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x561f877) & 0x7bdfef7) == 0;
  abStack_8c[0x22] =
       ((uVar1 ^ 0xe822bd05) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x90a1452) & 0x7bdfef7) == 0;
  abStack_8c[0x23] =
       ((uVar1 ^ 0x8c45fe08) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x4c23c3d) & 0x7bdfef7) == 0;
  abStack_8c[0x24] =
       ((uVar1 ^ 0xa484de04) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x3e90792) & 0x7bdfef7) == 0;
  abStack_8c[0x25] =
       ((uVar1 ^ 0x3da5fb73) & 0xfbdfef78) == 0 && ((uVar2 ^ 0x88164) & 0x7bdfef7) == 0;
  sVar8 = 0;
  do {
    if (abStack_8c[sVar8] != false) {
      FUN_004da738(0xfffffffd,"EV Nova License.lcs");
      break;
    }
    sVar8 = sVar8 + 1;
  } while (sVar8 < 0x26);
  DAT_005979a0 = 0;
  if (DAT_005914d8 == '\0') {
    FUN_0046b9f0();
  }
  FUN_00486ec0();
  FUN_00428260();
  FUN_004d6290(8,0);
  _DAT_00591288 = FUN_004d64b0();
  FUN_00470390("loading sounds");
  FUN_004b0740();
  FUN_00477630();
  FUN_00470390("creating window");
  FUN_004ac380();
  FUN_00470390("initializing sprite world");
  FUN_004ab980();
  DAT_00735489 = 0;
  FUN_0046ab60();
  FUN_00470390("creating offscreen buffers");
  FUN_004ac950();
  FUN_00470390("starting music");
  FUN_004ab5d0();
  FUN_004ab070();
  FUN_00497500(10);
  FUN_00470390("initializing strings");
  FUN_004c7040();
  FUN_00497500(10);
  FUN_00470390("initializing status bar");
  FUN_0045cfc0();
  FUN_00497500(10);
  FUN_00470390("initializing objects");
  FUN_004b0c20();
  FUN_00497500(10);
  FUN_00470390("initializing buttons");
  FUN_004a2f50();
  FUN_00470390("loading object data");
  FUN_004bd3c0();
  FUN_00497500(10);
  FUN_00470390("loading mission data");
  FUN_0043bbb0();
  FUN_00497500(10);
  FUN_00470390("propagating mission bit effects");
  FUN_00448090();
  FUN_00497500(10);
  FUN_004ab180();
  *(ushort *)(DAT_005912a4 + 0xab8 + DAT_007356e0 * 0xabc) =
       (ushort)(*(int *)(DAT_005912a0 + 0x1d1760) != 0);
  FUN_00470390("showing splash screen");
  FUN_004aaf60();
  FUN_004ab8d0(1);
  FUN_00467e20();
  FUN_00497500(10);
  FUN_004cd7e0();
  FUN_00497500(10);
  FUN_004ab1b0();
  FUN_00470390("loading sprites");
  FUN_004ad960();
  FUN_00470390("checking memory");
  FUN_00470390("loading ship sprites");
  FUN_004aeda0();
  FUN_00470390("configuring sprites");
  FUN_004af020();
  FUN_00470390("initializing player");
  FUN_004b3350(1);
  FUN_004b4220(1);
  DAT_00596d28 = 0;
  DAT_00596d27 = 0;
  FUN_00497500(10);
  FUN_00470390("initializing main screen");
  FUN_004ab8d0(1);
  FUN_00467de0();
  FUN_004ab3a0();
  FUN_00486790();
  FUN_00470390("opening last pilot file");
  FUN_004ca120();
  FUN_00497500(10);
  FUN_00470390("propagating mission bit effects");
  FUN_00448090();
  DAT_00596d27 = 1;
  FUN_00470390(&DAT_0056b600);
  DAT_00596d38 = 1;
  FUN_004ab8d0(1);
  FUN_00486880();
  FUN_00470390("main screen disposed");
  bStack_50 = s_EV_NovaEV_NovaEV_0056b1ab[0];
  bStack_4f = s_EV_NovaEV_NovaEV_0056b1ab[1];
  bStack_4e = s_EV_NovaEV_NovaEV_0056b1ab[2];
  cStack_4d = s_EV_NovaEV_NovaEV_0056b1ab[3];
  bStack_4c = s_EV_NovaEV_NovaEV_0056b1ab[4];
  bStack_4b = s_EV_NovaEV_NovaEV_0056b1ab[5];
  bStack_4a = s_EV_NovaEV_NovaEV_0056b1ab[6];
  cStack_49 = s_EV_NovaEV_NovaEV_0056b1ab[7];
  cStack_48 = s_EV_NovaEV_NovaEV_0056b1ab[8];
  bStack_47 = s_EV_NovaEV_NovaEV_0056b1ab[9];
  cStack_46 = s_EV_NovaEV_NovaEV_0056b1ab[10];
  bStack_45 = s_EV_NovaEV_NovaEV_0056b1ab[0xb];
  uStack_2b = DAT_0056b1a8;
  bStack_44 = s_EV_NovaEV_NovaEV_0056b1ab[0xc];
  bStack_43 = s_EV_NovaEV_NovaEV_0056b1ab[0xd];
  bStack_42 = s_EV_NovaEV_NovaEV_0056b1ab[0xe];
  cStack_41 = s_EV_NovaEV_NovaEV_0056b1ab[0xf];
  uStack_29 = DAT_0056b1aa;
  cStack_40 = s_EV_NovaEV_NovaEV_0056b1ab[0x10];
  uStack_3c = 0;
  uStack_38 = 0;
  uStack_34 = 0;
  uStack_30 = 0;
  uStack_2c = 0;
  fStack_28 = *(float *)(DAT_005912a0 + 0x1d1760);
  pcVar3 = *(char **)(DAT_005912a0 + 0xe26f8);
  uVar11 = *(undefined4 *)(DAT_005912a0 + 0x4b7a0);
  uVar4 = *(undefined4 *)(DAT_005912a0 + 0x4b7a4);
  bStack_11 = 0;
  if ((pcVar3 != (char *)0x0) && (*pcVar3 != '\0')) {
    while ((iVar10 = FUN_004eb76d(pcVar3), iVar10 != 0 &&
           (iVar10 = FUN_004eb76d(&uStack_3c), iVar10 + 1U < 0x11))) {
      FUN_004eb81d(&uStack_3c,pcVar3,0x11);
    }
  }
  bVar12 = fStack_28._0_1_ - 0x19 ^ fStack_28._0_1_;
  bVar12 = ((bVar12 << 3 | (byte)((int)(uint)bVar12 >> 5)) ^ bStack_4b) + 0x31;
  bVar12 = (bVar12 * -0x80 | (byte)((int)(uint)bVar12 >> 1)) ^ (byte)uStack_3c;
  uStack_20 = (uint)bStack_4e;
  bVar12 = ((((bVar12 << 4 | (byte)((int)(uint)bVar12 >> 4)) + 0xb ^ bStack_4e ^ uStack_30._1_1_ ^
             bStack_43) + 0xa6 ^ fStack_28._0_1_ ^ bStack_44 ^ fStack_28._0_1_ ^ uStack_3c._1_1_ ^
             fStack_28._0_1_ ^ (byte)uStack_3c ^ (byte)uStack_38) + 0x67 ^ bStack_4a ^
           fStack_28._0_1_) + 0x58;
  if ((int)(char)uStack_3c._1_1_ < (int)(uint)bVar12) {
    bVar12 = bVar12 ^ fStack_28._0_1_;
  }
  bVar6 = FUN_004160f0();
  bVar12 = ((bVar12 << 2 | (byte)((int)(uint)bVar12 >> 6)) ^ bVar6) + 0x1d ^ fStack_28._0_1_;
  bVar12 = ((bVar12 << 7 | (byte)((int)(uint)(byte)(bVar12 + 0x5a) >> 1)) ^ fStack_28._0_1_) + 0x93
           ^ fStack_28._0_1_;
  bVar12 = bVar12 << 4 | (byte)((int)(uint)bVar12 >> 4);
  bVar12 = (bVar12 << 2 | (byte)((int)(uint)bVar12 >> 6)) ^ bStack_47;
  uVar9 = FUN_004d5990(uVar11,uVar4);
  bVar12 = bVar12 + 0x78;
  bVar6 = (bVar12 * '\x04' | (byte)((int)(uint)bVar12 >> 6)) ^ uStack_3c._2_1_ ^ (byte)uStack_20;
  bVar12 = (byte)((int)(uint)bVar6 >> 3);
  bVar6 = bVar12 << 5 | (byte)((int)(uint)(byte)(bVar6 << 5 | bVar12) >> 3);
  bVar12 = bVar6 ^ fStack_28._0_1_;
  if ((int)(uint)bVar12 < (int)(char)uStack_30._2_1_) {
    bVar12 = bVar6;
  }
  if ((int)(char)(byte)uStack_38 < (int)(uint)bVar12) {
    bVar12 = bVar12 ^ bStack_4c;
  }
  bVar12 = ((bVar12 ^ fStack_28._0_1_) << 4 | (byte)((int)(uint)(bVar12 ^ fStack_28._0_1_) >> 4)) ^
           uStack_30._3_1_ ^ bStack_42;
  bVar12 = (bVar12 << 2 | (byte)((int)(uint)bVar12 >> 6)) + 0x75;
  FUN_004160b0(bVar12);
  bVar12 = bVar12 * '\x02' | (byte)((int)(uint)bVar12 >> 7);
  bVar12 = bVar12 << 4 | (byte)((int)(uint)bVar12 >> 4);
  bVar12 = (bVar12 * '\x02' | (byte)((int)(uint)bVar12 >> 7)) + 0x9b;
  cVar7 = FUN_00416090(((bVar12 * '\x02' | (byte)((int)(uint)bVar12 >> 7)) ^ fStack_28._0_1_) + 0x58
                       ^ uStack_30._3_1_);
  bVar12 = cVar7 + 0x9f;
  FUN_004160a0(bVar12);
  FUN_004160b0(bVar12);
  bStack_11 = (bVar12 * ' ' | (byte)((int)(uint)bVar12 >> 3)) ^ uStack_3c._3_1_;
  cVar7 = FUN_004160e0(&bStack_11);
  bVar12 = (cVar7 + 0xa4U ^ uStack_3c._1_1_ ^ uStack_30._2_1_) + 0x29;
  bVar12 = (((bVar12 * '\x04' | (byte)((int)(uint)bVar12 >> 6)) - 0x2f ^ fStack_28._0_1_) + 0x82 ^
            bStack_50 ^ bStack_4f ^ fStack_28._0_1_) + 0x84;
  FUN_004160a0(bVar12);
  bVar12 = (bVar12 * ' ' | (byte)((int)(uint)bVar12 >> 3)) + 0xb2;
  bVar12 = (bVar12 * '\x02' | (byte)((int)(uint)bVar12 >> 7)) ^ fStack_28._0_1_;
  bVar12 = (bVar12 << 5 | (byte)((int)(uint)bVar12 >> 3)) + 0x5a ^ bStack_45 ^ fStack_28._0_1_;
  bVar6 = (((bVar12 << 5 | (byte)((int)(uint)bVar12 >> 3)) ^ fStack_28._0_1_) - 0x18 ^
          uStack_38._3_1_) - 0x23 ^ uStack_3c._2_1_ ^ uStack_38._1_1_;
  bVar12 = (byte)((int)(uint)bVar6 >> 7);
  bVar6 = (byte)((int)(uint)(byte)(bVar6 * '\x02' | bVar12) >> 1);
  bVar12 = ((bVar6 * '\x02' | (byte)((int)(uint)(byte)(bVar12 << 7 | bVar6) >> 7)) ^ fStack_28._0_1_
           ) + 0x36 ^ fStack_28._0_1_;
  if (bVar12 < 0x23) {
    bVar12 = bVar12 << 4 | (byte)((int)(uint)bVar12 >> 4);
  }
  bVar12 = bVar12 ^ uStack_34._3_1_;
  if (bVar12 < 3) {
    bVar12 = *(byte *)((int)&uStack_2b + (uint)bVar12);
  }
  if (bVar12 <= uVar9) {
    do {
      uVar9 = uVar9 - bVar12;
    } while (bVar12 <= uVar9);
  }
  fStack_28 = (float)CONCAT31(fStack_28._1_3_,fStack_28 != 0.0 && uVar9 == 0);
  bVar12 = (bVar12 ^ uStack_34._2_1_) + 0x4d;
  bVar12 = bVar12 * '\b' | (byte)((int)(uint)bVar12 >> 5);
  bVar6 = (bVar12 << 4 | (byte)((int)(uint)bVar12 >> 4)) - 0x12 ^ uStack_34._1_1_;
  bVar12 = FUN_004160f0();
  bVar12 = (bVar6 ^ bVar12) + 0xb4;
  bVar6 = (byte)((int)(uint)bVar12 >> 4);
  bVar12 = (bVar6 << 4 | (byte)((int)(uint)(byte)(bVar12 * '\x10' | bVar6) >> 4)) ^ (byte)uStack_34;
  bVar12 = (bVar12 << 6 | (byte)((int)(uint)bVar12 >> 2)) ^ uStack_3c._2_1_;
  cVar7 = (bVar12 << 7 | (byte)((int)(uint)bVar12 >> 1)) + 0x57;
  if (cVar7 != '\0') {
    FUN_004160b0(cVar7);
  }
  if ((*(int *)(DAT_005912a0 + 0x1d1760) == 0) || (fStack_28._0_1_ != '\0')) {
    bVar5 = false;
  }
  else {
    bVar5 = true;
  }
  if (bVar5) {
    if (DAT_005914d8 == '\0') {
      FUN_004ec990();
    }
    FUN_004ee7a0(1,0);
  }
  FUN_00467de0();
  FUN_0046ba10();
  FUN_004d7ae0();
  FUN_004d7b00();
  FUN_004acac0();
  FUN_004bcfd0();
  return;
}


/* Ghidra emitter builtins (x is the high part, y the low part). A raw decompiler body
 * names these but the lifting scaffold's prefix is not stored with it, so MWCC emitted a
 * CALL to an undefined function - `bl CONCAT11` - in a body the factory ranked best
 * (lane121 #293). Definitions use plain C types, so they cannot clash with a body's own
 * typedefs. */
#ifndef CONCAT11
#define CONCAT11(x, y) ((unsigned short)(((unsigned short)(unsigned char)(x) << 8) | (unsigned char)(y)))
#define CONCAT12(x, y) ((unsigned int)(((unsigned int)(unsigned char)(x) << 16) | (unsigned short)(y)))
#define CONCAT13(x, y) ((unsigned int)(((unsigned int)(unsigned char)(x) << 24) | (unsigned int)(y)))
#define CONCAT21(x, y) ((unsigned int)(((unsigned int)(unsigned short)(x) << 8) | (unsigned char)(y)))
#define CONCAT22(x, y) ((unsigned int)(((unsigned int)(unsigned short)(x) << 16) | (unsigned short)(y)))
#define CONCAT31(x, y) ((unsigned int)(((unsigned int)(x) << 8) | (unsigned char)(y)))
#define CONCAT44(x, y) ((unsigned long long)(((unsigned long long)(unsigned int)(x) << 32) | (unsigned int)(y)))
#define SUB41(x, y) ((unsigned char)((unsigned char)(x) - (unsigned char)(y)))
#define SUB42(x, y) ((unsigned short)((unsigned short)(x) - (unsigned short)(y)))
#define SUB84(x, y) ((unsigned int)((unsigned long long)(x) - (unsigned int)(y)))
#define CARRY4(x, y) ((unsigned int)(((unsigned long long)(unsigned int)(x) + (unsigned int)(y)) >> 32) & 1)
#endif

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long long s64;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef int int3;
typedef unsigned int uint3;
typedef unsigned char undefined;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef int size_t;
typedef int ssize_t;
typedef unsigned char bool;
typedef unsigned char byte;
typedef int BOOL;
typedef int M2C_UNK;
typedef signed char M2C_UNK8;
typedef short M2C_UNK16;
typedef int M2C_UNK32;
typedef long long M2C_UNK64;
typedef void code;
#define true 1
#define false 0
#define NULL ((void *)0)
extern s32 lbl_8025FDAC;
extern u8 lbl_8038A6D8;
extern u8 lbl_8038A6DC;
extern u8 lbl_8038A710;
extern u8 lbl_8038A750;
extern u8 lbl_8038A754;
void fn_8011C498(int param_1)

{
    u16 s0;
  float fVar1;
  float fVar2;
  int iVar3;
  float *pfVar4;
  int iVar5;
  double dVar6;
  double dVar7;
  
  iVar5 = param_1 + 0x40;
  dVar6 = (double)fn_80070990((double)*(float *)(&lbl_8038A6DC),*(undefined4 *)(param_1 + 0xa8)
                              ,iVar5);
  if ((double)*(float *)(&lbl_8038A6D8) == dVar6) {
    *(undefined1 *)(param_1 + 0xe2) = 0;
  }
  else {
    *(undefined1 *)(param_1 + 0xe2) = 1;
    fn_8015D214(iVar5);
    fn_80019BE0();
    fn_80019A1C(0);
    fn_80019A1C(1);
    fn_80019C50(param_1 + 0x1d0);
    fn_80019808(0,param_1 + 0x1f8,param_1 + 0x1e0);
    fn_80019898(0,1);
    if (*(int *)(param_1 + 0xd0) != 0) {
      fn_8015D2A4();
    }
    if (*(int *)(param_1 + 0xd4) != 0) {
      fn_8015D484();
    }
    if (*(int *)(param_1 + 0xd8) != 0) {
      fn_8015D660();
    }
    fn_801621B0(dVar6,*(undefined4 *)(param_1 + 0xa8));
    fn_8015D214(param_1 + 0x100);
    fn_801621B0(dVar6,0x47d);
    fn_801621B0(dVar6,0x47f);
    fn_8015D214(param_1 + 0x140);
    fn_801621B0(dVar6,0x47e);
    fn_8015D214(param_1 + 0x180);
    fn_801621B0(dVar6,0x480);
    fVar1 = *(float *)(&lbl_8038A750);
    dVar7 = *(double *)(&lbl_8038A710);
    pfVar4 = (float *)&lbl_8025FDAC;
    fVar2 = *(float *)(&lbl_8038A754);
    iVar3 = 0;
    do {
      fn_8015D214(iVar5);
      fn_8015D840((double)*pfVar4,(double)pfVar4[1],(double)pfVar4[2]);
      fn_8015D660((int)(fVar1 * ((float)((double)CONCAT44(0x43300000,
                                                          (int)*(short *)(pfVar4 + 4) ^ 0x80000000)
                                        - dVar7) / fVar2)));
      fn_8015D484((int)(fVar1 * ((float)((double)CONCAT44(0x43300000,
                                                          (int)*(short *)((int)pfVar4 + 0xe) ^
                                                          0x80000000) - dVar7) / fVar2)));
      fn_8015D2A4(*(int *)(param_1 + 0xe4) +
                  (int)(fVar1 * ((float)((double)CONCAT44(0x43300000,
                                                          (int)*(short *)(pfVar4 + 3) ^ 0x80000000)
                                        - dVar7) / fVar2)));
      fn_801621B0(dVar6,0x481);
      iVar3 = iVar3 + 1;
      pfVar4 = pfVar4 + 5;
    } while (iVar3 < 3);
    fn_800198B8();
    fn_800198B8();
    fn_80019B90();
  }
  return;
}

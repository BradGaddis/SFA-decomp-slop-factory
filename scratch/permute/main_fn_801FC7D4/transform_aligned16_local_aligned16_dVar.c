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
extern s32 lbl_80385AA8;
extern u8 lbl_8038B1B0;
extern u8 lbl_8038B1B8;
extern u8 lbl_8038B1C0;
extern u8 lbl_8038B1C8;
extern u8 lbl_8038B1D0;
extern u8 lbl_8038B1D8;
extern u8 lbl_8038B1E0;
extern u8 lbl_8038B1E8;
extern u8 lbl_8038B1F0;
extern u8 lbl_8038B1F8;
extern u8 lbl_8038B200;
extern u8 lbl_8038B208;
extern u8 lbl_8038B210;
extern u8 lbl_8038B218;
extern u8 lbl_8038B220;
extern u8 lbl_8038B228;
extern u8 lbl_8038B230;
double fn_801FC7D4(double param_1)

{
  uint uVar1;
  double dVar5;
  double dVar4;
  double __attribute__((aligned(16))) dVar3;
  double dVar2;
  double unaff_f31;
  double dVar6;
  uint local_48;
  int iStack_44;
  double local_40;
  
  local_48 = (uint)((ulonglong)param_1 >> 0x20);
  uVar1 = local_48 & 0x7fffffff;
  if (uVar1 < 0x3ff00000) {
    if (uVar1 < 0x3fe00000) {
      if (uVar1 < 0x3e400000) {
        if (*(double *)(&lbl_8038B1C8) < *(double *)(&lbl_8038B1C0) + param_1) {
          return param_1;
        }
      }
      else {
        unaff_f31 = param_1 * param_1;
      }
      param_1 = param_1 * ((unaff_f31 *
                           (unaff_f31 *
                            (unaff_f31 *
                             (unaff_f31 *
                              (unaff_f31 *
                               (*(double *)(&lbl_8038B1F8) * unaff_f31 +
                               *(double *)(&lbl_8038B1F0)) + *(double *)(&lbl_8038B1E8)) +
                             *(double *)(&lbl_8038B1E0)) + *(double *)(&lbl_8038B1D8)) +
                           *(double *)(&lbl_8038B1D0))) /
                          (unaff_f31 *
                           (unaff_f31 *
                            (unaff_f31 *
                             (*(double *)(&lbl_8038B218) * unaff_f31 +
                             *(double *)(&lbl_8038B210)) + *(double *)(&lbl_8038B208)) +
                           *(double *)(&lbl_8038B200)) + *(double *)(&lbl_8038B1C8))) +
                param_1;
    }
    else {
      dVar6 = *(double *)(&lbl_8038B220) * (*(double *)(&lbl_8038B1C8) - ABS(param_1));
      dVar4 = dVar6 * (dVar6 * (dVar6 * (*(double *)(&lbl_8038B218) * dVar6 +
                                        *(double *)(&lbl_8038B210)) +
                               *(double *)(&lbl_8038B208)) + *(double *)(&lbl_8038B200)) +
              *(double *)(&lbl_8038B1C8);
      dVar5 = dVar6 * (dVar6 * (dVar6 * (dVar6 * (dVar6 * (*(double *)(&lbl_8038B1F8) * dVar6 +
                                                          *(double *)(&lbl_8038B1F0)) +
                                                 *(double *)(&lbl_8038B1E8)) +
                                        *(double *)(&lbl_8038B1E0)) +
                               *(double *)(&lbl_8038B1D8)) + *(double *)(&lbl_8038B1D0));
      dVar2 = (double)fn_801FFFF0(dVar6);
      if (uVar1 < 0x3fef3333) {
        dVar3 = *(double *)(&lbl_8038B228);
        local_40 = (double)((ulonglong)dVar2 & 0xffffffff00000000);
        param_1 = *(double *)(&lbl_8038B230) -
                  ((dVar3 * dVar2 * (dVar5 / dVar4) -
                   -(dVar3 * (-(local_40 * local_40 - dVar6) / (dVar2 + local_40)) -
                    *(double *)(&lbl_8038B1B8))) -
                  -(dVar3 * local_40 - *(double *)(&lbl_8038B230)));
      }
      else {
        param_1 = *(double *)(&lbl_8038B1B0) -
                  (*(double *)(&lbl_8038B228) * (dVar2 * (dVar5 / dVar4) + dVar2) -
                  *(double *)(&lbl_8038B1B8));
      }
      if ((int)local_48 < 1) {
        param_1 = -param_1;
      }
    }
  }
  else {
    iStack_44 = SUB84(param_1,0);
    if (uVar1 == 0x3ff00000 && iStack_44 == 0) {
      param_1 = *(double *)(&lbl_8038B1B0) * param_1 +
                *(double *)(&lbl_8038B1B8) * param_1;
    }
    else {
      param_1 = (double)lbl_80385AA8;
    }
  }
  return param_1;
}

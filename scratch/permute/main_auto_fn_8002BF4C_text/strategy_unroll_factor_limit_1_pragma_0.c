#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

void fn_800335CC(u8 *, u8 *, u8 *, u8 *, s32);
void fn_8003285C(u8 *);
void fn_8005DF68(u32, u8 *, u8 *, u8 *, s32);
f32 fn_80070C78(u8 *, f32, f32);
f32 fn_80070B80(void);
void memset(void *, int, unsigned int);

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u32 lbl_80385B14;
extern const f32 lbl_803871EC;
extern const f32 lbl_803871E8;
extern const f32 lbl_80387220;
extern const f32 lbl_80387244;
extern const f32 lbl_80387250;
extern const f32 lbl_80387254;
extern const f32 lbl_80387200;

void fn_8002BF4C(u8 *arg0) {
    f32 f31;

    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 4) {
        M2C_FIELD(arg0, f32 *, 0x2AC) = lbl_803871EC;
        return;
    }
    if (lbl_80385B14 == M2C_FIELD(arg0, u8 *, 0xE6)) {
        fn_800335CC(arg0, arg0 + 0x100, arg0 + 0x1E8, arg0 + 0x230, (s8) M2C_FIELD(arg0, u8 *, 0x30A));
        fn_8003285C(arg0);
        M2C_FIELD(((u8 *) &lbl_802A2B60 + (M2C_FIELD(arg0, u8 *, 0xE6) * 0x48)), f32 *, 0x20) =
            (f32) M2C_FIELD(arg0, s16 *, 0xEE) / lbl_80387250;
    }
    else {
        fn_8005DF68(M2C_FIELD(arg0, u8 *, 0xE6), arg0 + 0x80, arg0 + 0x124, arg0, 0);
    }
    f31 = fn_80070C78(arg0 + 0x80, lbl_80387254, lbl_80387200);
    if (f31 < lbl_803871EC) {
        M2C_FIELD(arg0, s8 *, 0x30E) = 3;
        M2C_FIELD(arg0, f32 *, 0x2AC) = lbl_803871EC;
        return;
    }
    fn_80070C78(arg0 + 0x80, lbl_803871E8, lbl_80387200);
    M2C_FIELD(arg0, f32 *, 0x2AC) = fn_80070B80();
    if (f31 >= lbl_80387220) {
        M2C_FIELD(arg0, s8 *, 0x30E) = 2;
    }
    else if (f31 >= lbl_80387244) {
        M2C_FIELD(arg0, s8 *, 0x30E) = 1;
    }
    else {
        M2C_FIELD(arg0, s8 *, 0x30E) = 0;
    }
    if (lbl_80385B14 < 4) {
        s32 t = M2C_FIELD(((u8 *) &lbl_802A2B60 + (lbl_80385B14 * 0x48)), u8 *, 0x10);
        if ((s32) t != 0x3C) {
            M2C_FIELD(arg0, s8 *, 0x30E) = 0;
        }
    }
}

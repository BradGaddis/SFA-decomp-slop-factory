#include "types.h"

typedef struct S_fn_8018B630_0 {
    u8 pad_000[0x28];
    u8 f_028;
} S_fn_8018B630_0;
typedef struct S_fn_8018B630_1 {
    u8 pad_000[0xA];
    s16 f_00A;
    u8 pad_00C[0x1D];
    u8 f_029;
} S_fn_8018B630_1;
typedef struct S_fn_8018B630_2 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
} S_fn_8018B630_2;
extern s32 fn_8018D5DC(u32);
extern s32 fn_8018D6BC(u32, u32);
extern u8 lbl_80305948[];

#define TBL(a0, a1) \
    (*(u8 **) ((u8 *) lbl_80305948 + (((s32) (a0) << 0xA) & 0x03FFFC00) \
                                    + (((s32) (a1) * 4) & 0x3FFFC)))

s32 fn_8018B630(S_fn_8018B630_0 *arg0, S_fn_8018B630_1 *arg1, S_fn_8018B630_2 *arg2) {
    s8 *bp;

    if ((u32) (fn_8018D6BC((u32) (u16) arg0, (u32) arg1) + 0x80000000) == 0x10U) {
        return 0x80000010;
    }
    if ((u32) (u16) fn_8018D5DC((u32) arg0) <= (u32) (u16) arg1) {
        return 0x80000011;
    }
    bp = (s8 *) TBL(arg0, arg1);
    if (bp[0x28] & 0x80) {
        arg2->f_000 = bp[0x28] & 0x7F;
    } else {
        arg2->f_000 = -1;
    }
    arg2->f_004 = (s32) (s8) TBL(arg0, arg1)[0x29];
    arg2->f_008 = (s32) *(s16 *) (TBL(arg0, arg1) + 0xA);
    return 0;
}

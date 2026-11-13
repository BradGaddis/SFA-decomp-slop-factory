#include "types.h"

typedef struct {
    u8 pad0[4];
    u16 h4;
    u16 h6;
    s32 d8;
    s32 dC;
    f32 f10;
    s16 h14;
    s32 d18;
    s16 h1C;
} Tmp;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
} Sub;

extern s32 lbl_80386B4C;
extern u8 lbl_80386B50;

extern void fn_8018B588(u32 a, u32 b, Tmp *p);
extern void fn_8018B630(u32 a, u32 b, Sub *p);
extern u32 fn_8018B710(u32 a, u32 b, Tmp *p);

u32 fn_8019436C(u32 arg0, u32 arg1, u32 arg2) {
    Tmp sp14;
    Sub sp8;
    u32 res = 0x80000000;
    s32 v2;

    if ((s8) lbl_80386B50 == 0) {
        lbl_80386B4C = 0;
        lbl_80386B50 = 1;
    }
    if ((*(s32 *) arg1 != -1) && (*(s32 *) arg1 != 0xFF) &&
        (((v2 = *(s32 *) (arg1 + 4)) == 0) ||
         ((arg2 != 0) && (v2 == 2)) || ((arg2 == 0) && (v2 == 3)))) {
        sp14.h6 = *(u16 *) (arg0 + 6);
        sp14.h4 = *(s32 *) arg1;
        sp14.f10 = *(f32 *) (arg0 + 0x10);
        sp14.h14 = *(s16 *) (arg0 + 0x14);
        sp14.h1C = *(s16 *) (arg0 + 0x1C);
        sp14.dC = *(s32 *) (arg0 + 0xC);
        sp14.d8 = *(s32 *) (arg0 + 8);
        sp14.d18 = *(s32 *) (arg1 + 8);
        fn_8018B588(*(u16 *) (arg0 + 6), (u16) * (s32 *) arg1, &sp14);
        fn_8018B630(*(u16 *) (arg0 + 6), *(u16 *) (arg0 + 4), &sp8);
        sp14.d18 -= sp8.w8;
        lbl_80386B4C = lbl_80386B4C + 1;
        if (lbl_80386B4C < 0x10) {
            res = fn_8018B710(*(u16 *) (arg0 + 6), (u16) * (s32 *) arg1, &sp14);
            *(s32 *) (arg0 + 0xC) = sp14.dC;
        }
        lbl_80386B4C -= 1;
    }
    return res;
}

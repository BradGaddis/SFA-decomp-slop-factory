#include "types.h"

typedef struct Rec {
    u8 pad0[4];
    u32 f4;
    u8 pad8[8];
    s32 f10;
    u8 pad14[4];
    s32 f18;
    u8 pad1C[0xC];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[4];
    s16 f38;
    s16 f3A;
    s16 f3C;
    u8 pad3E[2];
    s32 f40;
} Rec;

extern "C" {
extern "C" s32 fn_80194654(u32, u32, u32, u32, u32);
__declspec(section ".data") extern Rec lbl_8029C640[];
extern s32 lbl_80385C40;
extern s32 lbl_80385C48;
extern s32 lbl_80385C50;
}

extern "C" s32 fn_80019F64(u32 arg0) {
    s32 ret;
    Rec *r = &lbl_8029C640[arg0];

    if (r->f10 >= 0) {
        return -4;
    }
    r->f38 = 2;
    ret = 0;
    r->f18 = 0;
    r->f28 = 0;
    r->f2C = 0;
    r->f30 = 0;
    {
        s32 h = fn_80194654(r->f4, 1, 0, 3, 0);
        if (h >= 0) {
            r->f10 = h;
            r->f3A = 1;
            lbl_80385C48 += 1;
            lbl_80385C50 = 1;
        } else {
            r->f38 = -1;
            r->f3A = 0;
            r->f10 = -1;
            r->f40 = -2;
            if (r->f3C != 1) {
                lbl_80385C40 -= 1;
            }
            ret = -6;
        }
    }
    return ret;
}

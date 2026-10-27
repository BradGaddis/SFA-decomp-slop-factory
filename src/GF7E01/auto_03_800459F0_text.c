#include "types.h"

extern s32 lbl_80385AFC;
extern const f32 lbl_803876A8;

void fn_800459F0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x28C) = 0;
    M2C_FIELD(arg0, s32 *, 0x290) = 0;
    M2C_FIELD(arg0, f32 *, 0x294) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x298) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, f32 *, 0x29C) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, s32 *, 0x2A0) = 0;
    M2C_FIELD(arg0, f32 *, 0x2A4) = (f32) lbl_803876A8;
    M2C_FIELD(arg0, s32 *, 0x2A8) = 0;
}

typedef struct {
    u8 pad10D[0x10D];
    u8 p1 : 4;
    u8 b : 1;
    u8 p2 : 3;
} BF_10D;

void fn_80045A1C(void *arg0) {
    if ((u8) M2C_FIELD(arg0, u8 *, 0x1F7) != 0) {
        M2C_FIELD(arg0, s32 *, 0x1FC) = (s32) (M2C_FIELD(arg0, s32 *, 0x1FC) + ((s32) (M2C_FIELD(arg0, s16 *, 0x1F8) * lbl_80385AFC) >> 8));
        if (M2C_FIELD(arg0, s16 *, 0x1F8) > 0) {
            if ((s32) M2C_FIELD(arg0, s32 *, 0x1FC) >= 0x10000) {
                M2C_FIELD(arg0, s32 *, 0x1FC) = 0;
                M2C_FIELD(arg0, u8 *, 0x1F7) = 0U;
                ((BF_10D *) arg0)->b = 0;
            }
        } else if ((s32) M2C_FIELD(arg0, s32 *, 0x1FC) <= -0x10000) {
            M2C_FIELD(arg0, s32 *, 0x1FC) = 0;
            M2C_FIELD(arg0, u8 *, 0x1F7) = 0U;
            ((BF_10D *) arg0)->b = 0;
        }
    }
}

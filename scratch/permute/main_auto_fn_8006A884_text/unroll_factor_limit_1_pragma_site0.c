#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u8 lbl_802BD0EC[];
extern u32 lbl_80385DCC;
extern f32 lbl_80387DE8;
extern f32 lbl_80387ED4;
extern f32 lbl_80387ED8;
extern f32 lbl_80387DEC;
extern f64 lbl_80387E20;
extern s32 lbl_80385DE4;
extern u32 lbl_80385E40;
extern u16 lbl_80385E6E;
extern s16 lbl_80385E6C;
extern f32 lbl_80385E70;
extern f32 lbl_80385E74;
extern f32 lbl_80385E78;

void fn_80011CCC(void *, void *);
void fn_8007017C(u32, s32, f32, void *);
void fn_8006F414(u32, s32, f32, void *);
void fn_8006E888(s32, s32, s32, s32);
void fn_8006DFFC(void);

void fn_8006A884(s32 a, s32 b)
{
    u8 st[0x40] __attribute__((aligned(16)));

    switch (a) {
    case 1:
        break;
    case 2:
        fn_80011CCC(st, lbl_802BD0EC);
        fn_8007017C(lbl_80385DCC, b, lbl_80387DE8, st);
        break;
    case 3:
        switch (b) {
        default:
            fn_8006F414(lbl_80385DCC, b, lbl_80387DE8, lbl_802BD0EC);
            break;
        case 0x16:
        case 0x17:
            lbl_80385E78 = lbl_80387ED8;
            lbl_80385E40 = (u32) fn_8006DFFC;
            lbl_80385E74 = lbl_80387DEC;
            lbl_80385E70 = lbl_80387DEC;
            lbl_80385E6E = 0x5000;
            lbl_80385E6C = (s16) ((f32) lbl_80385DE4 * __fres(lbl_80387ED4));
            fn_8006F414(lbl_80385DCC, b, lbl_80387DE8, lbl_802BD0EC);
            break;
        case 0x14:
            fn_8006E888(b, 0x3BE, 0x3BF, 0);
            break;
        case 0x21:
        case 0x22:
        case 0x23:
            break;
        }
        break;
    }
}

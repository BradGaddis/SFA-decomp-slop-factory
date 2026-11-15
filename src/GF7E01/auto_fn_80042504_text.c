#include "types.h"

extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern f32 lbl_80387620;
extern f32 lbl_80387628;
extern f32 lbl_8038762C;

extern void *fn_80040EE0(void *);
extern f32 fn_8003C180(s32, f32, f32, f32);
extern s32 fn_8003BF68(s32, s32, s32, f32);
extern void fn_80040BC0(u32, s32);
extern void fn_8004059C(u32, u32);
extern void fn_8001295C(u32, u32, s32);
extern void fn_80012900(u32, u32, s32);
extern void fn_800131C4(u32, u32, u32);
extern void fn_8003C754(u32, u32);
extern void fn_80040898(u32, u32, u32, u32);
extern void fn_80040D80(u32, u32, u32);
extern u32 fn_80040028(u32, u32);

u32 fn_80042504(u32 arg0) {
    u8 sp_frame[208] __attribute__((aligned(16)));
#define S(off) (sp_frame + ((off) - 0x10))
#define SF(off) (*(f32 *) S(off))
#define S32(off) (*(s32 *) S(off))
#define SS(off) (*(s16 *) S(off))
#define F(off) (*(f32 *) (arg0 + (off)))
#define W(off) (*(s32 *) (arg0 + (off)))
#define __(off) (*(u32 *) (arg0 + (off)))

    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    s32 t;
    u32 r30;
    u8 *p7;

    if (fn_80040EE0((void *) arg0) == 0) {
        goto out;
    }

    if (W(0x7C) == 0) {
        if (*(s32 *) (*(u8 **) (arg0 + 0x88) + 0) > 0x900) {
            f3 = lbl_8038762C;
            F(0x2E4) = (f32) (lbl_80387628 * lbl_80385B00 + F(0x2E4));
            F(0x2E4) = (f3 > F(0x2E4)) ? F(0x2E4) : f3;
        } else {
            f3 = lbl_80387620;
            F(0x2E4) = (f32) (F(0x2E4) - lbl_80387628 * lbl_80385B00);
            F(0x2E4) = (f3 > F(0x2E4)) ? f3 : F(0x2E4);
        }
        f1 = F(0x2D8);
        F(0x134) = (f32) fn_8003C180(1, f1, F(0x2DC), F(0x2E4));
        W(0x140) = fn_8003BF68((s32) * (s16 *) (arg0 + 0x2E0), (s32) * (s16 *) (arg0 + 0x2E2), 1,
                               F(0x2E4));
    }

    fn_80040BC0(arg0 + 0x110, 1);
    fn_8004059C(arg0 + 0x17C, 0U);
    fn_8004059C(__(0x2E8) + 0x38, 0U);

    p7 = *(u8 **) (arg0 + 0x88);
    SS(0x10) = (s16) ((s16) - * (s32 *) (p7 + 0) >> 1);
    SS(0x12) = (s16) (*(s32 *) (p7 + 4) + 0x8000);
    SS(0x14) = 0;

    fn_8001295C((u32) S(0xB0), (u32) S(0x10), 4);
    fn_80012900((u32) S(0x8C), (u32) S(0x10), 4);

    fn_800131C4((u32) S(0x54), arg0 + 0x110, (u32) S(0xB0));
    fn_8003C754((u32) S(0x60), arg0 + 0x11C);
    fn_800131C4((u32) S(0x48), (u32) S(0x60), (u32) S(0xB0));

    F(0x2C4) = (f32) (*(f32 *) (*(u8 **) (arg0 + 0x84) + 0) + SF(0x54));
    F(0x2C8) = (f32) (*(f32 *) (*(u8 **) (arg0 + 0x84) + 4) + SF(0x58));
    F(0x2CC) = (f32) (*(f32 *) (*(u8 **) (arg0 + 0x84) + 8) + SF(0x5C));

    SF(0x80) = (f32) (F(0x2C4) + SF(0x48));
    SF(0x84) = (f32) (F(0x2C8) + SF(0x4C));
    SF(0x88) = (f32) (F(0x2CC) + SF(0x50));

    fn_800131C4((u32) S(0x3C), arg0 + 0x2B8, (u32) S(0x8C));
    fn_800131C4((u32) S(0x30), arg0 + 0x2C4, (u32) S(0x8C));
    fn_80040898((u32) S(0x30), (u32) S(0x3C), (u32) S(0x30), arg0 + 0x17C);
    fn_800131C4(arg0 + 0x2B8, (u32) S(0x30), (u32) S(0xB0));

    r30 = 1U;
    if (*(u32 *) (*(u8 **) (arg0 + 0x2E8) + 0x38) != 0U) {
        r30 = 0U;
    }

    fn_800131C4((u32) S(0x24), arg0 + 0x40, (u32) S(0x8C));
    fn_800131C4((u32) S(0x18), (u32) S(0x80), (u32) S(0x8C));
    fn_80040898((u32) S(0x18), (u32) S(0x24), (u32) S(0x18), __(0x2E8) + 0x38);
    fn_800131C4(arg0 + 0x40, (u32) S(0x18), (u32) S(0xB0));

    fn_80040D80((u32) S(0x70), arg0 + 0x40, arg0 + 0x2B8);

    if (r30 != 0U) {
        W(0x2D4) = (s32) (W(0x2D4) + (s16) (W(0x2D0) - S32(0x74)));
    }

    t = W(0x2D4);
    W(0x2D4) = (s32) (t - ((s32) ((t >> 6) * lbl_80385AFC) >> 8));
    W(0x2D0) = S32(0x74);
    W(0x50) = S32(0x70);
    W(0x54) = S32(0x74);
    W(0x58) = (s32) ((s32) - W(0x2D4) >> 2);
    F(0x5C) = F(0x128);
    F(0x60) = F(0x12C);

    return fn_80040028(arg0, 0U);
out:
    ;
}

#include "types.h"

#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define MIN(a, b) (((a) > (b)) ? (b) : (a))

extern u8 lbl_802272B8[];
extern u8 lbl_802B2BC0[];
extern f32 lbl_80385B00;
extern s32 lbl_80385D60;
extern const f32 lbl_80387660;
extern const f32 lbl_80387664;

typedef struct {
    f32 out0;
    f32 out1;
    f32 out2;
    s32 in0;
    s32 in1;
    f32 in2;
} Out6;

u32 fn_80040EE0(void *);
void fn_80040C8C(void *, void *, s32, f32);
void fn_80040898(void *, void *, void *, void *);
void fn_8004059C(void *, u32);
void fn_80040BC0(void *, s32);
void fn_8003C754(void *, void *);

u32 fn_80043784(u32 arg0)
{
    Out6 sp;
    u8 *temp_r31;
    u32 var_r3;
    s32 temp_r6;
    u32 temp_r3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f2;
    f32 var_f7;
    f32 var_f7_2;

    var_r3 = fn_80040EE0((void *)arg0);
    if (var_r3 != 0) {
        temp_r31 = *(u8 **)(arg0 + 0x80);
        if (*(u32 *)(arg0 + 0x74) != 0) {
            *(f32 *)(arg0 + 0x2E8) = *(f32 *)(temp_r31 + 0x2D8);
            *(f32 *)(arg0 + 0x2EC) = *(f32 *)(temp_r31 + 0x2DC);
            *(f32 *)(arg0 + 0x2F0) = *(f32 *)(temp_r31 + 0x2DC);
            *(s32 *)(arg0 + 0x2F4) = -1;
            *(s32 *)(arg0 + 0x300) = -2;
            *(u32 *)(arg0 + 0x74) = 0;
        }
        if (*(f32 *)(arg0 + 0x170) >= lbl_80387660) {
            temp_r6 = *(s32 *)(arg0 + 0x2F4);
            if (temp_r6 >= 0) {
                if (temp_r6 < 5) {
                    fn_80040C8C((void *)(arg0 + 0x110),
                                (void *)(lbl_802272B8 + lbl_80385D60 * 0xA0 + (temp_r6 << 5)),
                                *(s32 *)(arg0 + 0x2FC), (f32)*(s32 *)(arg0 + 0x2F8));
                } else {
                    fn_80040C8C((void *)(arg0 + 0x110), (void *)&lbl_802B2BC0,
                                *(s32 *)(arg0 + 0x2FC), (f32)*(s32 *)(arg0 + 0x2F8));
                }
                *(s32 *)(arg0 + 0x300) = *(s32 *)(arg0 + 0x2F4);
                *(s32 *)(arg0 + 0x2F4) = -1;
            }
        }
        fn_80040BC0((void *)(arg0 + 0x110), 0);
        fn_8004059C((void *)(arg0 + 0x17C), 0);
        fn_80040898((void *)(arg0 + 0x2B8), (void *)(arg0 + 0x2B8),
                    (void *)(temp_r31 + 0x2C0), (void *)(arg0 + 0x17C));

        temp_f4 = *(f32 *)(arg0 + 0x2E8);
        temp_f5 = *(f32 *)(arg0 + 0x2D0) * lbl_80385B00;
        var_f2 = -temp_f5;
        temp_f1 = lbl_80385B00 * (*(f32 *)(arg0 + 0x2C4) *
                                  (*(f32 *)(temp_r31 + 0x2D8) - temp_f4));
        var_f2 = MIN(MAX(var_f2, temp_f1), temp_f5);
        *(f32 *)(arg0 + 0x2E8) = temp_f4 + var_f2;

        temp_f6 = *(f32 *)(arg0 + 0x2EC);
        var_f7 = *(f32 *)(arg0 + 0x2D4) * lbl_80385B00;
        temp_f5 = -var_f7;
        temp_f2 = lbl_80385B00 * (*(f32 *)(arg0 + 0x2C8) *
                                  (*(f32 *)(temp_r31 + 0x2DC) - temp_f6));
        var_f7 = MIN(MAX(temp_f5, temp_f2), var_f7);
        *(f32 *)(arg0 + 0x2EC) = temp_f6 + var_f7;

        temp_f6_2 = *(f32 *)(arg0 + 0x2F0);
        var_f7_2 = *(f32 *)(arg0 + 0x2D8) * lbl_80385B00;
        temp_f2_2 = -var_f7_2;
        temp_f1_2 = lbl_80385B00 * (*(f32 *)(arg0 + 0x2CC) *
                                    ((*(f32 *)(temp_r31 + 0x2DC) *
                                      (lbl_80387660 - *(f32 *)(temp_r31 + 0x2E4))) - temp_f6_2));
        var_f7_2 = MIN(MAX(temp_f2_2, temp_f1_2), var_f7_2);
        *(f32 *)(arg0 + 0x2F0) = temp_f6_2 + var_f7_2;

        temp_f31 = *(f32 *)(arg0 + 0x2F0) * *(f32 *)(arg0 + 0x2E4);
        sp.in0 = *(s32 *)(arg0 + 0x11C) - (s32)(lbl_80387664 *
                                                 (*(f32 *)(arg0 + 0x2EC) * *(f32 *)(arg0 + 0x2E0)));
        sp.in1 = *(s32 *)(arg0 + 0x120) + (s32)(lbl_80387664 *
                                                 (*(f32 *)(arg0 + 0x2E8) * *(f32 *)(arg0 + 0x2DC)));
        sp.in2 = *(f32 *)(arg0 + 0x124);
        fn_8003C754(&sp, &sp.in0);

        *(f32 *)(arg0 + 0x40) = *(f32 *)(arg0 + 0x110) + (sp.out0 + *(f32 *)(arg0 + 0x2B8));
        *(f32 *)(arg0 + 0x44) = *(f32 *)(arg0 + 0x114) + (sp.out1 + *(f32 *)(arg0 + 0x2BC));
        *(f32 *)(arg0 + 0x48) = *(f32 *)(arg0 + 0x118) + (sp.out2 + *(f32 *)(arg0 + 0x2C0));
        *(s32 *)(arg0 + 0x50) = -sp.in1;
        *(s32 *)(arg0 + 0x54) = sp.in0;
        *(s32 *)(arg0 + 0x58) = -(s32)(lbl_80387664 * temp_f31);
        *(f32 *)(arg0 + 0x5C) = *(f32 *)(arg0 + 0x128);
        *(f32 *)(arg0 + 0x60) = *(f32 *)(arg0 + 0x12C);
    }
    return sp.in0;
}

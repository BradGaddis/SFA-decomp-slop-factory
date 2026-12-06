#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

__declspec(section ".data") extern u8 lbl_802CF7C0;
extern s32 lbl_80385AE8;
extern s16 lbl_80385F98;
extern u8 lbl_80385F9A;
extern const f64 lbl_80388748;
extern const f32 lbl_80388754;
extern const f32 lbl_80388758;
extern const f32 lbl_8038875C;
extern const f32 lbl_80388760;
extern const f32 lbl_80388764;
extern const f32 lbl_80388768;
extern const f32 lbl_8038876C;
extern const f32 lbl_80388770;
extern const f32 lbl_80388774;
extern const f32 lbl_80388778;

extern void fn_80160E14(s32, s32, f32 *);
extern void fn_80014854(void *);
extern void fn_80162610(s32);
extern void fn_8016106C(s32, s32);
extern f32 fn_80070C78(Vec *, f32, f32);
extern f32 fn_80070B80(void);
extern void fn_80016D70(s32, void *, f32);

void fn_80097B80(void) {
    u8 sp20[0x30];
    f32 sp10[4] __attribute__((aligned(16)));
    s32 r29;
    u8 *r28;
    u8 *r27;
    s32 r26;
    s32 r25;
    s32 r24;
    s32 r21;
    s32 r20;
    s32 r19;
    s32 r18;
    f32 f1;
    f32 f25;
    f32 f26;
    f32 f27;
    f32 f28;
    f32 f29;
    f32 f31;

    if ((s8) lbl_80385F9A == 0) {
        lbl_80385F98 = 0x1414;
        lbl_80385F9A = 1;
    }
    sp10[0] = lbl_80388758;
    sp10[1] = lbl_80388758;
    sp10[2] = lbl_80388758;
    sp10[3] = lbl_8038875C;
    fn_80160E14((s32) lbl_80385F98, -1, sp10);
    fn_80014854(sp20);
    fn_80162610(0);
    fn_8016106C((s32) lbl_80385F98, 3);
    f29 = lbl_8038876C;
    *(f32 *) (sp20 + 0x28) = lbl_80388760;
    f31 = lbl_80388758;
    f27 = lbl_80388764;
    f28 = lbl_80388768;
    for (r21 = -2, r24 = -0x40; r21 < 3; r21++, r24 += 0x20) {
        for (r18 = -1, r25 = -0x10; r18 < 2; r18++, r25 += 0x10) {
            for (r20 = 0, r26 = r24, r27 = &lbl_802CF7C0; r20 < 0x20;
                 r20++, r26 += 1, r27 += 0x10) {
                f26 = f27 * (f32) (r20 & 1);
                f25 = f28 * (f32) (r26 - 0x10);
                for (r19 = 0, r29 = r25, r28 = r27; r19 < 0x10;
                     r19++, r29 += 1, r28 += 1) {
                    *(f32 *) (sp20 + 0x24) = (f29 * (f32) (r29 - 8)) + f26;
                    *(f32 *) (sp20 + 0x2C) = f25;
                    f1 = fn_80070C78((Vec *) (sp20 + 0x24), sp10[3], lbl_80388754);
                    if (f1 >= f31) {
                        f1 = fn_80070B80();
                        if ((s8) *r28 != 0) {
                            f1 = f1 * (lbl_80388770 +
                                       ((lbl_80388774 *
                                         (f32) ((s8) *r28 & 0x7F)) /
                                        lbl_80388778));
                        } else {
                            f1 = f1 * lbl_80388770;
                        }
                        if (lbl_80385AE8 & 1) {
                            f1 = f1 * lbl_80388774;
                        }
                        fn_80016D70((s32) lbl_80385F98, sp20, f1);
                    }
                }
            }
        }
    }
}

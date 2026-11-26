#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025EB00;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".sdata2") extern s32 lbl_80385B14;
extern const f32 lbl_8038A034;
extern volatile f64 lbl_8038A060;

void fn_800FAEE0(f32, void *, void *);

void fn_801096AC(void * __restrict arg0) {
    f32 *var_r30;
    u8 *var_r24;
    u8 *var_r23;
    f32 *var_r21;
    f32 *var_r22;
    s32 temp_r3;
    s32 var_r31;
    s32 var_r18;
    u8 *var_r19;
    s32 var_r16;
    s32 var_r14;
    s32 temp_r0;
    f32 var_f1;
    f64 temp_f30;
    f32 temp_f31;
    void *temp_r15;
    s32 var_r17;
    void *sp10;
    s32 sp14;
    u8 *base2;
    u8 *base;
    void *self = arg0;

    base = (u8 *)&lbl_8025EB00;
    base2 = (u8 *)&lbl_802A2B60;
    sp10 = self;
    if (((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) != 7) && ((s32) lbl_80385B14 == (s32) M2C_FIELD(self, s32 *, 0x38))) {
        var_r18 = 0;
        var_r19 = sp10;
        var_r14 = 0;
        sp14 = 0;
        var_r17 = 0;
        do {
            if ((s32) M2C_FIELD(var_r19, s32 *, 0x1E0) > -1) {
                var_r23 = var_r19;
                temp_f30 = M2C_FIELD(&lbl_8038A060, f64 *, sp14);
                temp_f31 = lbl_8038A034;
                var_r24 = sp10;
                var_r22 = (float *)(base + 0xA4);
                var_r21 = (float *)(base + 0x90);
                var_r30 = (f32 *)(base + 0xB8);
                var_r31 = var_r18 * 4;
                var_r16 = 0;
                do {
                    temp_r0 = M2C_FIELD(var_r19, s32 *, 0x1E4);
                    temp_r15 = var_r24 + 0x40;
                    temp_r3 = M2C_FIELD(base2, u8 *, temp_r0 + 0x143);
                    switch (var_r16) {              /* irregular */
                    case 0:
                        M2C_FIELD(temp_r15, s32 *, 0x44) = M2C_FIELD(base, s32 *, temp_r0 * 4);
                        break;
                    case 1:
                        M2C_FIELD(temp_r15, s32 *, 0x44) = ((s32 *)base)[4 + temp_r3];
                        break;
                    case 4:
                        M2C_FIELD(temp_r15, s32 *, 0x44) = ((s32 *)base)[10 + temp_r3];
                        break;
                    }
                    M2C_FIELD(var_r24, f32 *, 0x40) = (f32) (M2C_FIELD(var_r23, f32 *, 0x1F4) - (f32) sp14);
                    if ((u8) M2C_FIELD(base2, u8 *, 0x153) == 2) {
                        var_f1 = *var_r22;
                        M2C_FIELD(temp_r15, f32 *, 4) = (f32) (var_f1 - (f32) var_r17);
                    } else {
                        var_f1 = *var_r21;
                        M2C_FIELD(temp_r15, f32 *, 4) = (f32) (var_f1 - (f32) sp14);
                    }
                    M2C_FIELD(temp_r15, f32 *, 8) = (f32) (temp_f31 + var_r30[var_r31 / 4]);
                    fn_800FAEE0(var_f1, temp_r15, (void *)((u8 *)temp_r15 + 4));
                    fn_8016F89C((u32) temp_r15);
                    var_r16 += 1;
                    var_r23 += 4;
                    var_r22 += 1;
                    var_r21 += 1;
                    var_r31 += 4;
                    var_r24 += 0x50;
                } while (var_r16 < 5);
            }
            var_r14 += 1;
            var_r18 += 5;
            var_r17 += 8;
            sp14 += 0x10;
            var_r19 += 0x50;
        } while (var_r14 < 3);
    }
}
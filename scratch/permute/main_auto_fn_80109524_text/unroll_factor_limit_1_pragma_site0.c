#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    u8 pad[0x300];
} Blk8025;

__declspec(section ".data") extern M2C_UNK lbl_8025EB00;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_8038A030;
extern const f32 lbl_8038A034;
extern const f32 lbl_8038A038;
extern f32 lbl_8038A03C;
extern f32 lbl_8038A040;
extern const f32 lbl_8038A044;
extern const f32 lbl_8038A048;
extern const f32 lbl_8038A04C;
extern const f32 lbl_8038A050;
extern f32 lbl_8038A054;
extern f32 lbl_8038A058;
extern volatile f32 lbl_8038A05C;

u32 fn_8015CE60();
u32 fn_800FADE0(void *dst, s32 a, s32 b, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);

u32 fn_80109524(u32 arg0, u32 arg1, f32 farg0, f32 farg1) {
    void *temp_r23;
    f32 *phi_r28;
    u32 phi_r29;
    f32 *phi_r27;
    f32 *phi_r26;
    u8 *phi_r25;
    u8 *base;
    s32 phi_r24;
    u32 phi_r3;

    base = (u8 *)&lbl_8025EB00;
    phi_r28 = (float *) (base + 0x68);
    phi_r29 = arg0;
    phi_r27 = (float *) (base + 0x54);
    phi_r26 = (float *) (base + 0x40);
    phi_r25 = (unsigned char *) (arg0 + (arg1 * 0x50));
    phi_r24 = 0;
    do {
        temp_r23 = (void *) (phi_r29 + 0x40);
        phi_r3 = fn_800FADE0(temp_r23, 8, 0, lbl_8038A030, lbl_8038A030,
                             lbl_8038A034, lbl_8038A038, lbl_8038A03C);
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 2) {
            M2C_FIELD(temp_r23, f32 *, 4) = (f32) *phi_r28;
        } else {
            M2C_FIELD(temp_r23, f32 *, 4) = (f32) *phi_r27;
        }
        M2C_FIELD(phi_r25, f32 *, 0x1F4) = (f32) *phi_r26;
        switch (phi_r24) {
        case 0:
            M2C_FIELD(temp_r23, f32 *, 0x18) = (f32) lbl_8038A038;
            M2C_FIELD(temp_r23, f32 *, 0x1C) = (f32) lbl_8038A03C;
            M2C_FIELD(temp_r23, f32 *, 0x10) = (f32) lbl_8038A040;
            M2C_FIELD(temp_r23, s32 *, 0x44) = (s32) M2C_FIELD(base, s32 *, 0);
            break;
        case 1:
            M2C_FIELD(temp_r23, f32 *, 0x18) = (f32) lbl_8038A044;
            M2C_FIELD(temp_r23, f32 *, 0x1C) = (f32) lbl_8038A044;
            M2C_FIELD(temp_r23, s32 *, 0x44) = (s32) M2C_FIELD(base, s32 *, 0x10);
            break;
        case 2:
            M2C_FIELD(temp_r23, f32 *, 0x18) = (f32) lbl_8038A048;
            M2C_FIELD(temp_r23, f32 *, 0x1C) = (f32) lbl_8038A04C;
            M2C_FIELD(temp_r23, f32 *, 0x10) = (f32) lbl_8038A050;
            M2C_FIELD(temp_r23, s32 *, 0x44) = phi_r3 + 0x1AD4;
            phi_r3 = 0x10000000U;
            break;
        case 3:
            phi_r3 = 0x10000000U;
            M2C_FIELD(temp_r23, f32 *, 0x18) = (f32) lbl_8038A054;
            M2C_FIELD(temp_r23, f32 *, 0x1C) = (f32) lbl_8038A058;
            M2C_FIELD(temp_r23, s32 *, 0x44) = phi_r3 | 0x1AC7;
            break;
        case 4:
            M2C_FIELD(temp_r23, f32 *, 0x18) = (f32) lbl_8038A05C;
            M2C_FIELD(temp_r23, f32 *, 0x1C) = (f32) lbl_8038A04C;
            M2C_FIELD(temp_r23, s32 *, 0x44) = (s32) M2C_FIELD(base, s32 *, 0x28);
            break;
        }
        phi_r24++;
        phi_r28 += 1;
        phi_r29 += 0x50;
        phi_r27 += 1;
        phi_r26 += 1;
        phi_r25 += 4;
    } while (phi_r24 < 5);
    return phi_r3;
}

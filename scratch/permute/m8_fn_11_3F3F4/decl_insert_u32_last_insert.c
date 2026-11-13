#include "types.h"

extern M2C_UNK fn_11_33BE8();              /* extern */
extern s32 fn_11_33C30();               /* extern */
void *fn_11_340BC(u8, s16, M2C_UNK, M2C_UNK);       /* extern */
extern M2C_UNK fn_80047C0C();                  /* extern */
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;

void fn_11_3F3F4(u8 * __restrict arg0) {
    u8 *self = arg0;
    u32 b0;
    u8 sp_frame[20] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(u8 *)(sp_frame - 0x10))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))

    u32 temp_r0;
    u8 *temp_r29;
    u8 *temp_r30;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r6;

    temp_r0 = M2C_FIELD(self, u32 *, 0x34);
    temp_r3 = M2C_FIELD(self, void **, 0x50);
    temp_r6 = M2C_FIELD(self, void **, 0x3C);
    temp_r29 = temp_r3;
    switch (temp_r0) {
    case 0:
        if (fn_11_340BC(M2C_FIELD(temp_r6, u8 *, 0xE), M2C_FIELD(temp_r6, s16 *, 0xA), 0x45, 0) == NULL) {
            M2C_FIELD(self, u32 *, 0x34) = 0xAU;
        } else {
            M2C_FIELD(self, u32 *, 0x34) = (u32) (M2C_FIELD(self, u32 *, 0x34) + 1);
        }
    default:
        return;
    case 1:
        temp_r3_2 = fn_11_340BC(M2C_FIELD(temp_r6, u8 *, 0xE), M2C_FIELD(temp_r6, s16 *, 0xA), 0x45, 0);
        if (fn_11_33C30(M2C_FIELD(self, s32 *, 0x10), temp_r3_2, self + 0x38) == 1) {
            fn_8010E384((s32) M2C_FIELD(temp_r3_2, s16 *, 4), &arg_sp20);
            fn_80055034(M2C_FIELD(self, void **, 0x50), &arg_sp20);
            M2C_FIELD(self, u32 *, 0x34) = (u32) (M2C_FIELD(self, u32 *, 0x34) + 1);
        }
        break;
    case 2:
        temp_r30 = fn_11_340BC(M2C_FIELD(temp_r6, u8 *, 0xE), M2C_FIELD(temp_r6, s16 *, 0xA), 0x45, 0);
        fn_80047C0C(temp_r29, &arg_sp10);
        if (arg_sp10 & 1) {
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 5) {
                fn_11_33BE8(M2C_FIELD(self, s32 *, 0x10), temp_r30, M2C_FIELD(self, s32 *, 0x40));
                M2C_FIELD(self, u32 *, 0x34) = (u32) (M2C_FIELD(self, u32 *, 0x34) + 1);
            } else {
                M2C_FIELD(self, u32 *, 0x34) = 0xBU;
            }
        }
        break;
    case 3:
        if (fn_80110780((s32) (u8) M2C_FIELD(self, s32 *, 0x40)) == 0) {
            if (fn_80110754((s32) (u8) M2C_FIELD(self, s32 *, 0x40)) == 0) {
                M2C_FIELD(self, u32 *, 0x34) = (u32) (M2C_FIELD(self, u32 *, 0x34) + 1);
            } else {
                M2C_FIELD(self, u32 *, 0x34) = 0xBU;
            }
        }
        break;
    case 4:
        fn_80055010(temp_r3);
        M2C_FIELD(self, u32 *, 0x34) = 0xAU;
        break;
    case 11:
        fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r3);
        fn_8003CFD0((u32) &lbl_802B2900, (u32) temp_r29);
        fn_8003CFD0((u32) &lbl_802B2900, (u32) self);
        return;
    }
}

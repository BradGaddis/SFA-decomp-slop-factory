#include "types.h"

typedef struct S_auto_fn_800B2BA8_text_0 {
    u8 pad_000[0x38];
    u16 f_038;
    u8 pad_03A[0x2];
    s32 f_03C;
    u8 pad_040[0x40];
    s32 f_080;
    u8 pad_084[0x4];
    f32 f_088;
    u8 pad_08C[0xBC];
    u16 f_148;
} S_auto_fn_800B2BA8_text_0;
extern void * fn_800C3AB8(u32);
extern void fn_800B3B38(s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void fn_800C3AF8(u32);
extern const f32 lbl_80388FE8;
extern const f32 lbl_80389060;
extern const f32 lbl_80389064;
extern s32 lbl_80386068;
extern u8 lbl_802A2B60[];
extern u8 lbl_8038611C;

void fn_800B2BA8(S_auto_fn_800B2BA8_text_0 *arg0, f32 farg0, f32 farg1) {
    s32 temp_r3;
    s32 var_r5;
    u16 temp_r0;

    if ((s32) M2C_FIELD(lbl_802A2B60, u8 *, 0x1A8) == 1) {
        M2C_FIELD(lbl_802A2B60, u8 *, 0x1A8) = (u8) (M2C_FIELD(lbl_802A2B60, u8 *, 0x1A8) + 1);
        if (fn_800C3AB8(M2C_FIELD(lbl_80386068, u32 *, 0x3C)) == NULL) {
            fn_800C3AF8(M2C_FIELD(lbl_80386068, u32 *, 0x3C));
        }
    }
    temp_r0 = M2C_FIELD(lbl_802A2B60, u16 *, 0x148);
    if ((s32) lbl_8038611C != (temp_r0 & 1)) {
        lbl_8038611C = (u8) (temp_r0 & 1);
    }
    if (!(temp_r0 & 4)) {
        temp_r0 = arg0->f_038;
        if ((s32) temp_r0 < 7) {
            if ((s32) temp_r0 != 4) {
                return;
            }
            goto block_10;
        }
        if ((s32) temp_r0 < 0xD) {
block_10:
            if (arg0->f_088 > lbl_80388FE8) {
                var_r5 = 0;
            } else {
                var_r5 = 1;
            }
            fn_800B3B38((s32) M2C_FIELD(lbl_80386068, u32 *, 0x3C), arg0->f_080, var_r5, 0x10100020, 0x45, 0x41, 0, lbl_80389060, lbl_80389064);
        }
    }
}

#include "types.h"

extern f32 fn_80020650();                    /* extern */
extern void fn_16_1848();
__declspec(section ".data") extern M2C_UNK lbl_16_data_0;
__declspec(section ".data") extern f32 lbl_16_rodata_23C;
__declspec(section ".data") extern f32 lbl_16_rodata_26C;
__declspec(section ".data") extern const f32 lbl_16_rodata_294;
__declspec(section ".data") extern f32 lbl_16_rodata_2A4;
__declspec(section ".data") extern f32 lbl_16_rodata_2A8;
extern M2C_UNK lbl_80223470;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_16_18A4(u8 const *arg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))

    f32 temp_f31;
    s32 temp_r0;
    s32 var_r28;
    s32 var_r3;
    u32 *var_r30;
    u32 temp_r28;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r27_2;
    u32 var_r30_2;
    u8 *temp_r27;
    u8 *var_r27;

    var_r30 = M2C_FIELD(arg0, u32 **, 0xCC);
    if ((var_r30 != NULL) && ((u32) *var_r30 == (u32) M2C_FIELD(arg0, u32 *, 0xD0))) {

    } else {
        var_r30 = NULL;
    }
    if ((var_r30 != NULL) && ((s32) M2C_FIELD(var_r30, s32 *, 0x34) == 2) && !(M2C_FIELD(var_r30, f32 *, 0x39C) < M2C_FIELD(&lbl_16_data_0, f32 *, 0x234)) && ((s16) M2C_FIELD(var_r30, s16 *, 0xDE) > 0)) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0xC8) <= 0) {
            if ((s8) M2C_FIELD(var_r30, u8 *, 0x33D) != 0) {
                M2C_FIELD(arg0, f32 *, 0xC0) = (f32) (M2C_FIELD(arg0, f32 *, 0xC0) - lbl_80385B08);
                ((s32)0);
                if (M2C_FIELD(arg0, f32 *, 0xC0) == lbl_16_rodata_23C) {
                    M2C_FIELD(arg0, s32 *, 0xC8) = (s32) M2C_FIELD(&lbl_16_data_0, f32 *, 0x23C);
                    M2C_FIELD(arg0, s32 *, 0xD4) = -1;
                    M2C_FIELD(arg0, f32 *, 0xC4) = (f32) lbl_16_rodata_26C;
                }
            } else {
                var_r28 = 0;
                M2C_FIELD(arg0, s32 *, 0xC8) = 0x14;
                temp_f31 = lbl_16_rodata_2A4;
                var_r30_2 = 0U;
                var_r27 = (u8 *)&lbl_16_data_0 + 0x3F4;
                do {
                    ((s32)0);
                    if (fn_80020650(var_r27, arg0 + 0x70) == temp_f31) {
                        var_r28 += 1;
                    }
                    var_r30_2 += 1;
                    var_r27 += 0xC;
                } while (var_r30_2 < 7U);
                if (var_r28 <= 0) {
                    var_r3 = 0;
                } else {
                    var_r3 = fn_800203E4(var_r28 - 1);
                }
                M2C_FIELD(arg0, s32 *, 0xD4) = var_r3;
                M2C_FIELD(arg0, f32 *, 0xC4) = (f32) lbl_16_rodata_2A8;
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0xC0) = (f32) (M2C_FIELD(arg0, f32 *, 0xC0) - lbl_80385B08);
            if (!(M2C_FIELD(arg0, f32 *, 0xC0) > lbl_16_rodata_23C)) {
                temp_r0 = M2C_FIELD(arg0, s32 *, 0xD4);
                var_r27_2 = fn_8001DB04(0U);
                if ((temp_r0 >= 0) && ((u32) temp_r0 < 7U)) {
                    temp_r27 = (u8 *)&lbl_16_data_0 + 0x3F4 + (temp_r0 * 0xC);
                    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) var_r30, -1, 0x400);
                    temp_r3 = temp_ret;
                    if (temp_r3) {
                        fn_8002010C(temp_r3, 2U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
                        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_16_1848);
                        M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
                        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(temp_r27, f32 *, 0);
                        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(temp_r27, f32 *, 4);
                        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(temp_r27, f32 *, 8);
                        M2C_FIELD(temp_r3, f32 *, 0xE0) = (f32) lbl_16_rodata_294;
                        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x100);
                        M2C_FIELD(temp_r3, s32 *, 0xC4) = 0;
                    }
                    var_r27_2 = temp_r3;
                }
                if (var_r27_2 != 0) {
                    temp_r28 = M2C_FIELD(arg0, s32 *, 0xC8) << 0xD;
                    fn_8015D214((s32) (arg0 + 0x40));
                    fn_8015D484(temp_r28, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8015EA1C(&arg_sp20, (u8 *)&lbl_16_data_0 + 0x1D8 + ((4 - ((s32) M2C_FIELD(arg0, s32 *, 0xC8) / 8)) * 0xC), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8015D2A4(0x2000U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8015EAE8(&arg_sp10, &lbl_80223470);
                    fn_80026DFC((s32) arg0, (s32) &arg_sp20, (s32) &arg_sp10, 0x60, (s32) var_r27_2);
                    M2C_FIELD(arg0, s32 *, 0xC8) = (s32) (M2C_FIELD(arg0, s32 *, 0xC8) - 1);
                    if ((s32) M2C_FIELD(arg0, s32 *, 0xC8) <= 0) {
                        M2C_FIELD(arg0, f32 *, 0xC0) = (f32) lbl_16_rodata_294;
                        return;
                    }
                    M2C_FIELD(arg0, f32 *, 0xC0) = (f32) M2C_FIELD(arg0, f32 *, 0xC4);
                }
            }
        }
    }
}

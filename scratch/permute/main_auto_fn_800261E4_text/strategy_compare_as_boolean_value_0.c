#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
extern const f32 lbl_803870B8;
extern const f32 lbl_803870BC;
extern const f64 lbl_803870C0;

u32 fn_800261E4(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x30))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x20))
#define arg_sp20 (*(M2C_UNK *)(sp_frame - 0x10))

    u32 temp_r3;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    __typeof__(fn_80028884(M2C_FIELD(&lbl_802A2B60, u32 *, 0x190), arg0, arg1, (u32) &arg_sp10, (u32) &lbl_802A2B50, arg3)) __m2c_bw3;
    if ((arg3 < 0) != 0) {
        goto block_3;
    }
    if ((s32) arg3 >= 0xA8) {
        goto block_3;
    }
    if (arg2 != 0) {
        goto block_4;
    }
block_3:
    return (*( u32 *)(void *)&(lbl_803870B8));
block_4:
    temp_r3 = fn_80025BE4((s32) arg2, (s32) &lbl_802A3050, (s32) arg2);
    if (temp_r3 == 0) {
        goto block_7;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    __m2c_bw1 = (fn_80030E34((u32) &arg_sp20, arg1, temp_r3 + 0x90, temp_r3 + 0x40, (f32) *((u8 *)&lbl_802A3050 + (arg3 * 0x28)) / lbl_803870BC, (f32) lbl_803870C0, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */)));
    if ((*( f32 *)(void *)&__m2c_bw1) != lbl_803870B8) {
        goto block_8;
    }
    return (*( u32 *)(void *)&(lbl_803870B8));
block_7:
    fn_8015E8A8(&arg_sp20, arg2 + 0x70, (void *) arg1);
block_8:
    if ((s32) arg3 < 0) {
        goto block_10;
    }
    if ((s32) arg3 < 0xA8) {
        goto block_11;
    }
block_10:
    return (*( u32 *)(void *)&(lbl_803870B8));
block_11:
    fn_8015E904(&arg_sp10, &arg_sp20);
    __m2c_bw3 = (fn_80028884(M2C_FIELD(&lbl_802A2B60, u32 *, 0x190), arg0, arg1, (u32) &arg_sp10, (u32) &lbl_802A2B50, arg3));
    __m2c_bw2 = ((*( f32 *)(void *)&__m2c_bw3));
    return (*( u32 *)(void *)&__m2c_bw2);
}
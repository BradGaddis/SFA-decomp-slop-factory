#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802DCB90;
extern s32 lbl_80385B14;
extern const f32 lbl_8038A138;
extern const f32 lbl_8038A13C;
extern const f32 lbl_8038A140;
extern f32 lbl_8038A144;
extern f32 lbl_8038A148;
extern const f32 lbl_8038A14C;

u32 fn_8010AFF4(u32 arg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))

    f32 temp_f31;
    s32 var_r30;
    u32 temp_r29;
    u32 var_r31;
    u32 var_r3;

    var_r3 = arg0;
    temp_r29 = var_r3;
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x10) {
        goto block_7;
    }
    if ((s32) lbl_80385B14 > 4) {
        goto block_7;
    }
    var_r3 = (u32) &lbl_802DCB90;
    temp_f31 = lbl_8038A138;
    var_r31 = (u32) &lbl_802DCB90;
    var_r30 = 0;
    goto loop_6;
block_3:
    fn_8001DA20(0U, (u32) &arg_sp10);
    fn_8015E8A8(&arg_sp10, &arg_sp10, (void *) var_r31);
    fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    fn_8015D1C4();
    var_r3 = fn_8015EB54(var_r31 + 0x10, var_r31, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    if (!(M2C_FIELD(var_r31, f32 *, 0x18) < temp_f31)) {
        goto block_5;
    }
    fn_800FADE0(lbl_8038A13C + M2C_FIELD(var_r31, f32 *, 0x10), lbl_8038A140 + M2C_FIELD(var_r31, f32 *, 0x14), lbl_8038A144, lbl_8038A148, lbl_8038A14C);
    var_r3 = fn_8016F89C(temp_r29 + 0x40);
block_5:
    var_r31 += 0x20;
    var_r30 += 1;
loop_6:
    if (var_r30 < (s32) M2C_FIELD(temp_r29, s32 *, 0x90)) {
        goto block_3;
    }
block_7:
    return var_r3;
}
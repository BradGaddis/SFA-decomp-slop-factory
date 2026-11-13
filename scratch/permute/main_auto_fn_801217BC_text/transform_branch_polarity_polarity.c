#include "types.h"

extern const f32 lbl_8038A6D8;

u32 fn_801217BC(u32 arg0) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))

    s32 var_r30;
    u32 (*temp_r12)(u32);
    u32 var_r3;
    u8 *var_r31;

    var_r31 = M2C_FIELD(arg0, void **, 0xC0);
    fn_8001DA20(0U, (u32) &arg_sp20);
    var_r3 = fn_8002045C((s32) &arg_sp20, (s32) &arg_sp20);
    var_r30 = 0;
loop_8:
    if (var_r30 < (s8) M2C_FIELD(arg0, u8 *, 0xC4)) {
        if (M2C_FIELD(var_r31, u16 *, 6) & 1) {
            if (fn_80070990(M2C_FIELD(var_r31, void **, 0xA8), (s32) (var_r31 + 0x40), M2C_ERROR(/* Read from unset register $r5 */)) > lbl_8038A6D8) {
                fn_8002045C((s32) &arg_sp10, (s32) (var_r31 + 0x70));
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (!(arg_sp18 == arg_sp28)) {
        return var_r3;
    }
        }
        fn_8015D214((s32) (var_r31 + 0x40));
        fn_801621B0((s32) M2C_FIELD(var_r31, void **, 0xA8), M2C_ERROR(/* Read from unset register $r4 */));
        var_r3 = 1;
        M2C_FIELD(var_r31, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r31, u8 *, 0xB1) | 4);
        } else {
        var_r3 = 0;
        M2C_FIELD(var_r31, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r31, u8 *, 0xB1) & ~4);
        }
        }
        var_r30 += 1;
        var_r31 += 0xC0;
        goto loop_8;
        }
        temp_r12 = M2C_FIELD(arg0, u32 (**)(u32), 0xC8);
        if (temp_r12 != NULL) {
        var_r3 = temp_r12(arg0);
}
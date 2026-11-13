#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223480;
__declspec(section ".data") extern M2C_UNK lbl_802A65A0;
extern const f32 lbl_80387088;
extern const f32 lbl_8038709C;
extern const f32 lbl_803870A0;
extern f32 lbl_803870B0;

void fn_80025264(u32 arg0, f32 farg0) {
    u8 sp_frame[96] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp60 (*(u32 *)(sp_frame + 0x40))
#define arg_sp64 (*(u32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp6C (*(f32 *)(sp_frame + 0x4C))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp7C (*(f32 *)(sp_frame + 0x5C))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(u8 *)(sp_frame + 0x64))

    M2C_UNK *var_r4;
    f32 temp_f1;
    f32 temp_f3;
    s16 temp_r26;
    s32 var_r25;
    s32 var_r27;
    u32 (*temp_r12)(u32, u32 *);
    u32 temp_r24;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 var_r3;
    u8 *temp_r30;
    u8 *var_r29;

    var_r3 = arg0;
    var_r4 = &lbl_80223480;
    arg_sp64 = 0U;
    var_r29 = M2C_FIELD(&lbl_802A65A0, void **, 0);
    temp_r24 = var_r3;
    arg_sp68 = lbl_80387088;
    temp_r26 = M2C_FIELD(&lbl_802A65A0, s16 *, 8);
    var_r25 = 0;
    var_r27 = 0;
loop_19:
    if (temp_r26 > var_r27) {
        temp_r30 = M2C_FIELD(var_r29, void **, 0);
        if (temp_r30 != NULL) {
            var_r3 = M2C_FIELD(temp_r30, u32 *, 0);
            if ((var_r3 == (u32) M2C_FIELD((u32) var_r29, u32 *, 4)) && ((u32) M2C_FIELD(temp_r24, u32 *, 0) != (u32) temp_r30)) {
                var_r3 = M2C_FIELD(temp_r24, u32 *, 0x24);
                if (var_r3 & M2C_FIELD(temp_r30, u16 *, 0xC8)) {
                    arg_sp20 = M2C_FIELD(var_r29, f32 *, 0x40);
                    arg_sp24 = M2C_FIELD(var_r29, f32 *, 0x44);
                    arg_sp28 = M2C_FIELD(var_r29, f32 *, 0x48);
                    fn_8015E8A8(&arg_sp10, &arg_sp20, temp_r24 + 4);
                    temp_ret = fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    temp_f1 = (*( f32 *)(void *)&(temp_ret));
                    var_r3 = temp_ret;
                    var_r4 = (M2C_UNK *) (u32) (u64) temp_ret;
                    temp_f3 = M2C_FIELD(temp_r24, f32 *, 0x10);
                    if (temp_f1 < temp_f3) {
                        if (temp_f1 > lbl_803870B0) {
                            if (var_r25 == 0) {
                                fn_80067828(M2C_FIELD(temp_r24, f32 *, 4), M2C_FIELD(temp_r24, f32 *, 0xC), temp_f3);
                                var_r25 = 1;
                            }
                            fn_8015E8DC(&arg_sp10, &arg_sp10, ((s32)0));
                            temp_ret_2 = fn_80061F84(temp_r24 + 4, (u32) &arg_sp10, (u32) &arg_sp30, M2C_FIELD(temp_r24, u32 *, 0), 1U, lbl_8038709C, temp_f1, ((s32)0), ((s32)0), ((s32)0));
                            var_r4 = (M2C_UNK *) (u32) (u64) temp_ret_2;
                            if (!((*( f32 *)(void *)&(temp_ret_2)) > lbl_80387088) || ((var_r3 = (u32) M2C_FIELD(var_r29, void **, 0), ((var_r3 == 0) == 0)) && (var_r3 == arg_sp60))) {
                                goto block_12;
                            }
                        } else {
block_12:
                            var_r4 = &lbl_80223480;
                            var_r3 = (u32) M2C_FIELD(var_r29, void **, 0);
                            arg_sp64 = var_r3;
                            arg_sp6C = arg_sp20;
                            arg_sp70 = arg_sp24;
                            arg_sp74 = arg_sp28;
                            arg_sp78 = M2C_FIELD(&lbl_80223480, f32 *, 0);
                            arg_sp7C = M2C_FIELD(&lbl_80223480, f32 *, 4);
                            arg_sp80 = M2C_FIELD(&lbl_80223480, f32 *, 8);
                            arg_sp68 = lbl_803870A0;
                            arg_sp84 = M2C_FIELD(temp_r30, u8 *, 0xCC);
                            if ((var_r3 != 0) && (M2C_FIELD(var_r3, u8 *, 5) & 2)) {
                                var_r4 = M2C_FIELD(var_r3, M2C_UNK **, 0);
                                if ((void *) (var_r4 + 0x10000) != (void *)-1U) {
                                    temp_r12 = M2C_FIELD(var_r3, u32 (**)(u32, u32 *), 0xC4);
                                    if ((temp_r12 != NULL) && ((u16) M2C_FIELD(temp_r24, u16 *, 0x28) < 0xA8U)) {
                                        temp_ret_3 = temp_r12(temp_r24, &arg_sp64);
                                        var_r3 = temp_ret_3;
                                        var_r4 = (M2C_UNK *) (u32) (u64) temp_ret_3;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        var_r27 += 1;
        var_r29 += 0xA0;
        goto loop_19;
    }
    if (var_r25 != 0) {
        fn_80067728(var_r3, (u32) var_r4, ((s32)0), ((s32)0));
    }
}

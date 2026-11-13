#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_11_3E04C(); /* extern */
extern M2C_UNK fn_11_3E3D4();                              /* extern */
extern M2C_UNK fn_11_3E51C();                        /* extern */
extern M2C_UNK fn_11_3E554();                        /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_11B0;
__declspec(section ".data") extern const f32 lbl_11_rodata_11B4;

void fn_11_268BC(u8 *arg0) {
    u8 sp_frame[20] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))

    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u8 *temp_r30;
    u8 *phi_r31;

    temp_r3 = M2C_FIELD(arg0, u32 *, 0x214);
    if (temp_r3 != 0U) {
        phi_r31 = (unsigned char *) (temp_r3 + 0x38);
    } else {
        phi_r31 = arg0 + 0x21C;
    }
    if (lbl_11_rodata_11B4 != M2C_FIELD(arg0, f32 *, 0x1C8)) {
        fn_11_3E3D4();
    }
    if (M2C_FIELD(arg0, u16 *, 0x12E) & 0x40) {
        temp_r30 = M2C_FIELD(arg0, void **, 0xC0);
        fn_8015D1C4();
        fn_8015D840(((s32)0), ((s32)0), ((s32)0));
        if ((s32) M2C_FIELD(temp_r30, u8 *, 0x1C) != 2) {

        } else {
            fn_8015D840(((s32)0), ((s32)0), ((s32)0));
        }
        temp_ret = fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_2 = fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x90), (u32) (u64) temp_ret, ((s32)0), (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_3 = fn_8015D660(M2C_FIELD(arg0, u32 *, 0x98), (u32) (u64) temp_ret_2, ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_r3_2 = temp_ret_3;
        temp_r4 = (u32) (u64) temp_ret_3;
        if ((s32) M2C_FIELD(temp_r30, u8 *, 0x1C) != 2) {

        } else {
            fn_8015D840((s32) temp_r3_2, (s32) temp_r4, ((s32)0));
        }
        fn_8015D25C(&arg_sp10);
        fn_11_3E04C(arg0, M2C_FIELD(arg0, s16 *, 0xF4), phi_r31, 0, 0, &arg_sp10);
    } else {
        fn_11_3E04C(arg0, M2C_FIELD(arg0, s16 *, 0xF4), phi_r31, 0, 0, NULL);
    }
    fn_11_3E554(arg0);
    fn_8001FD28(arg0);
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015D840((s32) &lbl_11_rodata_11B0, ((s32)0), ((s32)0));
    fn_80162108();
    fn_8001FCF0(arg0);
    fn_11_3E51C(arg0);
}

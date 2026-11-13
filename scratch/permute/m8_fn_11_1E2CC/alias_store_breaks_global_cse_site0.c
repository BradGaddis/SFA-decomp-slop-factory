#include "types.h"

extern M2C_UNK fn_11_3E04C(); /* extern */
extern M2C_UNK fn_11_3E3D4();                              /* extern */
extern M2C_UNK fn_11_3E41C();                              /* extern */
extern M2C_UNK fn_11_3E51C();                        /* extern */
extern M2C_UNK fn_11_3E554();                        /* extern */
extern M2C_UNK fn_11_41FDC();    /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1018;
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_FC4;
__declspec(section ".data") extern f32 lbl_11_rodata_FD4;
__declspec(section ".data") extern f32 lbl_11_rodata_FD8;

void fn_11_1E2CC(u8 *arg0) {
    u8 sp_frame[96] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x50))

    u32 temp_r3;
    u32 temp_ret_2;
    u8 *phi_r30;
    u32 temp_r0;
    u32 temp_ret;

    temp_r3 = M2C_FIELD(arg0, u32 *, 0x1B4);
    if (temp_r3 != 0U) {
        phi_r30 = (unsigned char *) (temp_r3 + 0x38);
    } else {
        phi_r30 = arg0 + 0x230;
    }
    temp_r0 = M2C_FIELD(arg0, u32 *, 0x104);
    if ((temp_r0 == 6U) || (temp_r0 == 5U)) {
        if (lbl_11_rodata_FD8 != M2C_FIELD(arg0, f32 *, 0x124)) {
            fn_11_3E3D4();
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 0x1B8) != 0U) {
            fn_11_3E41C();
        }
        fn_8015D1C4();
        fn_8015D840(((s32)0), ((s32)0), ((s32)0));
        fn_8015D840((s32) &lbl_11_rodata_1018, (s32) &lbl_11_rodata_FD4, ((s32)0));
        temp_ret = fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_ret_2 = fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x90), (u32) (u64) temp_ret, ((s32)0), (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015D660(M2C_FIELD(arg0, u32 *, 0x98), (u32) (u64) temp_ret_2, ((s32)0), (*( f32 *)(void *)&(temp_ret_2)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015D25C(&arg_sp70);
        fn_11_3E04C(arg0, M2C_FIELD(arg0, s16 *, 0xF4), phi_r30, 0, 0, &arg_sp70);
        return;
    }
    arg_sp20 = M2C_FIELD(&lbl_11_rodata_FC4, s32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_11_rodata_FC4, s32 *, 4);
    arg_sp28 = M2C_FIELD(&lbl_11_rodata_FC4, s32 *, 8);
    fn_8015D1C4();
    fn_8015D484(M2C_FIELD(arg0, u32 *, 0x17C), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015EAE8(&arg_sp20, &arg_sp20);
    *((s32 *) &arg_sp10) = arg_sp20;
    arg_sp14 = arg_sp24;
    arg_sp18 = arg_sp28;
    fn_11_41FDC(&arg_sp30, &arg_sp10, M2C_FIELD(arg0, s32 *, 0x180), arg_sp20);
    fn_8015D1C4();
    fn_8015D840(((s32)0), ((s32)0), ((s32)0));
    fn_8015D974(((s32)0), ((s32)0));
    fn_11_3E554(arg0);
    fn_8001FD28(arg0);
    fn_80162108();
    fn_8001FCF0(arg0);
    fn_11_3E51C(arg0);
}

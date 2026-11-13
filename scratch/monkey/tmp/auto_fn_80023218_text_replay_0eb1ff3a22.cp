#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80025C58(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003E944(M2C_UNK);
extern "C" M2C_UNK fn_8015D1C4();
extern "C" M2C_UNK fn_8015D214(M2C_UNK);
extern "C" M2C_UNK fn_8015D25C(void *);
extern "C" M2C_UNK fn_8015D2A4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D484(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D660(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D840(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015D8DC(M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8020A030;
__declspec(section ".data") extern M2C_UNK lbl_8020A070;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

extern "C" void fn_80023218(u32 arg0) {
    u8 sp_frame[76] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f64 *)(sp_frame - 0x10))
#define arg_sp18 (*(f64 *)(sp_frame - 0x8))
#define arg_sp20 (*(f64 *)(sp_frame + 0x0))
#define arg_sp28 (*(f64 *)(sp_frame + 0x8))
#define arg_sp30 (*(f64 *)(sp_frame + 0x10))
#define arg_sp38 (*(f64 *)(sp_frame + 0x18))
#define arg_sp40 (*(f64 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f64 *)(sp_frame + 0x28))
#define arg_sp50 (*(f64 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f64 *)(sp_frame + 0x38))
#define arg_sp60 (*(f64 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f64 *)(sp_frame + 0x48))
#define arg_sp70 (*(f64 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f64 *)(sp_frame + 0x58))
#define arg_sp80 (*(f64 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f64 *)(sp_frame + 0x68))

    f32 var_f1;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 var_r3;
    u32 var_r4;
    u8 *temp_r31;
    u8 *temp_r3;

    temp_r31 = (unsigned char *) (arg0 + 0x40);
    fn_8015D1C4();
    fn_8015D840(((s32)0), ((s32)0), ((s32)0));
    fn_8015D25C( (void *)(M2C_UNK)(arg0 + 0xF0) );
    temp_r3 = (unsigned char *) (fn_8003E944(0));
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) != 1) {
        goto block_3;
    }
    if (temp_r3 == NULL) {
        goto block_3;
    }
    arg_sp50 = M2C_FIELD(&lbl_8020A030, f64 *, 0);
    arg_sp58 = M2C_FIELD(&lbl_8020A030, f64 *, 8);
    arg_sp58 = M2C_FIELD(temp_r3, f32 *, 0xB0);
    arg_sp68 = M2C_FIELD(&lbl_8020A030, f64 *, 0x18);
    arg_sp50 = M2C_FIELD(temp_r3, f32 *, 0x90);
    arg_sp54 = M2C_FIELD(temp_r3, f32 *, 0xA0);
    arg_sp68 = M2C_FIELD(temp_r3, f32 *, 0xB4);
    arg_sp78 = M2C_FIELD(&lbl_8020A030, f64 *, 0x28);
    arg_sp60 = M2C_FIELD(&lbl_8020A030, f64 *, 0x10);
    arg_sp70 = M2C_FIELD(&lbl_8020A030, f64 *, 0x20);
    arg_sp80 = M2C_FIELD(&lbl_8020A030, f64 *, 0x30);
    arg_sp78 = M2C_FIELD(temp_r3, f32 *, 0xB8);
    arg_sp88 = M2C_FIELD(&lbl_8020A030, f64 *, 0x38);
    arg_sp88 = M2C_FIELD(temp_r31, f32 *, 0x48);
    M2C_FIELD(arg0, f64 *, 0x1D0) = arg_sp50;
    arg_sp60 = M2C_FIELD(temp_r3, f32 *, 0x94);
    arg_sp64 = M2C_FIELD(temp_r3, f32 *, 0xA4);
    M2C_FIELD(arg0, f64 *, 0x1D8) = arg_sp58;
    arg_sp70 = M2C_FIELD(temp_r3, f32 *, 0x98);
    M2C_FIELD(arg0, f64 *, 0x1E0) = arg_sp60;
    arg_sp74 = M2C_FIELD(temp_r3, f32 *, 0xA8);
    M2C_FIELD(arg0, f64 *, 0x1E8) = arg_sp68;
    M2C_FIELD(arg0, f64 *, 0x1F0) = arg_sp70;
    arg_sp80 = M2C_FIELD(temp_r31, f32 *, 0x40);
    arg_sp84 = M2C_FIELD(temp_r31, f32 *, 0x44);
    M2C_FIELD(arg0, f64 *, 0x1F8) = arg_sp78;
    M2C_FIELD(arg0, f64 *, 0x200) = arg_sp80;
    M2C_FIELD(arg0, f64 *, 0x208) = arg_sp88;
    goto block_4;
block_3:
    arg_sp40 = M2C_FIELD(&lbl_8020A070, f64 *, 0x30);
    arg_sp48 = M2C_FIELD(&lbl_8020A070, f64 *, 0x38);
    M2C_FIELD(arg0, f64 *, 0x1D0) = (f64) M2C_FIELD(&lbl_8020A070, f64 *, 0);
    M2C_FIELD(arg0, f64 *, 0x1D8) = (f64) M2C_FIELD(&lbl_8020A070, f64 *, 8);
    M2C_FIELD(arg0, f64 *, 0x1E0) = (f64) M2C_FIELD(&lbl_8020A070, f64 *, 0x10);
    M2C_FIELD(arg0, f64 *, 0x1E8) = (f64) M2C_FIELD(&lbl_8020A070, f64 *, 0x18);
    M2C_FIELD(arg0, f64 *, 0x1F0) = (f64) M2C_FIELD(&lbl_8020A070, f64 *, 0x20);
    arg_sp48 = M2C_FIELD(temp_r31, f32 *, 0x48);
    arg_sp40 = M2C_FIELD(temp_r31, f32 *, 0x40);
    arg_sp44 = M2C_FIELD(temp_r31, f32 *, 0x44);
    M2C_FIELD(arg0, f64 *, 0x1F8) = (f64) M2C_FIELD(&lbl_8020A070, f64 *, 0x28);
    arg_sp10 = M2C_FIELD(&lbl_8020A070, f64 *, 0);
    M2C_FIELD(arg0, f64 *, 0x200) = arg_sp40;
    arg_sp18 = M2C_FIELD(&lbl_8020A070, f64 *, 8);
    arg_sp20 = M2C_FIELD(&lbl_8020A070, f64 *, 0x10);
    arg_sp28 = M2C_FIELD(&lbl_8020A070, f64 *, 0x18);
    arg_sp30 = M2C_FIELD(&lbl_8020A070, f64 *, 0x20);
    arg_sp38 = M2C_FIELD(&lbl_8020A070, f64 *, 0x28);
    M2C_FIELD(arg0, f64 *, 0x208) = arg_sp48;
block_4:
    fn_8015D214(arg0 + 0x1D0);
    temp_ret = fn_8015D484(M2C_FIELD(temp_r31, u32 *, 0x54), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    var_r3 = temp_ret;
    var_r4 = (u32) (u64) temp_ret;
    if (!(M2C_FIELD(arg0, s16 *, 0x16E) & 1)) {
        goto block_6;
    }
    temp_ret_2 = fn_8015D2A4(0x4000U, var_r4, ((s32)0), var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_f1 = (*( f32 *)(void *)&(temp_ret_2));
    var_r3 = temp_ret_2;
    var_r4 = (u32) (u64) temp_ret_2;
block_6:
    if (!(M2C_FIELD(arg0, s16 *, 0x16E) & 2)) {
        goto block_8;
    }
    temp_ret_3 = fn_8015D484(0x4000U, var_r4, ((s32)0), var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_f1 = (*( f32 *)(void *)&(temp_ret_3));
    var_r3 = temp_ret_3;
    var_r4 = (u32) (u64) temp_ret_3;
block_8:
    if (!(M2C_FIELD(arg0, s16 *, 0x16E) & 4)) {
        goto block_10;
    }
    temp_ret_4 = fn_8015D660(0x4000U, var_r4, ((s32)0), var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_f1 = (*( f32 *)(void *)&(temp_ret_4));
    var_r3 = temp_ret_4;
    var_r4 = (u32) (u64) temp_ret_4;
block_10:
    if (!(M2C_FIELD(arg0, s16 *, 0x16E) & 8)) {
        goto block_12;
    }
    temp_ret_5 = fn_8015D2A4(0xC000U, var_r4, ((s32)0), var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r3 = temp_ret_5;
    var_r4 = (u32) (u64) temp_ret_5;
block_12:
    fn_8015D8DC((s32) var_r3, (s32) var_r4, ((s32)0));
    fn_8015D25C( (void *)(M2C_UNK)(temp_r31) );
    if (!(M2C_FIELD(arg0, u16 *, 6) & 2)) {
        goto block_14;
    }
    fn_80025C58(arg0, ((s32)0));
block_14:
    return;
}

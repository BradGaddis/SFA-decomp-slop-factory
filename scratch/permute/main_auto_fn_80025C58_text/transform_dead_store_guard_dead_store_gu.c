#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A65A0;
extern f32 lbl_80385AF8;
extern const f32 lbl_80387088;

u32 fn_80025C58(u32 arg0, u32 arg1) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))

    s16 var_ctr;
    s32 var_r7;
    s32 var_r31;
    s32 var_r4;
    s32 temp_r30;
    u32 *var_r29;

    var_r31 = 0;
    if ((u32) ((arg0 & 0xFF000000) + 0x80000000) == 0U) {
        goto block_2;
    }
    return -1U;
block_2:
    if (M2C_FIELD(arg0, u8 *, 5) & 2) {
        goto block_4;
    }
    return -1U;
block_4:
    temp_r30 = M2C_FIELD(arg0, s32 *, 0xC0);
    if ((u32) ((temp_r30 & 0xFF000000) + 0x80000000) == 0U) {
        goto block_6;
    }
    return -1U;
block_6:
    var_r29 = NULL;
    var_r4 = M2C_FIELD(arg0, u16 *, 0xCA) - 1;
    if ((var_r4 < 0) != 0) {
        goto block_11;
    }
    if (var_r4 >= (s16) M2C_FIELD(&lbl_802A65A0, s16 *, 8)) {
        goto block_11;
    }
    var_r29 = (unsigned int *) (M2C_FIELD(&lbl_802A65A0, s32 *, 0) + (var_r4 * 0xA0));
    if (arg0 != (u32) M2C_FIELD(var_r29, u32 *, 0)) {
        goto block_10;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0) == (u32) M2C_FIELD(var_r29, u32 *, 4)) {
        goto block_11;
    }
block_10:
    var_r29 = NULL;
block_11:
    if (var_r29 != NULL) {
        goto block_22;
    }
    var_r4 = (s32) M2C_FIELD(&lbl_802A65A0, s16 *, 0xA);
    if ((var_r4 >= 0) != 0) {
        goto block_14;
    }
    var_r4 = 0;
block_14:
    var_r7 = 0;
    var_ctr = M2C_FIELD(&lbl_802A65A0, s16 *, 8);
    if ((s16) M2C_FIELD(&lbl_802A65A0, s16 *, 8) <= 0) {
        goto block_19;
    }
loop_15:
    if (var_r4 < (s16) M2C_FIELD(&lbl_802A65A0, s16 *, 8)) {
        goto block_17;
    }
    var_r4 = 0;
block_17:
    var_r29 = (unsigned int *) (M2C_FIELD(&lbl_802A65A0, s32 *, 0) + (var_r4 * 0xA0));
    if ((u32) *var_r29 == 0U) {
        goto block_19;
    }
    var_r4 += 1;
    var_r7 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_15;
    }
block_19:
    if (var_r7 < M2C_FIELD(&lbl_802A65A0, s16 *, 8)) {
        goto block_21;
    }
    return -1U;
block_21:
    M2C_FIELD(var_r29, u32 *, 0) = arg0;
    M2C_FIELD(var_r29, u32 *, 4) = (u32) M2C_FIELD(arg0, u32 *, 0);
    M2C_FIELD(&lbl_802A65A0, s16 *, 0xA) = (s16) (var_r4 + 1);
    goto block_23;
block_22:
    var_r31 = 1;
    arg_sp10 = M2C_FIELD(var_r29, f32 *, 0x40);
    arg_sp14 = M2C_FIELD(var_r29, f32 *, 0x44);
    arg_sp18 = M2C_FIELD(var_r29, f32 *, 0x48);
block_23:
    M2C_FIELD(arg0, u16 *, 0xCA) = (u16) (var_r4 + 1);
    if ((s16) M2C_FIELD(&lbl_802A65A0, s16 *, 0xC) >= var_r4) {
        goto block_25;
    }
    M2C_FIELD(&lbl_802A65A0, s16 *, 0xC) = (s16) var_r4;
block_25:
    *(M2C_FIELD(&lbl_802A65A0, u8 ***, 4) + var_r4) = (unsigned char *) (1);
    fn_8015D214(arg0 + 0x40);
    fn_80020318((void *) temp_r30);
    fn_8015D25C(var_r29 + 0x10);
    fn_8015DE64(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8015D25C(var_r29 + 0x50);
    if (var_r31 == 0) {
        goto block_27;
    }
    fn_8015E8A8(&arg_sp10, var_r29 + 0x40, &arg_sp10);
    M2C_FIELD(var_r29, f32 *, 0x90) = (f32) (arg_sp10 * lbl_80385AF8);
    if (M2C_FIELD(var_r29, f32 *, 0x90)) M2C_FIELD(var_r29, f32 *, 0x94) = (f32) (arg_sp14 * lbl_80385AF8);
    M2C_FIELD(var_r29, f32 *, 0x98) = (f32) (arg_sp18 * lbl_80385AF8);
    goto block_28;
block_27:
    M2C_FIELD(var_r29, f32 *, 0x90) = (f32) lbl_80387088;
    M2C_FIELD(var_r29, f32 *, 0x94) = (f32) lbl_80387088;
    M2C_FIELD(var_r29, f32 *, 0x98) = (f32) lbl_80387088;
block_28:
    return 0U;
}

#include "types.h"

extern f32 fn_80020650();               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A65A0;
extern const f32 lbl_80387088;
extern const f32 lbl_8038708C;
extern f32 lbl_80387098;
extern f32 lbl_803870A0;

u32 fn_800259EC(u32 arg0, u32 arg1, f32 farg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    s16 temp_r25;
    s32 temp_r3;
    s32 var_r27;
    u16 temp_r31;
    u16 temp_r3_2;
    u32 var_r3;
    u8 temp_r0;
    u8 temp_r4;
    u8 var_r26;
    void **var_r28;
    void **var_r29;
    u8 *temp_r30;
    u8 *temp_r8;

    var_r28 = NULL;
    M2C_FIELD(arg1, void **, 0) = NULL;
    M2C_FIELD(arg1, f32 *, 4) = (f32) lbl_80387088;
    temp_r25 = M2C_FIELD(&lbl_802A65A0, s16 *, 8);
    var_r29 = M2C_FIELD(&lbl_802A65A0, void ***, 0);
    if (!(fn_80020650(arg0 + 4, arg0 + 0x10, &lbl_802A65A0) < lbl_8038708C)) {
        goto block_2;
    }
    return 0U;
block_2:
    fn_8015CD34();
    temp_r4 = M2C_FIELD(arg0, u8 *, 0x2A);
    temp_r3 = temp_r4 - 4;
    var_r26 = 0;
    arg_sp10 = lbl_80387098;
    var_r27 = 0;
    temp_r31 = (u16) ((1 << temp_r4) & ((temp_r3 - temp_r3) - !M2C_CARRY)) | 0x2000;
    goto loop_17;
block_3:
    temp_r30 = M2C_FIELD(var_r29, void **, 0);
    if (temp_r30 == NULL) {
        goto block_16;
    }
    if ((u32) M2C_FIELD(temp_r30, u32 *, 0) != (u32) M2C_FIELD(var_r29, u32 *, 4)) {
        goto block_16;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0) == (u32) temp_r30) {
        goto block_16;
    }
    temp_r3_2 = M2C_FIELD(temp_r30, u16 *, 0xC8);
    if (temp_r31 & temp_r3_2) {
        goto block_16;
    }
    if (!(M2C_FIELD(arg0, s32 *, 0x24) & temp_r3_2)) {
        goto block_16;
    }
    temp_r8 = M2C_FIELD(temp_r30, void **, 0xC0);
    var_r3 = 0;
    temp_r0 = M2C_FIELD(temp_r8, u8 *, 0x1C);
    if ((s32) temp_r0 == 2) {
        goto block_13;
    }
    if ((s32) temp_r0 >= 2) {
        goto block_14;
    }
    if ((s32) temp_r0 >= 1) {
        goto block_12;
    }
    goto block_14;
block_12:
    var_r3 = fn_80023914((u32) &arg_sp10, (u32) &arg_sp30, (u32) &arg_sp20, arg0 + 4, (u32) (var_r29 + 0x10), (u32) temp_r8, (u32) (var_r29 + 0x50), 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    goto block_14;
block_13:
    var_r3 = fn_80023E60((u32) &arg_sp10, (u32) &arg_sp30, (u32) &arg_sp20, arg0 + 4, (u32) (var_r29 + 0x10), (u32) temp_r8, (u32) (var_r29 + 0x50), 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
block_14:
    if ((s32) var_r3 == 0) {
        goto block_16;
    }
    var_r28 = var_r29;
    M2C_FIELD(arg1, void **, 0) = (void *) M2C_FIELD(var_r29, void **, 0);
    var_r26 = M2C_FIELD(temp_r30, u8 *, 0xCC);
block_16:
    var_r27 += 1;
    var_r29 += 0xA0;
loop_17:
    if (var_r27 < temp_r25) {
        goto block_3;
    }
    fn_8015CD98();
    ((s32)0);
    if (arg_sp10 != lbl_803870A0) {
        goto block_20;
    }
    M2C_FIELD(arg1, void **, 0) = (void *) *var_r28;
    M2C_FIELD(arg1, f32 *, 8) = arg_sp30;
    M2C_FIELD(arg1, f32 *, 0xC) = arg_sp34;
    M2C_FIELD(arg1, f32 *, 0x10) = arg_sp38;
    M2C_FIELD(arg1, f32 *, 0x14) = arg_sp20;
    M2C_FIELD(arg1, f32 *, 0x18) = arg_sp24;
    M2C_FIELD(arg1, f32 *, 0x1C) = arg_sp28;
    M2C_FIELD(arg1, f32 *, 4) = arg_sp10;
    M2C_FIELD(arg1, u8 *, 0x20) = var_r26;
    return (u32) *var_r28;
block_20:
    return 0U;
}

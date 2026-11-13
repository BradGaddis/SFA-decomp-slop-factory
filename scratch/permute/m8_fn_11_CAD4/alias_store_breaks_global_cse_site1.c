#include "types.h"

M2C_UNK fn_11_3B2EC(void *, s32, void *, void *);   /* extern */
M2C_UNK fn_11_415E8(void *, void *, f32 *, f32, f32); /* extern */
M2C_UNK fn_11_C7F8(s32, s32 *, s32, M2C_UNK *, f32); /* extern */
M2C_UNK fn_800D1834(u32 **, s32 *, M2C_UNK, u32 *); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_9A8;
__declspec(section ".data") extern const f32 lbl_11_rodata_9B0;
__declspec(section ".data") extern f32 lbl_11_rodata_9B4;
__declspec(section ".data") extern const f32 lbl_11_rodata_9B8;
__declspec(section ".data") extern f32 lbl_11_rodata_9BC;
__declspec(section ".data") extern f32 lbl_11_rodata_9C0;
__declspec(section ".data") extern f32 lbl_11_rodata_9C4;
__declspec(section ".data") extern const f32 lbl_11_rodata_9C8;
__declspec(section ".data") extern f32 lbl_11_rodata_9CC;
__declspec(section ".data") extern f32 lbl_11_rodata_9D0;
extern f32 lbl_80385B08;

extern M2C_UNK arg_sp74;
extern M2C_UNK arg_sp78;
extern M2C_UNK arg_sp64;
extern M2C_UNK arg_sp68;
extern M2C_UNK arg_sp24;
extern M2C_UNK arg_sp34;
extern M2C_UNK arg_sp3C;
extern M2C_UNK arg_sp1C;
void fn_11_CAD4(u8 *arg0, void const *arg_sp0, s32 arg_sp10, s32 arg_sp14, u32 *arg_sp18, s32 arg_sp20, M2C_UNK arg_sp28, u32 *arg_sp30, u32 *arg_sp38, M2C_UNK arg_sp40, M2C_UNK arg_sp50, f32 arg_sp60, f32 arg_sp70, M2C_UNK arg_sp7C, s16 arg_sp80, f32 arg_sp84, f32 arg_sp88, f32 arg_sp8C, f32 arg_sp90, f32 arg_sp94, f32 arg_sp98) {
    f32 temp_f1;
    s32 temp_r0;
    s32 temp_r30;
    u16 var_r4;
    u32 *temp_r3_2;
    u32 *temp_r3_3;
    u32 *temp_r3_4;
    u32 *temp_r6;
    u32 var_r0;
    u8 var_r4_2;
    u8 var_r4_3;
    void *temp_r3;

extern u8 sp[];
    u32 saved_reg_lr;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    M2C_FIELD(sp + (-0xD0 - ((s32) sp & 0xF)), M2C_UNK *, 0) = (int) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    switch (temp_r0) {                              /* irregular */
    case 0:
        arg_sp70 = M2C_FIELD(arg0, f32 *, 0x80);
        arg_sp74 = M2C_FIELD(arg0, f32 *, 0x84);
        arg_sp78 = M2C_FIELD(arg0, f32 *, 0x88);
        fn_80065284((u32) &arg_sp70, (u32) &arg_sp7C, 0U, 0x20U, lbl_11_rodata_9B4);
        M2C_FIELD(arg0, s32 *, 0x94) = 0;
        if (arg_sp80 != -1) {
            temp_r3 = arg0 + 0x90;
            arg_sp60 = arg_sp84;
            *((s32 *) &arg_sp64) = arg_sp88;
            *((s32 *) &arg_sp68) = arg_sp8C;
            fn_11_415E8(temp_r3, temp_r3, &arg_sp60, arg_sp88, arg_sp84);
            M2C_FIELD(arg0, f32 *, 0x80) = arg_sp90;
            M2C_FIELD(arg0, f32 *, 0x84) = arg_sp94;
            M2C_FIELD(arg0, f32 *, 0x88) = arg_sp98;
        }
        M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
        break;
    case 1:
        temp_r30 = (s32) (lbl_11_rodata_9B8 * (lbl_11_rodata_9BC * M2C_FIELD(arg0, f32 *, 0x114)));
        var_r4 = 0x10000 - temp_r30;
        M2C_FIELD(arg0, f32 *, 0x104) = (f32) (lbl_11_rodata_9C0 * fn_8015F068(temp_r30));
        M2C_FIELD(arg0, s32 *, 0x10C) = temp_r30;
        M2C_FIELD(arg0, f32 *, 0x108) = (f32) M2C_FIELD(arg0, f32 *, 0x104);
        if ((s32) var_r4 >= 0x8000) {
            var_r4 += 0xFFFF0000;
        }
        M2C_FIELD(arg0, s32 *, 0x110) = (s32) var_r4;
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) (M2C_FIELD(arg0, f32 *, 0x114) + lbl_80385B08);
        break;
    }
    fn_801269FC(NULL, &arg_sp50);
    fn_8015E8A8(&arg_sp40, arg0 + 0x80, &arg_sp50);
    if (M2C_BITWISE(f32, fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) < lbl_11_rodata_9C4) {
        temp_r3_2 = M2C_FIELD(arg0, u32 **, 0x130);
        var_r4_2 = 0;
        if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == (u32) M2C_FIELD(arg0, u32 *, 0x134))) {
            var_r4_2 = 1;
        }
        if (var_r4_2 == 0) {
            arg_sp20 = M2C_FIELD(&lbl_11_rodata_9A8, s32 *, 0);
            arg_sp24 = M2C_FIELD(&lbl_11_rodata_9A8, u16 *, 4);
            M2C_FIELD(arg0, f32 *, 0x120) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
            M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
            M2C_FIELD(arg0, f32 *, 0x128) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x124);
            M2C_FIELD(arg0, f32 *, 0x124) = (f32) (temp_f1 + lbl_11_rodata_9C8);
            fn_11_C7F8(M2C_FIELD(arg0, s32 *, 0x12C), &arg_sp10, M2C_FIELD(&lbl_11_rodata_9A8, s32 *, 0), &lbl_11_rodata_9A8, temp_f1);
            fn_800D335C((u32) &arg_sp28, (u32) (arg0 + 0x130), (u32) arg0, 0xD4U, (u32) (arg0 + 0x120), (u32) &arg_sp20, 2U, 1U, lbl_11_rodata_9CC);
            *((s32 *) &arg_sp14) = arg_sp10;
            temp_r6 = M2C_FIELD(arg0, u32 **, 0x130);
            arg_sp30 = temp_r6;
            arg_sp34 = M2C_FIELD(arg0, u32 *, 0x134);
            fn_800D1834(&arg_sp30, &arg_sp14, 2, temp_r6);
            arg_sp38 = M2C_FIELD(arg0, u32 **, 0x130);
            arg_sp3C = M2C_FIELD(arg0, u32 *, 0x134);
            fn_800D255C(lbl_11_rodata_9D0, lbl_11_rodata_9B0, lbl_11_rodata_9D0, M2C_ERROR(/* Read from unset register $f4 */));
        }
    } else {
        temp_r3_3 = M2C_FIELD(arg0, u32 **, 0x130);
        var_r4_3 = 0;
        if ((temp_r3_3 != NULL) && ((u32) *temp_r3_3 == (u32) M2C_FIELD(arg0, u32 *, 0x134))) {
            var_r4_3 = 1;
        }
        if (var_r4_3 != 0) {
            arg_sp18 = M2C_FIELD(arg0, u32 **, 0x130);
            arg_sp1C = M2C_FIELD(arg0, u32 *, 0x134);
            fn_800D32DC(&arg_sp18, 0, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            M2C_FIELD(arg0, u32 **, 0x130) = NULL;
            temp_r3_4 = M2C_FIELD(arg0, u32 **, 0x130);
            if (temp_r3_4 != NULL) {
                var_r0 = *temp_r3_4;
            } else {
                var_r0 = -1U;
            }
            M2C_FIELD(arg0, u32 *, 0x134) = var_r0;
        }
    }
    fn_11_3B2EC(arg0, M2C_FIELD(arg0, s32 *, 0x100), arg0 + 0x138, arg0 + 0x140);
}

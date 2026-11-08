#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80227B58;
__declspec(section ".data") extern M2C_UNK lbl_802A2B50;
extern const f32 lbl_803879E4;
extern const f32 lbl_803879F0;

u32 fn_80055230(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0) {
    f32 var_f1;
    s16 temp_r3_2;
    s32 temp_r3;
    u32 var_r29;
    void *temp_r31;

    var_r29 = 0;
    if (*(s16 *)((u8 *)&lbl_80227B58 + (arg2 * 2)) >= 0) {
        temp_r3 = fn_80108DA4((s32) arg3);
        if (temp_r3 > 0) {
            var_r29 = fn_800554C8(arg0, 3U, arg1, arg2);
            if (var_r29 != 0) {
                temp_r31 = M2C_FIELD(var_r29, void **, 0x338);
                if (lbl_803879E4 == farg0) {
                    var_f1 = (f32) fn_8010E570((s32) arg3);
                } else {
                    var_f1 = farg0;
                }
                M2C_FIELD(var_r29, f32 *, 0x110) = (f32) (lbl_803879F0 * var_f1);
                if (arg4 != 0) {
                    M2C_FIELD(temp_r31, f32 *, 0x50) = (f32) M2C_FIELD(arg4, f32 *, 0);
                    M2C_FIELD(temp_r31, f32 *, 0x54) = (f32) M2C_FIELD(arg4, f32 *, 4);
                    M2C_FIELD(temp_r31, f32 *, 0x58) = (f32) M2C_FIELD(arg4, f32 *, 8);
                } else {
                    M2C_FIELD(temp_r31, f32 *, 0x50) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
                    M2C_FIELD(temp_r31, f32 *, 0x54) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
                    M2C_FIELD(temp_r31, f32 *, 0x58) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
                }
                if (arg5 != 0) {
                    M2C_FIELD(temp_r31, u32 *, 0x60) = M2C_FIELD(arg5, u32 *, 0);
                    M2C_FIELD(temp_r31, u32 *, 0x64) = M2C_FIELD(arg5, u32 *, 4);
                    M2C_FIELD(temp_r31, u32 *, 0x68) = M2C_FIELD(arg5, u32 *, 8);
                } else {
                    M2C_FIELD(temp_r31, u32 *, 0x60) = M2C_FIELD(&lbl_802A2B50, u32 *, 0);
                    M2C_FIELD(temp_r31, u32 *, 0x64) = M2C_FIELD(&lbl_802A2B50, u32 *, 4);
                    M2C_FIELD(temp_r31, u32 *, 0x68) = M2C_FIELD(&lbl_802A2B50, u32 *, 8);
                }
                M2C_FIELD(temp_r31, u32 *, 0x6C) = arg3;
                M2C_FIELD(temp_r31, s32 *, 0x70) = temp_r3;
                M2C_FIELD(temp_r31, s32 *, 0x74) = 0;
                M2C_FIELD(temp_r31, void **, 0x7C) = (void *)(fn_80108CD8((s32) arg3, 0));
                M2C_FIELD(temp_r31, s8 *, 0x80) = 0;
                M2C_FIELD(temp_r31, s16 *, 0x82) = 0;
                M2C_FIELD(temp_r31, f32 *, 0x84) = (f32) lbl_803879E4;
                M2C_FIELD(temp_r31, s8 *, 0xC0) = 0;
                M2C_FIELD(temp_r31, s8 *, 0xC1) = 0;
                M2C_FIELD(temp_r31, f32 *, 0xBC) = (f32) lbl_803879E4;
                M2C_FIELD(temp_r31, s32 *, 0xB0) = 0;
                M2C_FIELD(temp_r31, s32 *, 0xB4) = fn_8010E650((s32) arg3);
                M2C_FIELD(temp_r31, u8 **, 0xB8) = (unsigned char *)(fn_8010E5D8((s32) arg3));
                temp_r3_2 = fn_8010E508((s32) arg3);
                M2C_FIELD(var_r29, s16 *, 0x26E) = temp_r3_2;
                M2C_FIELD(var_r29, s16 *, 0x268) = temp_r3_2;
                fn_80110540(var_r29, arg1, (u32) (arg2 & 0xFF), arg3, arg4, arg5, var_r29 + 0x268, arg6, var_f1);
            }
        }
    }
    return var_r29;
}

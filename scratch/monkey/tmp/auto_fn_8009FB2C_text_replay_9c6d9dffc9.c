#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80235580;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
extern s32 lbl_80385FD8;
extern const M2C_UNK lbl_80388A88;
extern const M2C_UNK lbl_80388A90;
extern const M2C_UNK lbl_80388A98;
extern f32 lbl_80388AA0;
extern f32 lbl_80388AA4;
extern const f32 lbl_80388AA8;
extern const f32 lbl_80388AAC;
extern const f32 lbl_80388AB0;
extern const f32 lbl_80388AB4;
extern f32 lbl_80388AB8;

void fn_8009FB2C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    u16 s0;
    u8 sp9;
    u8 sp8;
    M2C_UNK *var_r4;
    s32 temp_r29;
    s32 temp_r31;
    s32 var_r31;
    s8 var_r29;
    u32 temp_ret;
    void *temp_r3;

    var_r4 = NULL;
    if (((s32) arg0 != 0) && ((s32) arg0 != 1)) {
        switch (arg0) {
        case -1:
        case 0:
        case 1:
        case 2:
        case 3:
        case 7:
        case 8:
        case 9:
        case 10:
            break;
        case 4:
        case 6:
            var_r4 = (int *)(&lbl_80388A88);
            break;
        case 5:
            var_r4 = (int *)(&lbl_80388A90);
            break;
        case 11:
            var_r4 = (int *)(&lbl_80388A98);
            break;
        }
        if (var_r4 != NULL) {
            temp_r3 = (void *)(fn_800A8E98((u32) &lbl_80235580, (u32) var_r4, (u32) ((1 - M2C_FIELD(&lbl_802A2D0C, u8 *, 6)) | (M2C_FIELD(&lbl_802A2D0C, u8 *, 6) - 1)) >> 0x1FU));
            temp_r31 = fn_800A9068(temp_r3);
            fn_801775E4();
            fn_801803D0(0x2000U, lbl_80388AA0, lbl_80388AA4, lbl_80388AA8);
            fn_8017703C(lbl_80388AAC, lbl_80388AAC, lbl_80388AB0, lbl_80388AB4, lbl_80388AAC, lbl_80388AB8);
            temp_r29 = fn_800A16AC();
            fn_800A16B4(1);
            fn_800A0EEC(0x14U, 0x82U, 0x258U, (temp_r31 * 0x18) + 0x3C, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), lbl_80388AAC, lbl_80388AAC, lbl_80388AAC, lbl_80388AB8, M2C_ERROR(/* Read from unset register $f5 */));
            fn_800A16B4(temp_r29);
            fn_800A8D68(&sp9, &sp8);
            if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
                var_r29 = 0x18;
                fn_800A8D94(0, 0);
                var_r31 = fn_800A6EBC();
                fn_800A6ECC(1);
                fn_800A8DF0(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */));
            } else {
                var_r29 = 0x24;
                fn_800A8D94(0, 0);
                var_r31 = fn_800A8D4C();
                fn_800A8D5C((void *)1);
            }
            fn_800A8DA8((s32) var_r29);
            fn_800A90E0(lbl_80385FD8);
            fn_8017BC00();
            fn_800A8E04(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            fn_800A7134(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
            temp_ret = fn_800A7D78(0x230U, (u32) temp_r3, 3U, M2C_BITWISE(f32, fn_800A8E6C(0x28, 0xA0)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
            fn_800A8DF0(temp_ret, (s32) (u32) (u64) temp_ret);
            if ((s32) M2C_FIELD(&lbl_802A2D0C, u8 *, 6) != 1) {
                fn_800A6ECC(var_r31);
            } else {
                fn_800A8D5C((void *) var_r31);
            }
            fn_800A8D94((s32) sp9, (s32) sp8);
            fn_80177604();
        }
    }
}

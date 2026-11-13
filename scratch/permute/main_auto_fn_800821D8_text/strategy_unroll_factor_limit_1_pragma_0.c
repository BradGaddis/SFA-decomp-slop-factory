#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_80011C68(s32, void *);                   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
__declspec(section ".data") extern M2C_UNK lbl_8022C364;
__declspec(section ".data") extern M2C_UNK lbl_802C0310;
extern f32 lbl_80385B00;
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;
extern const f32 lbl_803882FC;
extern const f32 lbl_8038833C;
extern f32 lbl_80388340;
extern const f32 lbl_80388344;
extern const f32 lbl_80388348;

u32 fn_800821D8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f7;
    s16 temp_r29;
    s16 temp_r29_2;
    s16 temp_r30;
    s32 *temp_r3;
    s32 *temp_r4;
    s32 temp_r3_4;
    void *__restrict temp_r3_2;
    void *__restrict temp_r3_3;
    void *__restrict var_r3;

    temp_r3 = M2C_FIELD(arg0, s32 **, 0x100);
    temp_f30 = M2C_FIELD(temp_r3, f32 *, 0x84) - M2C_FIELD(arg0, f32 *, 0x140);
    temp_f31 = M2C_FIELD(temp_r3, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0x13C);
    temp_f29 = M2C_FIELD(temp_r3, f32 *, 0x88) - M2C_FIELD(arg0, f32 *, 0x144);
    if (M2C_FIELD(&lbl_802C0310, f32 *, 8) > lbl_80388340) {
        temp_r3_2 = M2C_FIELD(arg0, void **, 0x32C);
        temp_r30 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
        if ((temp_r30 != 1) && ((s16) M2C_FIELD(temp_r3_2, s16 *, 6) != 6)) {
            fn_80094B80((u32) temp_r3_2, 6U, arg2, arg3, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
            if (temp_r30 == 0) {
                fn_80094B80(arg0 + 0x330, 6U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
            }
        }
    } else {
        temp_r3_3 = M2C_FIELD(arg0, void **, 0x32C);
        temp_r29 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
        if ((temp_r29 != 1) && ((s16) M2C_FIELD(temp_r3_3, s16 *, 6) != 5)) {
            fn_80094B80((u32) temp_r3_3, 5U, arg2, arg3, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
            if (temp_r29 == 0) {
                fn_80094B80(arg0 + 0x330, 5U, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), __fres(lbl_8038833C));
            }
        }
    }
    fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0xD4U, 0U, (u32) *((u8 *)&lbl_8022C364 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 2)), arg0, lbl_803882D0, lbl_803882D4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    temp_f7 = lbl_80385B00 / lbl_80388344;
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) (temp_f31 * temp_f7);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) (temp_f29 * temp_f7);
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((temp_f30 * temp_f7) - (lbl_803882FC * (((lbl_803882D0 / temp_f7) - lbl_803882D0) * (lbl_80388348 * lbl_80385B00 * lbl_80385B00))));
    M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_80388344;
    M2C_FIELD(arg0, s8 *, 0x216) = 1;
    temp_r4 = M2C_FIELD(arg0, s32 **, 0x100);
    M2C_FIELD(arg0, s32 **, 0x2D4) = temp_r4;
    if ((temp_r4 != NULL) && (temp_r3_4 = *M2C_FIELD(arg0, s32 **, 0x2D4), (((u32) (temp_r3_4 + 0x10000) == -1U) == 0))) {
        M2C_FIELD(arg0, s32 *, 0x2D8) = temp_r3_4;
        fn_80011C68(arg0 + 0x2DC, temp_r4 + 0x40);
        M2C_FIELD(arg0, f32 *, 0x318) = (f32) lbl_803882D4;
        M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_803882D4;
        M2C_FIELD(arg0, f32 *, 0x320) = (f32) lbl_803882D4;
        M2C_FIELD(arg0, s16 *, 0x324) = 0;
        M2C_FIELD(arg0, s16 *, 0x326) = 0;
        M2C_FIELD(arg0, s16 *, 0x328) = 0;
        M2C_FIELD(arg0, s8 *, 0x3A4) = 2;
    } else {
        M2C_FIELD(arg0, s32 **, 0x2D4) = NULL;
        M2C_FIELD(arg0, s8 *, 0x3A4) = 0;
        M2C_FIELD(arg0, f32 *, 0x148) = (f32) (M2C_FIELD(arg0, f32 *, 0x148) + M2C_FIELD(arg0, f32 *, 0x318));
        M2C_FIELD(arg0, f32 *, 0x14C) = (f32) (M2C_FIELD(arg0, f32 *, 0x14C) + M2C_FIELD(arg0, f32 *, 0x31C));
        M2C_FIELD(arg0, f32 *, 0x150) = (f32) (M2C_FIELD(arg0, f32 *, 0x150) + M2C_FIELD(arg0, f32 *, 0x320));
    }
    M2C_FIELD(arg0, u8 *, 0x1FE) = 0xFU;
    var_r3 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r29_2 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if ((temp_r29_2 != 1) && ((s16) M2C_FIELD(var_r3, s16 *, 6) != 0xE)) {
        var_r3 = (void *)(fn_80094D18((u32) var_r3, 0xEU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */)));
        if (temp_r29_2 == 0) {
            var_r3 = (void *)(fn_80094D18(arg0 + 0x330, 0xEU, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */)));
        }
    }
    M2C_FIELD(arg0, s8 *, 0x215) = 1;
    return (u32) var_r3;
}

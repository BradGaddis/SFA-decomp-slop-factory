#include "types.h"

extern M2C_UNK fn_80011C68();                   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
__declspec(section ".data") extern M2C_UNK lbl_8022C364;
__declspec(section ".data") extern M2C_UNK lbl_802C0310;
extern f32 lbl_80385B00;
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;
extern const f32 lbl_803882FC;
extern const f32 lbl_80388340;
extern f32 lbl_80388344;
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
    void *temp_r3_2;
    void *temp_r3_3;
    void *var_r3;

    temp_r3 = M2C_FIELD(arg0, s32 **, 0x100);
    temp_f30 = M2C_FIELD(temp_r3, f32 *, 0x84) - M2C_FIELD(arg0, f32 *, 0x140);
    temp_f31 = M2C_FIELD(temp_r3, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0x13C);
    temp_f29 = M2C_FIELD(temp_r3, f32 *, 0x88) - M2C_FIELD(arg0, f32 *, 0x144);
    if (!(M2C_FIELD(&lbl_802C0310, f32 *, 8) > lbl_80388340)) {
        goto block_5;
    }
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r30 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r30 == 1) {
        goto block_9;
    }
    if ((s16) M2C_FIELD(temp_r3_2, s16 *, 6) == 6) {
        goto block_9;
    }
    fn_80094B80((s32) temp_r3_2, 6, (s32) arg2, (s32) arg3);
    if (temp_r30 != 0) {
        goto block_9;
    }
    fn_80094B80(arg0 + 0x330, 6);
    goto block_9;
block_5:
    temp_r3_3 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r29 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r29 == 1) {
        goto block_9;
    }
    if ((s16) M2C_FIELD(temp_r3_3, s16 *, 6) == 5) {
        goto block_9;
    }
    fn_80094B80((s32) temp_r3_3, 5, (s32) arg2, (s32) arg3);
    if (temp_r29 != 0) {
        goto block_9;
    }
    fn_80094B80(arg0 + 0x330, 5);
block_9:
    fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0xD4U, 0U, (u32) *((u8 *)&lbl_8022C364 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 2)), arg0, lbl_803882D0, lbl_803882D4);
    temp_f7 = lbl_80385B00 / lbl_80388344;
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) (temp_f31 * temp_f7);
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) (temp_f29 * temp_f7);
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((temp_f30 * temp_f7) - (lbl_803882FC * (((lbl_803882D0 / temp_f7) - lbl_803882D0) * (lbl_80388348 * lbl_80385B00 * lbl_80385B00))));
    M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_80388344;
    M2C_FIELD(arg0, s8 *, 0x216) = 1;
    temp_r4 = M2C_FIELD(arg0, s32 **, 0x100);
    M2C_FIELD(arg0, s32 **, 0x2D4) = temp_r4;
    if (temp_r4 == NULL) {
        goto block_12;
    }
    temp_r3_4 = *M2C_FIELD(arg0, s32 **, 0x2D4);
    if ((u32) (temp_r3_4 + 0x10000) == 0xFFFF) {
        goto block_12;
    }
    M2C_FIELD(arg0, s32 *, 0x2D8) = temp_r3_4;
    fn_80011C68(arg0 + 0x2DC, temp_r4 + 0x40);
    M2C_FIELD(arg0, f32 *, 0x318) = (f32) lbl_803882D4;
    M2C_FIELD(arg0, f32 *, 0x31C) = (f32) lbl_803882D4;
    M2C_FIELD(arg0, f32 *, 0x320) = (f32) lbl_803882D4;
    M2C_FIELD(arg0, s16 *, 0x324) = 0;
    M2C_FIELD(arg0, s16 *, 0x326) = 0;
    M2C_FIELD(arg0, s16 *, 0x328) = 0;
    M2C_FIELD(arg0, s8 *, 0x3A4) = 2;
    goto block_13;
block_12:
    M2C_FIELD(arg0, s32 **, 0x2D4) = NULL;
    M2C_FIELD(arg0, s8 *, 0x3A4) = 0;
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) (M2C_FIELD(arg0, f32 *, 0x148) + M2C_FIELD(arg0, f32 *, 0x318));
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) (M2C_FIELD(arg0, f32 *, 0x14C) + M2C_FIELD(arg0, f32 *, 0x31C));
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) (M2C_FIELD(arg0, f32 *, 0x150) + M2C_FIELD(arg0, f32 *, 0x320));
block_13:
    M2C_FIELD(arg0, u8 *, 0x1FE) = 0xFU;
    var_r3 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r29_2 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r29_2 == 1) {
        goto block_17;
    }
    if ((s16) M2C_FIELD(var_r3, s16 *, 6) == 0xE) {
        goto block_17;
    }
    var_r3 = (void *) (fn_80094D18((s32) var_r3, 0xE));
    if (temp_r29_2 != 0) {
        goto block_17;
    }
    var_r3 = (void *) (fn_80094D18(arg0 + 0x330, 0xE));
block_17:
    M2C_FIELD(arg0, s8 *, 0x215) = 1;
    return (u32) var_r3;
}

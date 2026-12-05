#include "types.h"

f32 fn_8018D25C();
__declspec(section ".data") extern M2C_UNK lbl_80201870;
__declspec(section ".data") extern M2C_UNK lbl_802995E0;
__declspec(section ".data") extern M2C_UNK lbl_8029BC68;
extern u32 lbl_80385198;
extern u32 lbl_80385B74;
extern s32 lbl_80385B78;
extern s32 lbl_80385B7C;
extern u32 lbl_80385C08;
extern s32 lbl_80385C0C;
extern s32 lbl_80385C10;
extern s32 lbl_80385C14;
extern s32 lbl_80385C18;
extern s32 lbl_80385C1C;
extern s32 lbl_80385C28;
extern u32 lbl_80385C2C;
extern s8 lbl_80385C30;

void fn_8001747C(u8 *, ...);
s32 fn_801776B8();
void fn_8018A25C(u32, u32);
u32 strlen(char *);
s16 fn_8018A740();
void fn_8018A688(s32);
u32 fn_8015FFD4(u32);
void fn_8018D930(s32);
void fn_8018E62C(s32, u32, u32, s32);
void fn_8018E670();

s32 fn_8001957C(void) {
    u8 *var_r31;
    s32 *var_r4;
    s32 var_r5;
    u32 temp_strlen;

    var_r31 = (u8 *) &lbl_80201870 + 0x10000;
    if (lbl_80385C30 == 0) {
        lbl_80385C2C = (u32) (var_r31 - 0x7E50);
        lbl_80385C30 = 1;
    }
    lbl_80385C28 = 0;
    fn_8001747C(var_r31 - 0x7E38, fn_801776B8());
    fn_8018A25C(0xB00000U, lbl_80385198);
    temp_strlen = strlen((char *) lbl_80385198);
    fn_8001747C(var_r31 - 0x7E20, fn_801776B8(), temp_strlen);
    switch (fn_8018A740()) {
    case 0:
        fn_8018A688(0);
        M2C_FIELD(&lbl_802995E0, s8 *, 0x1F) = 1;
        break;
    case 5:
    default:
        fn_8018A688(4);
        M2C_FIELD(&lbl_802995E0, s8 *, 0x1F) = 0;
        break;
    }
    fn_8018D25C();
    for (var_r5 = 0; var_r5 < 0x4D; var_r5++) {
        ((s32 *) &lbl_8029BC68)[var_r5] = 0;
    }
    lbl_80385C14 = 0;
    lbl_80385C0C = 0x28000;
    if ((lbl_80385B74 != 0U) && ((lbl_80385B7C - lbl_80385B78) >= 0x28000)) {
        lbl_80385C08 = lbl_80385B74 + lbl_80385B78;
        lbl_80385B78 += 0x28000;
    } else {
        lbl_80385C08 = fn_8015FFD4(0x28000U);
    }
    lbl_80385C10 = 0;
    lbl_80385C1C = 0;
    lbl_80385C18 = 0;
    fn_8001747C(var_r31 - 0x7DFC, lbl_80385C08, lbl_80385C08 + (lbl_80385C0C - 1));
    fn_8018D930(2);
    fn_8018E62C(0, 0x8000U, 0x20000U, 1);
    fn_8018E62C(1, 0x8000U, 0x20000U, 1);
    fn_8018E62C(2, 0x8000U, 0x20000U, 1);
    fn_8018E670();
    return 0;
}

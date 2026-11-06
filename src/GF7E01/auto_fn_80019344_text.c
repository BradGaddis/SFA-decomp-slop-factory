#include "types.h"

__declspec(section ".data") extern u8 lbl_802220B0[];
__declspec(section ".data") extern u32 lbl_8029BC68[];
__declspec(section ".data") extern u8 lbl_8029BD9C[];
extern s32 lbl_80385BF0;
extern s32 lbl_80385C08;
extern s32 lbl_80385C0C;
extern s32 lbl_80385C14;
extern s32 lbl_80385C18;
extern s32 lbl_80385C1C;
extern s32 lbl_80385C28;
extern u8 lbl_80386148;

u32 fn_80019344(u32 arg0) {
extern void fn_80018EEC(void);
extern void fn_8001915C(void);
extern void fn_80018B30(void);
extern void fn_800189E8(void);
    s32 var_r31;
    s32 temp_r30;
    s32 temp_r31;
    s32 temp_r29;
    s32 temp_r26;
    s32 temp_r26_2;
    void *temp_r28;

    if ((s32) lbl_80385C18 >= 0x10) {
        return -1U;
    }
    if (((s32) arg0 < 0) || ((s32) arg0 >= 0x4D)) {
        lbl_80385C28 = 1;
        return -1U;
    }
    if ((s32) lbl_80385C14 >= 0x4D) {
        lbl_80385C28 |= 4;
        return -1U;
    }
    if ((u32) *(u32 *)((u8 *)&lbl_8029BC68 + (arg0 * 4)) != 0U) {
        return -1U;
    }
    temp_r28 = (u8 *)&lbl_8029BD9C + (lbl_80385C18 * 0x1C);
    temp_r30 = fn_80017B74();
    temp_r29 = lbl_80385C0C - lbl_80385C1C;
    if ((s8) lbl_80386148 != 0) {
        fn_800C551C(1);
        var_r31 = (fn_800C54D8() + 0x1F) & 0xFFFFFFE0;
        goto block_15;
    }
    temp_r31 = arg0 * 0xC;
    temp_r26 = (fn_8001A0C8(M2C_FIELD(((u8 *)&lbl_802220B0 + temp_r31), s32 *, 4)) + 0x1F) & 0xFFFFFFE0;
    var_r31 = (fn_8001A0C8(((s32 *)lbl_802220B0)[arg0 * 3]) + 0x1F) & 0xFFFFFFE0;
    if ((((s8) lbl_80386148 == 0) && (temp_r26 <= 0)) || (temp_r26 >= temp_r30)) {
        lbl_80385C28 = 0x40;
        return -1U;
    }
block_15:
    if ((var_r31 <= 0) || (var_r31 >= temp_r29)) {
        lbl_80385C28 = 0x80;
        return -1U;
    }
    if ((s8) lbl_80386148 != 0) {
        M2C_FIELD(temp_r28, s32 *, 0x18) = fn_800C53EC(lbl_80385C08 + lbl_80385C1C, (s32) fn_800189E8);
        M2C_FIELD(temp_r28, s32 *, 0x14) = fn_800C535C(fn_80017B64(), 0x20, (s32) fn_80018B30);
    } else {
        temp_r26_2 = arg0 * 0xC;
        M2C_FIELD(temp_r28, s32 *, 0x14) = fn_8001A884(fn_80017B64(), M2C_FIELD(((u8 *)&lbl_802220B0 + temp_r26_2), s32 *, 4), temp_r30, (s32) fn_8001915C);
        M2C_FIELD(temp_r28, s32 *, 0x18) = fn_8001A884(lbl_80385C08 + lbl_80385C1C, ((s32 *)lbl_802220B0)[arg0 * 3], temp_r29, (s32) fn_80018EEC);
    }
    M2C_FIELD(temp_r28, s32 *, 4) = (s32) lbl_80385BF0;
    M2C_FIELD(temp_r28, s32 *, 8) = (s32) lbl_80385C1C;
    M2C_FIELD(temp_r28, u32 *, 0) = arg0;
    M2C_FIELD(temp_r28, s32 *, 0xC) = var_r31;
    M2C_FIELD(temp_r28, s32 *, 0x10) = var_r31;
    lbl_80385C1C += var_r31;
    lbl_80385C18 += 1;
    return 0U;
}

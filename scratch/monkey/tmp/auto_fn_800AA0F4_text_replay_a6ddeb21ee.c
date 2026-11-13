#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8024923C;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385670;
extern s16 lbl_80385E2E;
extern s32 lbl_80386040;
extern M2C_UNK lbl_80386044;
extern s8 lbl_8038604C;
extern const f32 lbl_80388EA0;
extern const f32 lbl_80388EA4;
extern const f32 lbl_80388EA8;
extern const f32 lbl_80388EB0;

u32 fn_800AA0F4(u32 arg0) {
    s32 temp_r3;
    s32 var_r30;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_r4_5;
    u32 var_r29;
    void *temp_r3_2;

    if ((u32) M2C_FIELD(&lbl_80386044, u32 *, 4) == 0) {
        goto block_2;
    }
    fn_8003CE84((u32) &lbl_802B2900, M2C_FIELD(&lbl_80386044, u32 *, 4));
block_2:
    fn_800C3AF8(M2C_FIELD(arg0, s32 *, 0x50));
    fn_80096ECC();
    if ((s32) M2C_FIELD(arg0, u8 *, 0x8B) == 0xD) {
        goto block_4;
    }
    goto block_5;
block_4:
    lbl_80385E2E = 0x400;
block_5:
    lbl_80385670 = lbl_80388EB0;
    fn_801803D0(0x1555U, lbl_80388EA0, lbl_80388EA4, lbl_80388EA8);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x75) != 0) {
        goto block_7;
    }
    if ((s8) M2C_FIELD(((u8 *)&lbl_8024923C + ((s8) M2C_FIELD(arg0, u8 *, 0x8A) * 0xC)), u8 *, 8) != 0) {
        goto block_8;
    }
block_7:
    fn_8008FD50(5, 0);
block_8:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x76) == 0) {
        goto block_10;
    }
    fn_80196694(0x10100020);
block_10:
    fn_8017B3E8(0xFA);
    fn_80160030(M2C_FIELD(arg0, s32 *, 0x1F4));
    fn_80160030(M2C_FIELD(arg0, s32 *, 0x1F8));
    var_r29 = 0U;
    var_r30 = 0;
    goto loop_12;
block_11:
    fn_800B0424(*(lbl_80386040 + (var_r30 + 0x130)), 0);
    var_r30 += 4;
    var_r29 += 1;
loop_12:
    if (var_r29 < (u32) M2C_FIELD(arg0, u32 *, 0x124)) {
        goto block_11;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x76) == 0) {
        goto block_15;
    }
    fn_8005760C();
    fn_801050A4();
    fn_8003CE84((u32) &lbl_802B2900, M2C_FIELD(arg0, u32 *, 0x44));
    fn_8003CFD0((u32) &lbl_802B2900, M2C_FIELD(arg0, u32 *, 0x44));
block_15:
    temp_r4 = M2C_FIELD(arg0, u32 *, 0x38);
    if (temp_r4 == 0) {
        goto block_17;
    }
    fn_8003CE84((u32) &lbl_802B2900, temp_r4);
    fn_8003CFD0((u32) &lbl_802B2900, M2C_FIELD(arg0, u32 *, 0x38));
block_17:
    temp_r4_2 = M2C_FIELD(arg0, u32 *, 0x48);
    if (temp_r4_2 == 0) {
        goto block_19;
    }
    fn_8003CE84((u32) &lbl_802B2900, temp_r4_2);
    fn_8003CFD0((u32) &lbl_802B2900, M2C_FIELD(arg0, u32 *, 0x48));
block_19:
    temp_r4_3 = M2C_FIELD(arg0, u32 *, 0x3C);
    if (temp_r4_3 == 0) {
        goto block_21;
    }
    fn_8003CE84((u32) &lbl_802B2900, temp_r4_3);
    fn_8003CFD0((u32) &lbl_802B2900, M2C_FIELD(arg0, u32 *, 0x3C));
block_21:
    temp_r4_4 = M2C_FIELD(arg0, u32 *, 0x40);
    if (temp_r4_4 == 0) {
        goto block_23;
    }
    fn_8003CE84((u32) &lbl_802B2900, temp_r4_4);
    fn_8003CFD0((u32) &lbl_802B2900, M2C_FIELD(arg0, u32 *, 0x40));
block_23:
    temp_r4_5 = M2C_FIELD(arg0, u32 *, 0x4C);
    if (temp_r4_5 == 0) {
        goto block_25;
    }
    fn_8003CE84((u32) &lbl_802B2900, temp_r4_5);
    fn_8003CFD0((u32) &lbl_802B2900, M2C_FIELD(arg0, u32 *, 0x4C));
block_25:
    fn_80160030(M2C_FIELD(arg0, s32 *, 0x23C));
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x54);
    if (temp_r3_2 == NULL) {
        goto block_27;
    }
    fn_80078B74(temp_r3_2);
block_27:
    if (fn_80011998() != NULL) {
        goto block_29;
    }
    fn_801748B0(fn_8003E828(M2C_FIELD(arg0, u32 *, 0xC0)));
block_29:
    M2C_FIELD(&lbl_802A2B60, s8 *, 0x1A8) = 0;
    temp_r3 = fn_8001CDD0();
    lbl_8038604C = 0;
    lbl_80386040 = 0;
    return (u32) temp_r3;
}
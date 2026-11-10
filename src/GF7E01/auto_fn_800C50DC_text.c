#include "types.h"

extern void memcpy();
__declspec(section ".data") extern M2C_UNK lbl_8029C640;
__declspec(section ".data") extern M2C_UNK lbl_803358E8;
extern void *lbl_8038614C;

typedef struct Rec {
    s32 unk00;
    u8  pad04[0x34 - 0x04];
    s32 unk34;
    s32 unk38;
    u8  pad3C[0x44 - 0x3C];
    s32 unk44;
    u8  pad48[0x50 - 0x48];
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    u8  pad60[0x68 - 0x60];
    s32 unk68;
    s32 unk6C;
    u8  pad70[0x74 - 0x70];
    s8  unk74;
    u8  pad75[0x78 - 0x75];
    u8 *unk78;
    u8  pad7C[0x80 - 0x7C];
    s8  unk80[0x40];
    u8 *unkC0[0x40];
    s32 unk1C0[0x41];
    s32 unk2C4;
    s32 unk2C8;
} Rec;

u32 fn_800C50DC(u32 arg0, u32 arg1, Rec *arg2) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r6;
    s32 var_r3_2;
    s32 var_r4;
    s32 var_r5;
    s32 var_r5_2;
    u32 var_r3;

    void *temp_r3_3;
    u8 *temp_r31;

    var_r3 = arg0;
    if ((u32) (arg2->unk00 + 0x10000) == 0xFFFF) {
        goto block_29;
    }
    temp_r3 = fn_801953FC(arg2->unk38);
    temp_r31 = (u8 *) &lbl_8029C640 + 0x40;
    *(s32 *) (temp_r31 + (arg2->unk44 * 0x44)) = temp_r3;
    if (temp_r3 != 0) {
        goto block_3;
    }
    if (DVDGetCommandBlockStatus((u8 *) &lbl_803358E8 + (arg2->unk38 * 0x5C)) == 0) {
        goto block_4;
    }
block_3:
    return 0U;
block_4:
    temp_r0 = arg2->unk34;
    if (temp_r0 >= 8) {
        goto block_8;
    }
    if (temp_r0 >= 6) {
        goto block_11;
    }
    if (temp_r0 >= 3) {
        goto block_10;
    }
    goto block_28;
block_8:
    if (temp_r0 >= 0xA) {
        goto block_28;
    }
    goto block_12;
block_10:
    arg2->unk74 = 1;
    goto block_28;
block_11:
    arg2->unk68 = arg2->unk2C4;
    arg2->unk6C = arg2->unk2C8;
    temp_r3_2 = arg2->unk68 - 0x20;
    arg2->unk50 = temp_r3_2;
    arg2->unk54 = temp_r3_2;
    arg2->unk44 = arg2->unk44 + 1;
    arg2->unk34 = 8;
    goto block_28;
block_12:
    temp_r4 = arg2->unk44;
    if (arg2->unk80[temp_r4] == 0) {
        goto block_20;
    }
    temp_r0_2 = arg2->unk50;
    var_r5 = 0x19000;
    if (temp_r0_2 >= 0x19000) {
        goto block_15;
    }
    var_r5 = temp_r0_2;
block_15:
    memcpy(arg2->unkC0[M2C_FIELD(lbl_8038614C, s32 *, 0x44)] + (arg2->unk5C * 0x19000), arg2->unk78, var_r5, lbl_8038614C);
    temp_r4_2 = arg2->unk5C + 1;
    arg2->unk5C = temp_r4_2;
    if (temp_r4_2 < arg2->unk1C0[arg2->unk44]) {
        goto block_17;
    }
    arg2->unk5C = 0;
block_17:
    temp_r0_3 = arg2->unk50;
    var_r3_2 = 0x19000;
    if (temp_r0_3 >= 0x19000) {
        goto block_19;
    }
    var_r3_2 = temp_r0_3;
block_19:
    arg2->unk58 = arg2->unk58 + var_r3_2;
    goto block_23;
block_20:
    temp_r6 = arg2->unk50;
    var_r5_2 = 0x19000;
    if (temp_r6 >= 0x19000) {
        goto block_22;
    }
    var_r5_2 = temp_r6;
block_22:
    memcpy(arg2->unkC0[temp_r4] + (arg2->unk54 - temp_r6), arg2->unk78, var_r5_2);
block_23:
    var_r4 = 0x19000;
    M2C_FIELD(((u8 *)&lbl_8029C640 + (arg2->unk44 * 0x44)), s16 *, 0x38) = 3;
    *(s32 *) (temp_r31 + (arg2->unk44 * 0x44)) = 0;
    temp_r0_4 = arg2->unk50;
    if (temp_r0_4 >= 0x19000) {
        goto block_25;
    }
    var_r4 = temp_r0_4;
block_25:
    temp_r3_3 = (u8 *)&lbl_8029C640 + (arg2->unk44 * 0x44);
    M2C_FIELD(temp_r3_3, s32 *, 0x14) = (s32) (M2C_FIELD(temp_r3_3, s32 *, 0x14) + var_r4);
    temp_r0_5 = arg2->unk50 + 0xFFFE7000;
    arg2->unk50 = temp_r0_5;
    if (temp_r0_5 >= 0) {
        goto block_27;
    }
    arg2->unk50 = 0;
    arg2->unk34 = 0xA;
    goto block_28;
block_27:
    arg2->unk34 = 8;
block_28:
    var_r3 = 0;
block_29:
    return var_r3;
}

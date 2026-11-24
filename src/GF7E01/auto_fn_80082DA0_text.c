#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
__declspec(section ".data") extern M2C_UNK lbl_8022C364;
__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802BD0A0;
__declspec(section ".data") extern M2C_UNK lbl_802C0310;
__declspec(section ".data") extern M2C_UNK lbl_802C031C;
extern s32 lbl_80386170;
extern s32 lbl_80386174;
extern const f32 lbl_803882D0;
extern f32 lbl_803882D4;
extern const f32 lbl_80388324;
extern const f32 lbl_80388334;
extern const f32 lbl_80388338;
extern f64 __fabs(f64);
extern f32 __fres(f32);
extern s32 fn_80094B80(void *, s32, f32);
extern void fn_80094D18(void *, s32);
extern const f32 lbl_8038833C;
extern const f32 lbl_80388340;
extern const f32 lbl_8038834C;
extern const f32 lbl_80388350;
extern const f32 lbl_80388354;
extern f64 lbl_80388358;
extern const f32 lbl_80388308;
extern const f32 lbl_80388360;
extern const f32 lbl_803882FC;
extern f32 lbl_80388364;
extern const f32 lbl_80388368;

typedef struct { f32 x, y, z; } Vec3;

u32 fn_80082DA0(u32 arg0, u32 arg1, u32 arg2) {
    Vec3 sp28;
    s32 sp8[2];
    s32 sp10[2];
    s32 sp18[2];
    s32 sp20[2];
    f32 temp_f1;
    f32 temp_f4;
    f32 temp_f5;
    s32 temp_r28_10;
    s32 temp_r28_11;
    s32 temp_r28_12;
    s32 temp_r28_13;
    s32 temp_r28_14;
    s32 temp_r28_15;
    s32 temp_r28_16;
    s32 temp_r28_17;
    s32 temp_r28_18;
    s32 temp_r28_2;
    s32 temp_r28_3;
    s32 temp_r28_4;
    s32 temp_r28_5;
    s32 temp_r28_6;
    s32 temp_r28_7;
    s32 temp_r28_8;
    s32 temp_r28_9;
    s32 temp_r5_2;
    s32 var_r0;
    s32 var_r29;
    s32 var_r3;
    u32 temp_r3;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 temp_r30_3;
    void *var_330;
    f32 zc;
    f32 t80, t84, t88;
    u8 temp_r3_16;
    u8 temp_r3_3;
    u8 temp_r6;
    u8 *temp_r28;
    void *temp_r3_10;
    void *temp_r3_11;
    void *temp_r3_12;
    void *temp_r3_13;
    void *temp_r3_14;
    void *temp_r3_15;
    void *temp_r3_17;
    void *temp_r3_18;
    void *temp_r3_2;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r3_8;
    void *temp_r5;
    void *temp_r3_9;
    u8 *temp_r7;

    var_r29 = 0;
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0) {
        goto block_2;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1FD) == 0) {
        goto block_25;
    }
block_2:
    temp_r3 = fn_8003ACC4(arg0 + 0x80, lbl_8038833C);
    if (temp_r3 == 0) {
        goto block_17;
    }
    temp_r6 = M2C_FIELD(arg0, u8 *, 0x1FA);
    temp_r28 = (u8 *)&lbl_8029B2F0 + ((s8) temp_r6 * 0xBC);
    temp_r5 = temp_r28 + 0x2C;
    t80 = M2C_FIELD(temp_r3, f32 *, 0x80);
    t84 = M2C_FIELD(temp_r3, f32 *, 0x84);
    t88 = M2C_FIELD(temp_r3, f32 *, 0x88);
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) {
        goto block_8;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 0xA) {
        goto block_6;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) != 6) {
        goto block_8;
    }
block_6:
    if (M2C_FIELD((u8 *) &lbl_802BD0A0 + ((s8) temp_r6 * 2), s16 *, 0) & 0x800) {
        goto block_8;
    }
    var_r0 = 0;
    goto block_14;
block_8:
    sp28.x = t80 - M2C_FIELD(temp_r5, f32 *, 0x24);
    sp28.y = t84 - M2C_FIELD(temp_r5, f32 *, 0x28);
    sp28.z = t88 - M2C_FIELD(temp_r5, f32 *, 0x2C);
    fn_80013160(&sp28, &sp28, temp_r5);
    if (!(sp28.z > lbl_803882D4)) {
        goto block_10;
    }
    var_r0 = 0;
    goto block_14;
block_10:

    temp_f4 = M2C_FIELD(temp_r28, f32 *, 0x98);
    temp_f5 = M2C_FIELD(temp_r28, f32 *, 0x94);
    temp_f1 = -sp28.z;
    if (temp_f4 * __fabs(sp28.x) > ((temp_f1 * temp_f5) + lbl_80388338)) {
        goto block_12;
    }
    if (!(temp_f4 * __fabs(sp28.y) > ((M2C_FIELD(temp_r28, f32 *, 0x20) * (temp_f1 * temp_f5)) + lbl_80388338))) {
        goto block_13;
    }
block_12:
    var_r0 = 0;
    goto block_14;
block_13:
    var_r0 = 1;
block_14:
    if (var_r0 == 0) {
        goto block_16;
    }
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s8 *, 0x14) = 1;
    goto block_18;
block_16:
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s8 *, 0x14) = 0;
    goto block_18;
block_17:
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s8 *, 0x14) = 0;
block_18:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x114) == 0) {
        goto block_26;
    }
    temp_r7 = (u8 *)&lbl_802A2B60 + 0x14;
    if ((s8) *(temp_r7 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)) == 0) {
        goto block_26;
    }
    M2C_FIELD(arg0, u32 *, 0x100) = temp_r3;
    M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_80388354;
    *(temp_r7 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)) = 0;
    M2C_FIELD(arg0, u8 *, 0x1FE) = 0xEU;
    M2C_FIELD(arg0, s8 *, 0x1FF) = 0;
    M2C_FIELD(arg0, s8 *, 0x367) = 1;
    var_330 = (void *) (arg0 + 0x330);
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r28_2 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_2 == 1) {
        goto block_24;
    }
    if ((s16) M2C_FIELD(temp_r3_2, s16 *, 6) == 6) {
        goto block_24;
    }
    fn_80094B80(temp_r3_2, 6, __fres(lbl_8038833C));
    if (temp_r28_2 != 0) {
        goto block_24;
    }
    fn_80094B80(var_330, 6, __fres(lbl_8038833C));
block_24:
    var_r29 = 1;
    goto block_26;
block_25:
    M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) * 0x48)), s8 *, 0x14) = 0;
block_26:
    if (var_r29 != 0) {
        goto block_108;
    }
    temp_r3_3 = M2C_FIELD(arg0, u8 *, 0x1FC);
    if ((s8) temp_r3_3 == 0) {
        goto block_86;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x114) == 0) {
        goto block_36;
    }
    if ((s8) temp_r3_3 == 0) {
        goto block_36;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x119) == 0) {
        goto block_36;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) != 0) {
        goto block_36;
    }
    M2C_FIELD(arg0, u8 *, 0x1FE) = 0xCU;
    M2C_FIELD(arg0, s8 *, 0x1FF) = 7;
    temp_r30 = M2C_FIELD(arg0, s8 *, 0x200);
    var_330 = (void *) (arg0 + 0x330);
    temp_r3_4 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r28_3 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_3 == 1) {
        goto block_108;
    }

    if ((s16) M2C_FIELD(temp_r3_4, s16 *, 6) == (temp_r30 + 0x8E)) {
        goto block_108;
    }
    fn_80094B80(temp_r3_4, (temp_r30 + 0x8E), __fres(lbl_80388338));
    if (temp_r28_3 != 0) {
        goto block_108;
    }
    fn_80094B80(var_330, temp_r30 + 0x8E, __fres(lbl_80388338));
    goto block_108;
block_36:
    if (M2C_FIELD(arg0, s16 *, 0x11E) != 0) {
        goto block_40;
    }
    if (M2C_FIELD(arg0, s16 *, 0x124) != 0) {
        goto block_40;
    }
    if (__fabs(M2C_FIELD(&lbl_802C0310, f32 *, 0)) > lbl_80388358) {
        goto block_40;
    }
    if (!(__fabs(M2C_FIELD(&lbl_802C0310, f32 *, 8)) > lbl_80388358)) {
        goto block_64;
    }
block_40:
    if (!(__fabs(M2C_FIELD(&lbl_802C0310, f32 *, 0)) > __fabs(M2C_FIELD(&lbl_802C0310, f32 *, 8)))) {
        goto block_50;
    }
    if (!(M2C_FIELD(&lbl_802C0310, f32 *, 0) > lbl_803882D4)) {
        goto block_46;
    }
    M2C_FIELD(arg0, u8 *, 0x1FE) = 4U;
    var_330 = (void *) (arg0 + 0x330);
    temp_r3_5 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r28_4 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_4 == 1) {
        goto block_108;
    }
    if ((s16) M2C_FIELD(temp_r3_5, s16 *, 6) == 7) {
        goto block_108;
    }
    fn_80094B80(temp_r3_5, 7, __fres(lbl_8038833C));
    if (temp_r28_4 != 0) {
        goto block_108;
    }
    fn_80094B80(var_330, 7, __fres(lbl_8038833C));
    goto block_108;
block_46:
    M2C_FIELD(arg0, u8 *, 0x1FE) = 4U;
    var_330 = (void *) (arg0 + 0x330);
    temp_r3_6 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r28_5 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_5 == 1) {
        goto block_108;
    }
    if ((s16) M2C_FIELD(temp_r3_6, s16 *, 6) == 8) {
        goto block_108;
    }
    fn_80094B80(temp_r3_6, 8, __fres(lbl_8038833C));
    if (temp_r28_5 != 0) {
        goto block_108;
    }
    fn_80094B80(var_330, 8, __fres(lbl_8038833C));
    goto block_108;
block_50:
    if (!(M2C_FIELD(&lbl_802C0310, f32 *, 8) >= lbl_803882D4)) {
        goto block_60;
    }
    if (!(M2C_FIELD(&lbl_802C0310, f32 *, 8) > lbl_80388340)) {
        goto block_56;
    }
    M2C_FIELD(arg0, u8 *, 0x1FE) = 3U;
    var_330 = (void *) (arg0 + 0x330);
    temp_r3_7 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r28_6 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_6 == 1) {
        goto block_108;
    }
    if ((s16) M2C_FIELD(temp_r3_7, s16 *, 6) == 6) {
        goto block_108;
    }
    fn_80094B80(temp_r3_7, 6, __fres(lbl_8038833C));
    if (temp_r28_6 != 0) {
        goto block_108;
    }
    fn_80094B80(var_330, 6, __fres(lbl_8038833C));
    goto block_108;
block_56:
    M2C_FIELD(arg0, u8 *, 0x1FE) = 4U;
    var_330 = (void *) (arg0 + 0x330);
    temp_r3_8 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r28_7 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_7 == 1) {
        goto block_108;
    }
    if ((s16) M2C_FIELD(temp_r3_8, s16 *, 6) == 5) {
        goto block_108;
    }
    fn_80094B80(temp_r3_8, 5, __fres(lbl_8038833C));
    if (temp_r28_7 != 0) {
        goto block_108;
    }
    fn_80094B80(var_330, 5, __fres(lbl_8038833C));
    goto block_108;
block_60:
    M2C_FIELD(arg0, u8 *, 0x1FE) = 4U;
    var_330 = (void *) (arg0 + 0x330);
    temp_r3_9 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r28_8 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_8 == 1) {
        goto block_108;
    }
    if ((s16) M2C_FIELD(temp_r3_9, s16 *, 6) == 9) {
        goto block_108;
    }
    fn_80094B80(temp_r3_9, 9, __fres(lbl_8038833C));
    if (temp_r28_8 != 0) {
        goto block_108;
    }
    fn_80094B80(var_330, 9, __fres(lbl_8038833C));
    goto block_108;
block_64:
    var_330 = (void *) (arg0 + 0x330);
    temp_r3_10 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r5_2 = M2C_FIELD(temp_r3_10, s16 *, 6);
    if (temp_r5_2 != 0xC) {
        goto block_70;
    }
    temp_r28_9 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_9 == 1) {
        goto block_69;
    }
    if (temp_r5_2 == 0xD) {
        goto block_69;
    }
    fn_80094D18(temp_r3_10, 0xD);
    if (temp_r28_9 != 0) {
        goto block_69;
    }
    fn_80094D18(var_330, 0xD);
block_69:
    M2C_FIELD(arg0, u8 *, 0x1FE) = 1U;
    goto block_108;
block_70:
    if (!(M2C_FIELD(temp_r3_10, f32 *, 0x10) >= lbl_803882D0)) {
        goto block_108;
    }
    if (!(M2C_FIELD(&lbl_802C031C, f32 *, 4) > lbl_8038834C)) {
        goto block_76;
    }
    M2C_FIELD(arg0, u8 *, 0x1FE) = 2U;
    var_330 = (void *) (arg0 + 0x330);
    temp_r3_11 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r28_10 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_10 == 1) {
        goto block_108;
    }
    if ((s16) M2C_FIELD(temp_r3_11, s16 *, 6) == 4) {
        goto block_108;
    }
    fn_80094B80(temp_r3_11, 4, __fres(lbl_8038833C));
    if (temp_r28_10 != 0) {
        goto block_108;
    }
    fn_80094B80(var_330, 4, __fres(lbl_8038833C));
    goto block_108;
block_76:
    if (!(M2C_FIELD(&lbl_802C031C, f32 *, 4) < lbl_80388350)) {
        goto block_81;
    }
    M2C_FIELD(arg0, u8 *, 0x1FE) = 2U;
    var_330 = (void *) (arg0 + 0x330);
    temp_r3_12 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r28_11 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_11 == 1) {
        goto block_108;
    }
    if ((s16) M2C_FIELD(temp_r3_12, s16 *, 6) == 3) {
        goto block_108;
    }
    fn_80094B80(temp_r3_12, 3, __fres(lbl_8038833C));
    if (temp_r28_11 != 0) {
        goto block_108;
    }
    fn_80094B80(var_330, 3, __fres(lbl_8038833C));
    goto block_108;
block_81:
    temp_r30_2 = M2C_FIELD(arg0, s8 *, 0x200);
    temp_r28_12 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_12 == 1) {
        goto block_85;
    }

    if (temp_r5_2 == (temp_r30_2 + 0x21)) {
        goto block_85;
    }
    fn_80094B80(temp_r3_10, (temp_r30_2 + 0x21), __fres(lbl_8038833C));
    if (temp_r28_12 != 0) {
        goto block_85;
    }
    fn_80094B80(var_330, temp_r30_2 + 0x21, __fres(lbl_8038833C));
block_85:
    M2C_FIELD(arg0, u8 *, 0x1FE) = 1U;
    goto block_108;
block_86:
    if (!(M2C_FIELD(arg0, f32 *, 0x140) < (M2C_FIELD(arg0, f32 *, 0x184) - lbl_80388334))) {
        goto block_104;
    }
    if ((void *) M2C_FIELD(arg0, void **, 0x130) == NULL) {
        goto block_90;
    }
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) {
        goto block_90;
    }
    M2C_FIELD(arg0, s32 *, 0x2D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x2D4) = 0;
    M2C_FIELD(arg0, s8 *, 0x3A4) = 0;
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) (M2C_FIELD(arg0, f32 *, 0x148) + M2C_FIELD(arg0, f32 *, 0x318));
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) (M2C_FIELD(arg0, f32 *, 0x14C) + M2C_FIELD(arg0, f32 *, 0x31C));
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) (M2C_FIELD(arg0, f32 *, 0x150) + M2C_FIELD(arg0, f32 *, 0x320));
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x130), f32 *, 0x70);
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x130), f32 *, 0x74);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x130), f32 *, 0x78);
    zc = lbl_803882D4;
    M2C_FIELD(arg0, f32 *, 0x148) = zc;
    M2C_FIELD(arg0, f32 *, 0x14C) = zc;
    M2C_FIELD(arg0, f32 *, 0x150) = zc;
    M2C_FIELD(arg0, s16 *, 0x154) = 0;
    M2C_FIELD(arg0, s16 *, 0x156) = 0;
    M2C_FIELD(arg0, s16 *, 0x158) = 0;
    M2C_FIELD(arg0, s16 *, 0x15A) = 0;
    M2C_FIELD(arg0, s16 *, 0x15C) = 0;
    M2C_FIELD(arg0, s16 *, 0x15E) = 0;
    goto block_108;
block_90:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) >= 0x13) {
        goto block_100;
    }
    fn_800213AC((s32) M2C_FIELD(arg0, u8 *, 0xE6), 1, (s32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), -1);
    M2C_FIELD(arg0, s8 *, 0x216) = 1;
    M2C_FIELD(arg0, u8 *, 0x1FE) = 0x13U;
    M2C_FIELD(arg0, s8 *, 0x1FF) = 0;
    M2C_FIELD(arg0, s8 *, 0x367) = 1;
    M2C_FIELD(arg0, s16 *, 0xDE) = 0;
    M2C_FIELD(arg0, f32 *, 0x260) = (f32) lbl_80388324;
    zc = lbl_803882D4;
    M2C_FIELD(arg0, f32 *, 0x268) = zc;
    M2C_FIELD(arg0, f32 *, 0x26C) = zc;
    M2C_FIELD(arg0, s32 *, 0x38C) = 0;
    if (!(M2C_FIELD(arg0, u8 *, 0x1FE) >= 0x13)) {
        M2C_FIELD(arg0, s32 *, 0x390) = 0;
    }
    var_330 = (void *) (arg0 + 0x330);
    temp_r3_13 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r28_13 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_13 == 1) {
        goto block_97;
    }
    if ((s16) M2C_FIELD(temp_r3_13, s16 *, 6) == 0x1E) {
        goto block_97;
    }
    fn_80094B80(temp_r3_13, 0x1E, __fres(lbl_80388338));
    if (temp_r28_13 != 0) {
        goto block_97;
    }
    fn_80094B80(var_330, 0x1E, __fres(lbl_80388338));
block_97:
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) {
        goto block_100;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) != 0) {
        goto block_100;
    }
    fn_8001D100((s32) &lbl_802A2B60, lbl_80388308);
block_100:
    fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0xD7U, 0U, (u32) M2C_FIELD((u8 *) &lbl_8022C364 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 2), s16 *, 0), arg0, lbl_803882D0, lbl_803882D4);
    M2C_FIELD(arg0, u8 *, 0x1FE) = 0x14U;
    var_330 = (void *) (arg0 + 0x330);
    temp_r3_14 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r28_14 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_14 == 1) {
        goto block_108;
    }
    if ((s16) M2C_FIELD(temp_r3_14, s16 *, 6) == 0x1F) {
        goto block_108;
    }
    fn_80094B80(temp_r3_14, 0x1F, __fres(lbl_8038833C));
    if (temp_r28_14 != 0) {
        goto block_108;
    }
    fn_80094B80(var_330, 0x1F, __fres(lbl_8038833C));
    goto block_108;
block_104:
    M2C_FIELD(arg0, u8 *, 0x1FE) = 6U;
    var_330 = (void *) (arg0 + 0x330);
    temp_r3_15 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r28_15 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_15 == 1) {
        goto block_108;
    }
    if ((s16) M2C_FIELD(temp_r3_15, s16 *, 6) == 0xC) {
        goto block_108;
    }
    fn_80094B80(temp_r3_15, 0xC, __fres(lbl_8038833C));
    if (temp_r28_15 != 0) {
        goto block_108;
    }
    fn_80094B80(var_330, 0xC, __fres(lbl_8038833C));
block_108:
    temp_r3_16 = M2C_FIELD(arg0, u8 *, 0x134);
    if ((s8) temp_r3_16 == 0) {
        goto block_110;
    }
    M2C_FIELD(arg0, u8 *, 0x11D) = temp_r3_16;
    M2C_FIELD(arg0, u8 *, 0x134) = 0U;
block_110:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x11D) == 0) {
        goto block_124;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) != 0) {
        goto block_124;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) == 0) {
        goto block_124;
    }
    M2C_FIELD(arg0, u8 *, 0x1FE) = 0xAU;
    M2C_FIELD(arg0, s8 *, 0x1FF) = 0;
    M2C_FIELD(arg0, s8 *, 0x367) = 1;
    if ((s8) M2C_FIELD(arg0, u8 *, 0x11D) <= 0) {
        goto block_118;
    }
    var_330 = (void *) (arg0 + 0x330);
    temp_r3_17 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r28_16 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_16 == 1) {
        goto block_122;
    }
    if ((s16) M2C_FIELD(temp_r3_17, s16 *, 6) == 0xB) {
        goto block_122;
    }
    fn_80094B80(temp_r3_17, 0xB, __fres(lbl_8038833C));
    if (temp_r28_16 != 0) {
        goto block_122;
    }
    fn_80094B80(var_330, 0xB, __fres(lbl_8038833C));
    goto block_122;
block_118:
    var_330 = (void *) (arg0 + 0x330);
    temp_r3_18 = M2C_FIELD(arg0, void **, 0x32C);
    temp_r28_17 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_17 == 1) {
        goto block_122;
    }
    if ((s16) M2C_FIELD(temp_r3_18, s16 *, 6) == 0xA) {
        goto block_122;
    }
    fn_80094B80(temp_r3_18, 0xA, __fres(lbl_8038833C));
    if (temp_r28_17 != 0) {
        goto block_122;
    }
    fn_80094B80(var_330, 0xA, __fres(lbl_8038833C));
block_122:
    fn_80091A44((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0xCBU, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4);
    if ((s32) M2C_FIELD(arg0, u8 *, 0x1FB) != 5) {
        goto block_124;
    }
    fn_800D335C((u32) sp20, (u32) &lbl_80386170, arg0, 0x1BEU, 0U, 0U, 0U, 1U, lbl_803882D0);
    sp18[0] = lbl_80386170;
    sp18[1] = lbl_80386174;
    fn_800D2D78(sp18, arg0 + 0x13C);
    sp10[0] = lbl_80386170;
    sp10[1] = lbl_80386174;
    fn_800D32DC(sp10, 0, lbl_80388360, lbl_803882FC);
    sp8[0] = lbl_80386170;
    sp8[1] = lbl_80386174;
    fn_800D1D54((u32) sp8, 4U);
block_124:
    var_r3 = (s32) ((f32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA) + ((lbl_80388364 * M2C_FIELD(arg0, f32 *, 0x13C)) + (lbl_80388368 * M2C_FIELD(arg0, f32 *, 0x144)))) & 0xF;
    if (!(M2C_FIELD(arg0, f32 *, 0x264) >= (f32) (var_r3 + 0x708))) {
        goto block_130;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) != 0) {
        goto block_130;
    }
    M2C_FIELD(arg0, u8 *, 0x1FE) = 0xBU;
    M2C_FIELD(arg0, s8 *, 0x1FF) = 0;
    M2C_FIELD(arg0, s8 *, 0x367) = 1;
    temp_r30_3 = M2C_FIELD(arg0, s8 *, 0x200);
    var_330 = (void *) (arg0 + 0x330);
    var_r3 = (s32) M2C_FIELD(arg0, void **, 0x32C);
    temp_r28_18 = M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 8);
    if (temp_r28_18 == 1) {
        goto block_130;
    }

    if ((s16) M2C_FIELD(var_r3, s16 *, 6) == (temp_r30_3 + 0x8E)) {
        goto block_130;
    }
    var_r3 = (s32) fn_80094B80((void*) var_r3, (temp_r30_3 + 0x8E), __fres(lbl_80388338));
    if (temp_r28_18 != 0) {
        goto block_130;
    }
    var_r3 = (s32) fn_80094B80(var_330, temp_r30_3 + 0x8E, __fres(lbl_80388338));
block_130:
    return (u32) var_r3;
}

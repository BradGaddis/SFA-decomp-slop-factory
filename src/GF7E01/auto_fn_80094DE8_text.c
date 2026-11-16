#include "types.h"

extern const f32 lbl_8038864C;
extern const f32 lbl_80388658;
extern s32 lbl_80385F40;

extern s32 fn_80092D7C(u8 *, s32);
extern void fn_80014854(void *);
extern void fn_8001475C(void *, void *);
extern void fn_80093638(void *);

typedef struct Entry Entry;

struct Entry {
    void *unk0;
    s16 count;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    s8 unk20;
    s8 unk21;
    s8 unk22;
    s8 unk23;
    u8 name[0x24];
    u8 listA[36][0x30];
    u8 listB[36][0x30];
    u8 listC[36][0x30];
    s8 used;
    u8 pad[3];
};

extern Entry lbl_802C4410[];

Entry *fn_80094DE8(u8 *arg0, s16 *arg1) {
s32 var_r7;
s32 var_r28;
Entry *temp_r31;
s32 var_r30;
u8 c;

    if (arg0 == NULL) {
        return NULL;
    }
    if (arg1 == NULL) {
        return NULL;
    }
    var_r30 = lbl_80385F40;
    for (var_r7 = 0; var_r7 < 4; var_r7++) {
        if (!lbl_802C4410[var_r30].used) {
            break;
        }
        var_r30 += 1;
        if (var_r30 >= 4) {
            var_r30 = 0;
        }
    }
    if (var_r7 < 4) {
    temp_r31 = &lbl_802C4410[var_r30];
    var_r7 = 0;
    temp_r31->unk6 = 0;
    temp_r31->unk8 = 0;
    temp_r31->unkA = 0;
    temp_r31->unkC = 0;
    temp_r31->unk18 = lbl_80388658;
    temp_r31->unk1C = lbl_80388658;
    temp_r31->unk10 = lbl_8038864C;
    temp_r31->unk14 = lbl_80388658;
    temp_r31->unk20 = 0;
    temp_r31->unk21 = 0;
    temp_r31->unk22 = 0;
    temp_r31->unk23 = 0;
    temp_r31->used = 1;
    temp_r31->unk0 = arg1;
    if (arg0 != NULL) {
        while ((var_r7 < 0x24) && ((s8)(c = *arg0) != -2)) {
            temp_r31->name[var_r7] = c;
            var_r7 += 1;
            arg0 += 1;
        }
        *((s8 *) temp_r31->name + var_r7) = -2;
        temp_r31->count = var_r7;
    } else {
        temp_r31->count = fn_80092D7C((u8 *) temp_r31, *arg1);
    }
    for (var_r28 = 0; var_r28 < temp_r31->count; var_r28++) {
        fn_80014854(&temp_r31->listA[var_r28][0]);
    }
    if ((temp_r31 != NULL) && (temp_r31->unk0 != NULL)) {
        s32 temp_r3;

        temp_r31->unk6 = 0;
        temp_r31->unk8 = 0;
        temp_r31->unkA = 0;
        temp_r31->unkC = 0;
        temp_r31->unk18 = lbl_80388658;
        temp_r31->unk1C = lbl_80388658;
        temp_r31->unk10 = lbl_8038864C;
        temp_r31->unk14 = lbl_80388658;
        temp_r31->unk20 = 0;
        temp_r31->unk21 = 0;
        temp_r31->unk22 = 0;
        temp_r31->unk23 = 0;
        temp_r3 = *(s16 *) temp_r31->unk0;
        if ((temp_r3 >= 0) && (temp_r3 < 0x610)) {
            temp_r31->unk20 = 0;
            temp_r31->unk21 = 1;
            temp_r31->unk6 = 0;
            temp_r31->unk8 = 0;
            temp_r31->unkA = temp_r3;
            temp_r31->unkC = temp_r3;
            temp_r31->unk18 = lbl_80388658;
            temp_r31->unk1C = lbl_80388658;
        }
    }
    fn_80093638(temp_r31);
    for (var_r28 = 0; var_r28 < temp_r31->count; var_r28++) {
        fn_8001475C(&temp_r31->listA[var_r28][0], &temp_r31->listB[var_r28][0]);
    }
    lbl_80385F40 = var_r30;
    return temp_r31;
    }
    return NULL;
}

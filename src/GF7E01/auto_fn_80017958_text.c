#include "types.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Ent;

s32 fn_8001A884(s32, u32, s32, void *);
s32 fn_800C53EC(s32, void *);
s32 fn_8001A0C8(u32);
s32 fn_800C551C(s32);
void fn_800174CC(void);
void fn_8001710C(void);

__declspec(section ".data") extern M2C_UNK lbl_80221DB8;
__declspec(section ".data") extern M2C_UNK lbl_80221EF4;
__declspec(section ".data") extern s32 lbl_8029AD90;
__declspec(section ".data") extern M2C_UNK lbl_8029B008;
extern s32 lbl_80385BD8;
extern s32 lbl_80385BDC;
extern s32 lbl_80385BE0;
extern s32 lbl_80385BE8;
extern s32 lbl_80385BEC;
extern s32 lbl_80385BF0;
extern s16 lbl_80385BF4;
extern s8 lbl_80386148;

u32 fn_80017958(s32 arg0) {
    s32 remain;
    Ent *ent;
    s32 *tbl;
    s32 cnt;
    s32 i;
    s32 size;

    if (lbl_80385BEC >= 0x10) {
        return -1U;
    }
    if ((arg0 < 0) || (arg0 >= 0x4F)) {
        lbl_80385BE8 = 1;
        return -1U;
    }
    if (lbl_80385BD8 >= 0x4F) {
        lbl_80385BE8 = 2;
        return -1U;
    }
    cnt = lbl_80385BD8;
    tbl = &lbl_8029AD90;
    for (i = 0; i < cnt; i++) {
        if (arg0 == tbl[i]) {
            return 1U;
        }
    }
    ent = (Ent *) &lbl_8029B008 + lbl_80385BEC;
    remain = lbl_80385BE0 - lbl_80385BF0;
    if (lbl_80386148 != 0) {
        size = fn_800C551C(1);
    } else {
        size = (fn_8001A0C8(((u32 *) &lbl_80221DB8)[arg0]) + 0x1F) & ~0x1F;
    }
    if (size <= 0) {
        return -1U;
    }
    if (size >= remain) {
        lbl_80385BE8 = 0x7E;
        return -1U;
    }
    ent->unk4 = lbl_80385BF0;
    ent->unk0 = arg0;
    ent->unk8 = size;
    lbl_80385BEC++;
    if (lbl_80386148 != 0) {
        ent->unkC = fn_800C53EC(lbl_80385BDC + lbl_80385BF0, fn_800174CC);
        ent->unk10 = fn_800C53EC(lbl_80385BDC + lbl_80385BF0, fn_8001710C);
    } else {
        ent->unkC = fn_8001A884(lbl_80385BDC + lbl_80385BF0,
                                ((u32 *) &lbl_80221EF4)[arg0], remain, fn_800174CC);
        ent->unk10 = fn_8001A884(lbl_80385BDC + lbl_80385BF0,
                                 ((u32 *) &lbl_80221DB8)[arg0], remain, fn_8001710C);
    }
    lbl_80385BF4 = 0;
    lbl_80385BF0 += size;
    return 0U;
}

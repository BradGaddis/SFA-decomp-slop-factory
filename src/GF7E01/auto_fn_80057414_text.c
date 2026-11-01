#include "types.h"

typedef struct Entry {
    s8 unk0;
    u8 pad_01[0x13];
} Entry;

typedef struct Mgr {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Mgr;

extern Mgr *lbl_80385D70;
extern u8 lbl_802B2900[];

void *fn_8003D1D4(void *tbl, void *arg, s32 a, s32 b);
void fn_800F5FB0(void *obj);
void fn_80104D88(void *obj);
void fn_8011F7A0(void *obj);
void fn_80120CD8(void *obj);
void fn_801208E8(void *obj);
void fn_8011EC7C(void *obj);

void fn_80057414(void *obj) {
    Mgr *mgr;
    s32 i;
    Entry *e;
    s32 n;

    obj = fn_8003D1D4(lbl_802B2900, obj, -1, 0x38);
    if (obj == NULL) {
        return;
    }

    mgr = lbl_80385D70;
    if (mgr == NULL) {
        return;
    }

    e = (Entry *) ((u8 *) mgr + mgr->unk8);
    { s32 *row = (s32 *) ((u8 *) mgr + 8); n = row[mgr->unk0]; }

    for (i = 0; i < n; e++, i++) {
        switch (e->unk0) {
        case 1:
            fn_800F5FB0(obj);
            break;
        case 4:
            fn_80104D88(obj);
            break;
        case 6:
            fn_8011F7A0(obj);
            break;
        case 7:
            fn_80120CD8(obj);
            break;
        case 8:
            fn_801208E8(obj);
            break;
        case 9:
            fn_8011EC7C(obj);
            break;
        }
    }
}

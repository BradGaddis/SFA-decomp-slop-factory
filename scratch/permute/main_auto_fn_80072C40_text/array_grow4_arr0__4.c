#include "types.h"

typedef struct Ent {
    /* 0x00 */ u32 unk00;
    /* 0x04 */ u8 type;
    /* 0x05 */ u8 pad05[7];
    /* 0x08 */ u16 count;
    /* 0x0A */ u8 pad0A[0x0E];
    /* 0x18 */ struct Ent *next;
    /* 0x1C */ u8 pad1C[0x1C];
    /* 0x38 */ s16 kind;
    /* 0x3A */ s16 sub;
} Ent;

extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern Ent *lbl_803853A0[2];

void fn_80072C40(void) {
    Ent *e;
    Ent *t;
    Ent *p;
    s32 i;
    s32 n;
    s32 flag;

    if (lbl_802A2B60[0x13E] != 0x15) {
        return;
    }
    p = lbl_803853A0[0];
    if (p != NULL) {
        e = p->next;
        n = p->count;
        for (i = 0; i < n; i++) {
            t = e;
            flag = 0;
            if (e->type == 0xC) {
                switch (e->kind) {
                case 2:
                    if (e->sub == 0) {
                        flag = 1;
                    }
                    break;
                case 3:
                    switch (e->sub) {
                    case 0:
                        flag = 1;
                        break;
                    case 2:
                        flag = 1;
                        break;
                    }
                    break;
                }
            }
            if (flag == 0) {
                fn_8003CE84(lbl_802B2900, t);
            }
            if (flag == 0) {
                fn_8003CFD0(lbl_802B2900, t);
            }
            e = e->next;
        }
    }
    p = lbl_803853A0[1];
    if (p != NULL) {
        e = p->next;
        n = p->count;
        for (i = 0; i < n; i++) {
            t = e;
            fn_8003CE84(lbl_802B2900, e);
            e = e->next;
            fn_8003CFD0(lbl_802B2900, t);
        }
    }
}

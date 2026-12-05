#include "types.h"

typedef struct Entry {
    void *unk0;
    s32 inUse;
    void *unk8;
    u32 unkC;
    void *unk10;
    u32 unk14;
    u32 unk18;
    void *unk1C;
    void *unk20;
    void *unk24;
    u32 unk28;
    u32 unk2C;
    u32 unk30;
    u32 unk34;
    void *unk38;
    void *unk3C;
} Entry;

extern Entry lbl_8035E6B4[0x100];
extern u8 lbl_80297210[];
extern u8 lbl_802192E8[];
extern void fn_801A8D30(void);
extern void fn_801A8CE4(void);
extern void fn_801AA8A0(void *);
void fn_801AA554(void);

Entry *fn_801AA304(void *a, void *b, void *c) {
    Entry *e;
    u8 *base;
    s32 i;

    base = lbl_802192E8;
    fn_801A8D30();
    for (i = 0; i < 0x100; i++) {
        if (lbl_8035E6B4[i].inUse == 0) {
            break;
        }
    }
    if (i == 0x100) {
        return 0;
    }
    e = &lbl_8035E6B4[i];
    e->inUse = 1;
    e->unk0 = lbl_80297210;
    e->unk1C = a;
    e->unk20 = b;
    e->unk24 = c;
    e->unk8 = base + 0x2C;
    e->unk38 = (void *)fn_801AA554;
    e->unk3C = e;
    if (e == 0) {
        fn_801AA8A0(base + 0x3F4);
    } else if (e->inUse == 0) {
        fn_801AA8A0(base + 0x420);
    } else {
        e->unkC = 0;
        e->unk10 = e->unk20;
        e->unk14 = 0;
        e->unk18 = 0;
        e->unk28 = 0;
        e->unk2C = 0;
        e->unk30 = 0;
        e->unk34 = 0;
    }
    fn_801A8CE4();
    return e;
}

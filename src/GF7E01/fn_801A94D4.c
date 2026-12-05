#include "types.h"

typedef struct Entry {
    void *unk0;
    s32 inUse;
    void *unk8;
    void *unkC;
    u32 unk10;
    void *unk14;
    void *unk18;
    void *unk1C;
    void *unk20;
} Entry;

extern Entry lbl_8035E22C[0x20];
extern u8 lbl_802971E0[];
extern u8 lbl_80218F00[];
extern void fn_801A8D30(void);
extern void fn_801A8CE4(void);
extern void fn_801AA8A0(void *);
void fn_801A971C(void);

Entry *fn_801A94D4(void *a, void *b) {
    Entry *e;
    s32 i;
    u8 *p18;

    p18 = lbl_80218F00;
    fn_801A8D30();
    for (i = 0; i < 0x20; i++) {
        if (lbl_8035E22C[i].inUse == 0) {
            break;
        }
    }
    if (i == 0x20) {
        return 0;
    }
    e = &lbl_8035E22C[i];
    e->inUse = 1;
    e->unk0 = lbl_802971E0;
    e->unk14 = a;
    e->unk18 = b;
    e->unk8 = p18;
    e->unk1C = (void *)fn_801A971C;
    e->unk20 = e;
    if (e == 0) {
        fn_801AA8A0(p18 + 0x278);
    } else if (e->inUse == 0) {
        fn_801AA8A0(p18 + 0x2A4);
    } else {
        e->unkC = e->unk18;
        e->unk10 = 0;
    }
    fn_801A8CE4();
    return e;
}


#include "types.h"
typedef struct Link { u8 pad0[8]; f32 f8; s16 fC; s16 fE; } Link;
typedef struct Ent { Link *next; f32 f4; s16 f8; s16 fA; s8 fC; u8 padD; s16 fE; u8 pad10[0xC]; u32 f1C; } Ent;
__declspec(section ".data") extern Ent lbl_802FCB48[];
extern u32 fn_80189CF8(u8);
extern u32 fn_8018A220(u32);
#define UPDATE(idx) do { Ent *e = &lbl_802FCB48[(u8) idx]; e->f4 = e->next->f8; e->f8 = e->next->fC; e->fC = 1; if (e->fA != e->next->fE) { e->f1C = 1; e->fA = e->next->fE; } } while (0)
u32 fn_80189CF8(u8 arg0) {
    s32 i3; Ent *p3; s32 i2; Ent *p2; s32 i1; Ent *p1;
    Ent *p0; Ent *base; s32 i0;
    if (arg0 == 0xFF) {
        base = &lbl_802FCB48[0]; i0 = 0; p0 = base;
        do {
            if (p0->fC != 0) {
                if ((u8) i0 == 0xFF) {
                    i1 = 0; p1 = base;
                    do {
                        if (p1->fC != 0) {
                            if ((u8) i1 == 0xFF) {
                                i2 = 0; p2 = base;
                                do {
                                    if (p2->fC != 0) {
                                        if ((u8) i2 == 0xFF) {
                                            i3 = 0; p3 = base;
                                            do {
                                                if (p3->fC != 0) { fn_80189CF8((u8) i3); }
                                                i3++; p3++;
                                            } while (i3 < 0x20);
                                        } else { if (fn_8018A220(i2) != 0) { UPDATE(i2); } }
                                    }
                                    i2++; p2++;
                                } while (i2 < 0x20);
                            } else { if (fn_8018A220(i1) != 0) { UPDATE(i1); } }
                        }
                        i1++; p1++;
                    } while (i1 < 0x20);
                } else { if (fn_8018A220(i0) != 0) { UPDATE(i0); } }
            }
            i0++; p0++;
        } while (i0 < 0x20);
        return 0U;
    }
    if (fn_8018A220(arg0) == 0) { return 0x80000007U; }
    UPDATE(arg0);
    return 0U;
}

/* main:fn_8018E670: one translation unit, reconciled by tools/tu_decls.py.
 * The members were reconstructed separately and disagreed about the
 * world they shared; this file carries one declaration per symbol,
 * decided by definition > tree definition > typed > larger extent.
 * The per-member byte verdict below is the proof. */

#include "types.h"

typedef struct {
    u8 pad0[0x98];
    u32 f98;
    s32 f9C;
    u32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    u8 padB4[0xDC - 0xB4];
    f32 fDC;
    u8 padE0[0x114 - 0xE0];
} Ent;

typedef struct { f32 x; f32 y; u32 z; } E;

__declspec(section ".data") extern Ent lbl_80328460[];
extern s32 lbl_80386B30;
extern const f32 lbl_8038B034;
extern E lbl_80332640[8];
extern s32 lbl_80385A54;

extern const char lbl_80216390[];
extern const char lbl_802163C4[];
extern u32 fn_8015FFD4(u32);
extern void fn_8018CE8C(const char *, ...);
u32 fn_8018E670(void) {
    u32 i;
    s32 v;

    for (i = 0; i < lbl_80386B30; i++) {
        lbl_80328460[i].fA0 = fn_8015FFD4(lbl_80328460[i].f98);
        v = lbl_80385A54;
        lbl_80328460[i].fA4 = v;
        lbl_80328460[i].fA8 = v + lbl_80328460[i].f9C / 2;
        lbl_80328460[i].fAC = v + lbl_80328460[i].f9C;
        lbl_80328460[i].fB0 = -1;
        lbl_80385A54 = v + lbl_80328460[i].f9C;
        fn_8018CE8C(lbl_80216390, lbl_80328460[i].f98, lbl_80328460[i].fA0,
                    lbl_80328460[i].f9C, lbl_80328460[i].fA4,
                    lbl_80328460[i].fA8, lbl_80328460[i].fAC);
    }
    fn_8018CE8C(lbl_802163C4, lbl_80385A54);
    return 0;
}


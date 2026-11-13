/* m9:fn_12_24750: one translation unit, reconciled by tools/tu_decls.py.
 * The members were reconstructed separately and disagreed about the
 * world they shared; this file carries one declaration per symbol,
 * decided by definition > tree definition > typed > larger extent.
 * The per-member byte verdict below is the proof. */

#include "types.h"

typedef struct { u8 pad[0x10]; u8* p10; } Self;

typedef struct { u8 pad[0x170]; u32 h0; } Sub;

extern u8 lbl_802A2B60[];
extern const f32 lbl_12_rodata_D54;
extern void fn_80162610(s32);
extern void fn_8001FD28(void);
extern void fn_8001FCF0(void);
extern void fn_80016D70(s32, void*, f32);

void fn_12_255FC(void* arg) {
    Self* s = (Self*)arg;
    u8* p = s->p10;
    if ((*(u16*)((u8*)lbl_802A2B60 + 0x14A) & 0x100) == 0) {
        fn_80162610(1);
        if (p != 0 && *(u32*)(p + 0x170) != 0 && *(s16*)(p + 0x19A) != 0) {
            fn_8001FD28(s);
            fn_80016D70(0x1655, (void*)(*(u32*)(p + 0x170) + 0x278), lbl_12_rodata_D54);
            fn_8001FCF0(s);
        }
    }
}

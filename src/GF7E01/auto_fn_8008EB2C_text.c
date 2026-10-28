#include "types.h"

typedef struct Self Self;

struct Self {
    u8 pad0[0x10];
    Self *unk10;
    u8 pad14[0x24];
    s16 unk38;
};

typedef struct {
    u8 pad[0x38];
    Self *arr[1];
} Tbl;

extern void fn_8018E7A8(s32);
extern void fn_8018DB88(s32);
extern void fn_8001747C(const char *, s32, ...);
extern u8 lbl_8020B3E0[];
extern Self *lbl_80385F18;

void fn_8008EB2C(Self *self) {
    Self **slot;

    fn_8018E7A8(self->unk38);
    fn_8018DB88(self->unk38);
    if (lbl_80385F18 != NULL && lbl_80385F18 == self->unk10) {
        s32 off = self->unk38 * 4;
        Tbl *tbl = (Tbl *)((u8 *)lbl_80385F18 + off);
        if (tbl->arr[0] == self) {
            tbl->arr[0] = 0;
        }
    }
    fn_8001747C((const char *)lbl_8020B3E0, self->unk38);
}

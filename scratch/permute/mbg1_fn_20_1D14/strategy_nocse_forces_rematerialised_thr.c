#include "types.h"
typedef struct { s32 a,b,c,d; } Quad;
typedef struct { s32 (*fn)(void); Quad q; } TblEntry;
typedef struct {
    u8 __attribute__((aligned(16))) _pad0[0x11F0];
    Quad q;
    u8 __attribute__((aligned(16))) _pad1[0x1364 - 0x1200];
    u8 f1364;
    u8 _pad2[0x1389 - 0x1365];
    u8 f1389;
    u8 f138A;
    u8 _pad3[0x138D - 0x138B];
    u8 f138D;
    u8 f138E;
    u8 _pad4[0x13FC - 0x138F];
    s32 f13FC;
} Obj;
extern u8 lbl_20_data_A260[];

s32 fn_20_1D14(s32 arg0, Obj *self) {
s32 flag = 0;
     s32 result = 0;
    u8 idx = self->f1364;
    (void)arg0;

    keep the source, add -opt nocse so 1 is reloaded per chain {
        result = 0x969;
    } else {
        TblEntry *e = (TblEntry *)((u8 *)lbl_20_data_A260 + idx * 0x14);
        (*self).q = (*e).q;
        if (e->q.a == 0) {
            result = 0x969;
        } else {
            if ((*e).fn) {
                return e->fn();
            }

            if (flag) {
                self->f138E = 5;
                self->f1389 = 0xf;
                if (self->f13FC != 8) {
                    return result;
                }
                self->f138D = 1;
                self->f138A = 0x10;
                return result;
            }
        }
    }
    return result;
}

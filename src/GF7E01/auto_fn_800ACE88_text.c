#include "types.h"

typedef struct {
    u8 kind;
    u8 pad1[3];
    u8 *ptr;
    u8 pad2[0x24];
} Entry;

typedef struct {
    u8 pad0[0x10];
    u32 count;
    u8 pad14[0xC];
    u8 *base;
} Obj;

extern u32 lbl_80386070;
extern void fn_800D3008(void);

void fn_800ACE88(Obj *self) {
    u32 i;

    if (lbl_80386070 != 0) {
        fn_800D3008();
        for (i = 0; i < self->count; i++) {
            Entry *e = (Entry *) (self->base + i * 0x30);
            switch (e->kind) {
            case 0x11:
                e->ptr[0x12] = 0;
                break;
            }
        }
    }
}

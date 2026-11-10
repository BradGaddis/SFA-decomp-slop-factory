#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    void *ptr;
    u32 unk4;
    u8 pad8[0x38];
    f32 x;
    f32 y;
    f32 z;
    u8 pad4C[0x54];
} Entry;

typedef struct {
    void *unk0;
    Vec pos;
    f32 unk10;
    u8 pad14[0x10];
    u32 unk24;
} Owner;

typedef struct {
    Entry *head;
    u8 pad4[4];
    s16 count;
} Tbl;

extern Tbl lbl_802A65A0;
extern void fn_8015E8A8(Vec *, const Vec *, const Vec *);
extern f32 fn_8015ECE4(Vec *);

u32 fn_8002516C(Owner *arg0) {
    Entry *p;
    s32 i;
    s32 n;
    Vec v __attribute__((aligned(16)));

    p = lbl_802A65A0.head;
    n = lbl_802A65A0.count;
    i = 0;
    while (i < n) {
        if (p->ptr != NULL) {
            if (*(u32 *)p->ptr == p->unk4) {
                if (*(void **)arg0 != p->ptr) {
                    if (arg0->unk24 & *(u16 *)((u8 *)p->ptr + 0xC8)) {
                        v.x = p->x;
                        v.y = p->y;
                        v.z = p->z;
                        fn_8015E8A8(&v, &v, &arg0->pos);
                        if (fn_8015ECE4(&v) < arg0->unk10) {
                            return (u32)p->ptr;
                        }
                    }
                }
            }
        }
        i++;
        p++;
    }
    return 0;
}

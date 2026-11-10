#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    u8 pad0[0x260];
    Vec3 a;
    Vec3 b;
    Vec3 c;
    u8 pad1[0xC];
    Vec4 d;
} Glob;

typedef struct {
    u8 pad0[0x38];
    void *unk38;
    void *unk3c;
    s16 unk40;
    s16 unk42;
} Obj;

__declspec(section ".data") extern u8 lbl_802C0370;
extern volatile s16 lbl_80385EE4;
extern const f32 lbl_8038850C;
extern const f32 lbl_80388524;

extern void fn_8008B614(void *, void *);

void fn_8008B524(Obj *arg0) {
    Glob *g = (Glob *) &lbl_802C0370;

    lbl_80385EE4 = -0x4000;
    lbl_80385EE4 = 0;
    g->c.x = lbl_8038850C;
    g->c.y = lbl_80388524;
    g->c.z = lbl_8038850C;
    lbl_80385EE4 = 0;
    g->a.x = lbl_8038850C;
    g->a.y = lbl_8038850C;
    g->a.z = lbl_8038850C;
    g->b.x = lbl_8038850C;
    g->b.y = lbl_8038850C;
    g->b.z = lbl_8038850C;
    g->d.x = lbl_8038850C;
    g->d.y = lbl_8038850C;
    g->d.z = lbl_8038850C;
    g->d.w = lbl_8038850C;

    fn_8008B614(arg0->unk38, (u8 *) arg0 + 0x44);
    fn_8008B614(arg0->unk3c, (u8 *) arg0 + 0x84);

    if (arg0->unk38 != NULL) {
        if (arg0->unk40 != *(u32 *) arg0->unk38) {
            arg0->unk38 = NULL;
        }
    }
    if (arg0->unk3c != NULL) {
        if (arg0->unk42 != *(u32 *) arg0->unk3c) {
            arg0->unk3c = NULL;
        }
    }
}

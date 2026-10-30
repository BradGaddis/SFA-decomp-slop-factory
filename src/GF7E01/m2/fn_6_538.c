#include "types.h"

typedef struct Loc {
    void* unk0;
    u8 pad4[0x18];
    f32 unk1C;
    u8 tail[8];
} Loc;

typedef struct Arg {
    u8 pad[0x10];
    s8 unk10;
    s8 unk11;
} Arg;

typedef struct Obj {
    u8 pad[0x2A0];
    void* unk2A0;
    void* unk2A4;
    u8* unk2A8;
    void* unk2AC;
} Obj;

extern const f32 lbl_6_rodata_78;

extern void* fn_8009F818(void*, s32);
extern void fn_80177F4C(Loc*, void*);
extern void fn_80179A94(void*, Loc*, s32);
extern void fn_8017A544(void*, void*, Loc*);
extern void fn_8015CD34(void);
extern void fn_8015D214(void*);
extern void fn_8015DE64(void);
extern void fn_8015D25C(void*);
extern void fn_8015CD98(void);
extern void* memcpy(void*, const void*, u32);

void fn_6_538(Obj* o, Arg* a, s32 idx) {
    Loc loc;
    s32 n;
    u8* dst;
    u32 i;

    dst = o->unk2A8 + a->unk10 * 0x4000;
    fn_80177F4C(&loc, fn_8009F818(o->unk2AC, idx * 2 + 2 + a->unk11 * 5));
    loc.unk1C = lbl_6_rodata_78;
    n = *(u16*)((u8*)loc.unk0 + 2) >> 1;
    fn_80179A94(o->unk2A0, &loc, 0);
    fn_8017A544(o->unk2A4, o->unk2A0, &loc);
    for (i = 0; i < (u32)n; i++) {
        memcpy((u8*)o->unk2A4 + i * 0x40, (u8*)o->unk2A4 + 0x40 + i * 0x80, 0x40);
    }
    fn_8015CD34();
    for (i = 0; i < (u32)n; i++) {
        fn_8015D214((u8*)o->unk2A4 + i * 0x40);
        fn_8015DE64();
        fn_8015D25C(dst + i * 0x40);
    }
    fn_8015CD98();
}

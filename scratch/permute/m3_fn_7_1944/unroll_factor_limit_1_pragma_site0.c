#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct Slot {
    u8 pad[8];
    s8 unk8;
    u8 pad9[3];
    void (*unkC)(void*);
} Slot;

typedef struct Obj {
    u8 pad[0x3C];
    void* unk3C;
    u8 pad40[0x78];
    s32 unkB8;
} Obj;

typedef struct Glo {
    u8 pad[0xAC];
    s32 unkAC;
} Glo;

typedef struct Data {
    u8 pad0[0x10];
    u8 unk10[0x10];
    u8 unk20[0x10];
    u8 unk30[0x3C];
    Slot unk6C[20];
} Data;

extern Data lbl_7_data_0;
extern Glo* lbl_7_bss_0;

extern const f32 lbl_7_rodata_7C;
extern const f32 lbl_7_rodata_84;
extern const f32 lbl_7_rodata_88;
extern const f32 lbl_7_rodata_8C;
extern const f32 lbl_7_rodata_90;
extern const f32 lbl_7_rodata_94;
extern const f32 lbl_7_rodata_98;
extern const f32 lbl_7_rodata_138;
extern const f32 lbl_7_rodata_14C;

extern void fn_80177604(void);
extern void fn_801775E4(void);
extern void fn_8018079C(f32, f32, f32, f32, f32, f32);
extern void fn_80176098(f32, f32, f32, f32);
extern void fn_80176218(s32);
extern void fn_8015D1C4(void);
extern void fn_801800C4(void*, void*, void*);
extern void fn_8_4DBC(void*);
extern void fn_80180218(s32, f32, f32, f32);
extern void fn_8017703C(f32, f32, f32, f32, f32, f32);

void fn_7_1944(Obj* __restrict o) {
    Obj *self = o;
    Slot* e;
    Slot* t;
    u8 *b;

    b = (u8 *)&lbl_7_data_0;
    fn_80177604();
    fn_801775E4();
    fn_8018079C(lbl_7_rodata_84, lbl_7_rodata_88, lbl_7_rodata_8C,
                lbl_7_rodata_84, lbl_7_rodata_14C, lbl_7_rodata_138);
    fn_80176098(lbl_7_rodata_84, lbl_7_rodata_84, lbl_7_rodata_84,
                lbl_7_rodata_84);
    fn_80176218(3);
    fn_8015D1C4();
    fn_801800C4(b + 0x10, b + 0x20, b + 0x30);
    self->unkB8 = 0;
    t = (Slot *)(b + 0x6c);
    e = t;
    e[0].unk8 = 0;
    e[1].unk8 = 0;
    e[2].unk8 = 0;
    e[3].unk8 = 0;
    e[4].unk8 = 0;
    e[5].unk8 = 0;
    e[6].unk8 = 0;
    e[7].unk8 = 0;
    e[8].unk8 = 0;
    e[9].unk8 = 0;
    e[10].unk8 = 0;
    e[11].unk8 = 0;
    e[12].unk8 = 0;
    e[13].unk8 = 0;
    e[14].unk8 = 0;
    e[15].unk8 = 0;
    e[16].unk8 = 0;
    e[17].unk8 = 0;
    if (self->unk3C != NULL) {
        fn_8_4DBC(self->unk3C);
    }
    fn_80177604();
    fn_801775E4();
    e = &t[lbl_7_bss_0->unkAC];
    if (e->unk8 == 0 && e->unkC != NULL) {
        e->unkC(self);
    }
    fn_80177604();
    fn_80180218(0x2000, lbl_7_rodata_90, lbl_7_rodata_94, lbl_7_rodata_98);
    fn_8017703C(lbl_7_rodata_84, lbl_7_rodata_84, lbl_7_rodata_88,
                lbl_7_rodata_8C, lbl_7_rodata_84, lbl_7_rodata_7C);
}

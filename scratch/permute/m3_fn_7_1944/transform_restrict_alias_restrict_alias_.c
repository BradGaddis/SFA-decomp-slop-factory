#include "types.h"

typedef struct Slot {
    u8 pad[4];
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
    Data* d;
    u32 b0;

    d = &lbl_7_data_0;
    fn_80177604();
    fn_801775E4();
    fn_8018079C(lbl_7_rodata_84, lbl_7_rodata_88, lbl_7_rodata_8C,
                lbl_7_rodata_84, lbl_7_rodata_14C, lbl_7_rodata_138);
    fn_80176098(lbl_7_rodata_84, lbl_7_rodata_84, lbl_7_rodata_84,
                lbl_7_rodata_84);
    fn_80176218(3);
    fn_8015D1C4();
    fn_801800C4(d->unk10, d->unk20, d->unk30);
    self->unkB8 = 0;
    d->unk6C[0].unk8 = 0;
    d->unk6C[1].unk8 = 0;
    d->unk6C[2].unk8 = 0;
    d->unk6C[3].unk8 = 0;
    d->unk6C[4].unk8 = 0;
    d->unk6C[5].unk8 = 0;
    d->unk6C[6].unk8 = 0;
    d->unk6C[7].unk8 = 0;
    d->unk6C[8].unk8 = 0;
    d->unk6C[9].unk8 = 0;
    d->unk6C[10].unk8 = 0;
    d->unk6C[11].unk8 = 0;
    d->unk6C[12].unk8 = 0;
    d->unk6C[13].unk8 = 0;
    d->unk6C[14].unk8 = 0;
    d->unk6C[15].unk8 = 0;
    d->unk6C[16].unk8 = 0;
    d->unk6C[17].unk8 = 0;
    d->unk6C[18].unk8 = 0;
    d->unk6C[19].unk8 = 0;
    if (self->unk3C != NULL) {
        fn_8_4DBC(self->unk3C);
    }
    fn_80177604();
    fn_801775E4();
    e = &d->unk6C[lbl_7_bss_0->unkAC];
    if (e->unk8 == 0 && e->unkC != NULL) {
        e->unkC(self);
    }
    fn_80177604();
    fn_80180218(0x2000, lbl_7_rodata_90, lbl_7_rodata_94, lbl_7_rodata_98);
    fn_8017703C(lbl_7_rodata_84, lbl_7_rodata_84, lbl_7_rodata_88,
                lbl_7_rodata_8C, lbl_7_rodata_84, lbl_7_rodata_7C);
}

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
    u8 pad40[0x38];
    s32 unk78;
} Obj;

typedef struct Glo {
    u8 pad[0x68];
    s32 unk68;
} Glo;

extern Slot lbl_7_data_CE8[];
extern Glo* lbl_7_bss_20;

extern const f32 lbl_7_rodata_2E0;
extern const f32 lbl_7_rodata_2E4;
extern const f32 lbl_7_rodata_2E8;
extern const f32 lbl_7_rodata_2EC;
extern const f32 lbl_7_rodata_2F0;
extern const f32 lbl_7_rodata_2F4;
extern const f32 lbl_7_rodata_2F8;
extern const f32 lbl_7_rodata_300;
extern const f32 lbl_7_rodata_304;

extern void fn_80177604(void);
extern void fn_801775E4(void);
extern void fn_8018079C(f32, f32, f32, f32, f32, f32);
extern void fn_80176098(f32, f32, f32, f32);
extern void fn_80176218(s32);
extern void fn_8015D1C4(void);
extern void fn_8_4DBC(void*);
extern void fn_80180218(s32, f32, f32, f32);
extern void fn_8017703C(f32, f32, f32, f32, f32, f32);

void fn_7_92D0(Obj* o) {
    Slot* e;
    s8* tbl;
    s32 i;

    if (o->unk3C == NULL) {
        return;
    }
    fn_80177604();
    fn_801775E4();
    fn_8018079C(lbl_7_rodata_2E0, lbl_7_rodata_2E4, lbl_7_rodata_2E8,
                lbl_7_rodata_2E0, lbl_7_rodata_300, lbl_7_rodata_304);
    fn_80176098(lbl_7_rodata_2E0, lbl_7_rodata_2E0, lbl_7_rodata_2E0,
                lbl_7_rodata_2E0);
    fn_80176218(3);
    fn_8015D1C4();
    o->unk78 = 0;
    tbl = (s8*)((u8*)lbl_7_data_CE8 + 8);
    tbl[0] = 0;
    fn_8_4DBC(o->unk3C);
    fn_80177604();
    fn_801775E4();
    i = lbl_7_bss_20->unk68;
    if (tbl[i * 16] == 0) {
        e = (Slot*)((u8*)lbl_7_data_CE8 + i * 16);
        if (e->unkC != NULL) {
            e->unkC(o);
        }
    }
    fn_80177604();
    fn_80180218(0x2000, lbl_7_rodata_2F0, lbl_7_rodata_2F4, lbl_7_rodata_2F8);
    fn_8017703C(lbl_7_rodata_2E0, lbl_7_rodata_2E0, lbl_7_rodata_2E4,
                lbl_7_rodata_2E8, lbl_7_rodata_2E0, lbl_7_rodata_2EC);
}

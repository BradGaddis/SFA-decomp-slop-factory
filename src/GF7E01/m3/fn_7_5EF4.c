#include "types.h"

typedef struct Obj {
    u8 pad[0xA4];
    s8 unkA4;
    u8 padA5[0x187];
    s8 unk22C;
} Obj;

typedef struct G {
    u8 pad[0x1B];
    u8 unk1B;
    u8 unk1C;
} G;

extern G lbl_802995E0;
extern u8 lbl_7_bss_14;
extern const f32 lbl_7_rodata_1C8;
extern const f32 lbl_7_rodata_1CC;
extern const f32 lbl_7_rodata_1D0;

extern void fn_801803D0(s32, f32, f32, f32);
extern void fn_7_8FE0(Obj*);
extern void fn_80016FA8(void);
extern void fn_800A16B4(s32);
extern void fn_800A6ECC(s32);
extern void fn_800A8D5C(s32);
extern void fn_800A7204(void);

void fn_7_5EF4(Obj* o) {
    if (o->unkA4 != 3) {
        lbl_7_bss_14 = o->unkA4;
    }
    if (o->unk22C != 0) {
        lbl_802995E0.unk1B = 0;
    }
    lbl_802995E0.unk1C = o->unkA4;
    fn_801803D0(0x1555, lbl_7_rodata_1C8, lbl_7_rodata_1CC, lbl_7_rodata_1D0);
    fn_7_8FE0(o);
    fn_80016FA8();
    fn_800A16B4(1);
    fn_800A6ECC(1);
    fn_800A8D5C(1);
    fn_800A7204();
}

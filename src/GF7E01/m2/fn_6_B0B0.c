#include "types.h"

typedef struct Cfg {
    u8 pad[4];
    s8 unk4;
    u8 pad5[0x133];
} Cfg;

typedef struct Obj {
    u8 pad[0x50];
    u8 unk50;
    u8 pad51[0x63];
    f32 unkB4;
    u8 padB8[0x70];
    f32 unk128;
} Obj;

extern Cfg lbl_802995E0;

extern s32 fn_6_B188(Obj*);
extern void fn_6_B794(s32, f32);
extern void fn_6_BBDC(s32, s32, f32);
extern void fn_800A1160(u32, s32, s32, f32);

void fn_6_B0B0(Obj* o) {
    if (fn_6_B188(o) != 0) {
        return;
    }
    fn_6_B794(lbl_802995E0.unk4, o->unk128);
    fn_6_BBDC(lbl_802995E0.unk4, 0, o->unk128);
    switch (o->unk50) {
    case 0xC:
        break;
    default:
        return;
    }
    fn_800A1160(0x1002001F, 0xDD, 0x58, o->unk128 * o->unkB4);
    fn_800A1160(0x10020010, 0x8, 0x95, o->unk128 * o->unkB4);
    fn_800A1160(0x10020011, 0x260, 0x95, o->unk128 * o->unkB4);
}

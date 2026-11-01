#include "types.h"

typedef struct {
    u8 pad0[0xC0];
    u8 f_C0[0xE4 - 0xC0];
    f32 f_E4[3];
    u8 pad1[0x13E - 0xF0];
    s16 f_13E;
} Obj;

extern const f32 lbl_803889D0;
extern const f32 lbl_803889D4;
extern const f32 lbl_803889D8;

void fn_80070C78(void *, f32, f32);
f32 fn_80070B80(void);
void fn_800139B8(void *, void *, s32, s32);
void fn_800134B4(void *, void *, void *);
void fn_80016D70(s32, void *, f32);

void fn_8009E290(Obj *o) {
    f32 t;
    u16 buf[3];
    u8 out[0x30];

    fn_80070C78(&o->f_C0, lbl_803889D0, lbl_803889D4);
    t = fn_80070B80();
    if (t > lbl_803889D8) {
        buf[0] = 0;
        buf[1] = 0;
        buf[2] = o->f_13E;
        fn_800139B8(out, buf, 4, 0);
        fn_800134B4(out, out, o->f_E4);
        fn_80016D70(0x1587, out, t);
        buf[2] = -o->f_13E;
        fn_800139B8(out, buf, 4, 0);
        fn_800134B4(out, out, o->f_E4);
        fn_80016D70(0x1588, out, t);
    }
}

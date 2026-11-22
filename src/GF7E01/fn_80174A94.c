#include "types.h"

struct FB018_t {
    u32 field0;
    u32 field4;
    u32 _08;
    u32 _0c;
    u32 _10;
    s32 field14;
    s32 field18;
    s32 field1c;
    s32 field20;
};

struct FA0A0_t {
    f32 field0;
    f32 field4;
    f32 field8;
    f32 fieldc;
};

struct S869C8_t {
    void *field0;
    void *field4;
};

extern struct FB018_t lbl_802FB018;
extern struct FA0A0_t lbl_802FA0A0;
extern u32 lbl_80385790;
extern s32 lbl_803869C4;
extern struct S869C8_t lbl_803869C8;

extern f32 lbl_8038ADB8;
extern f64 lbl_8038ADC0;

void *fn_8012E820(u32, u32);
void fn_80176068(void);

void fn_80174A94(u32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    struct FB018_t *p = &lbl_802FB018;
    u32 w;
    u32 h;
    s32 mult;
    u32 temp_r31;

    p->field14 = (s32)((arg0 >> 4) & 3);
    p->field18 = arg1;
    p->field1c = arg3;
    p->field20 = arg2;

    switch (arg0 & 0x300) {
    case 0x000: p->field0 = 0x140; break;
    case 0x100: p->field0 = 0x280; break;
    case 0x200: p->field0 = 0x200; break;
    }

    switch (arg0 & 0xC00) {
    case 0x000: p->field4 = 0xE0; mult = 0xE0; break;
    case 0x400: p->field4 = 0x1C0; mult = 0x1E0; break;
    case 0x800: p->field4 = 0x1C0; mult = 0x200; break;
    case 0xC00: p->field4 = 0x1C0; mult = 0x240; break;
    }

    w = lbl_802FB018.field0;
    h = p->field4;
    temp_r31 = (((u16)w + 0xF) & 0xFFF0) * mult * 2;

    {
        f32 c = lbl_8038ADB8;
        struct FA0A0_t *q = &lbl_802FA0A0;
        q->field0 = c - (f32)(w >> 1);
        q->field4 = c - (f32)(h >> 1);
        q->field8 = (f32)w;
        q->fieldc = (f32)h;
    }

    lbl_803869C8.field0 = fn_8012E820(lbl_80385790, temp_r31);
    lbl_803869C8.field4 = fn_8012E820(lbl_80385790, temp_r31);
    lbl_803869C4 = (s32)lbl_803869C8.field0;
    fn_80176068();
}
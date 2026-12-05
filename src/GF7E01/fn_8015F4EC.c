#include "types.h"
#include "libc/stdarg.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 *ptr;
} Stream;

typedef struct {
    u16 f0;
    u16 f2;
    u32 f4;
    f32 f8;
    u16 fC;
    u16 fE;
    u32 f10;
} State;

extern Stream *lbl_80386AF0;
__declspec(section ".data") extern State lbl_802FA310;
__declspec(section ".data") extern u8 lbl_8029524C;
__declspec(section ".data") extern u8 lbl_8029526C;
__declspec(section ".data") extern u8 lbl_802FA170;
extern s32 lbl_80386954;
extern const f32 lbl_8038AC10;
extern const f32 lbl_8038AC14;
extern const f32 lbl_8038AC18;

extern void fn_801F7400(void *, const char *, va_list);
extern s32 fn_8017528C();
extern void fn_801884DC(void *, u32);
extern void fn_8015CD34();
extern void fn_8015D1C4();
extern void fn_8015D25C(void *);
extern void fn_8018898C(void *, s32);
extern void fn_8015CD98();
extern void fn_80181D70(s32, void *);
extern void fn_801824C4(s32, s32, s32);
extern void fn_801862C0(s32, s32, s32, s32, s32, s32, s32);
extern void fn_801850C4(s32, s32);
extern s32 fn_801849A4(s32, s32, s32, s32, s32, s32, s32);
extern s32 fn_80184FD0(s32, s32, s32, s32, s32, s32, s32);
extern void fn_801819CC(void *);
extern void fn_80184810(s32, void *, void *);
extern void fn_80184CB0(s32, void *, f32, f32, f32, f32);
extern s32 fn_8015F888(s32, s32, s32, s32, s32, s32, f32);
extern s32 fn_8015FADC(s32, s32, s32, s32, s32, s32, f32);
extern void fn_801818A4();
extern void fn_801767B4(void *, s32, s32);

typedef struct {
    s32 start;
    s32 elapsed;
} Span;

void fn_8015F4EC(const char *fmt, ...) {
    u8 buf[0x400] __attribute__((aligned(16)));
    f64 obj90[8];
    va_list ap;
    Span span;
    State *st = &lbl_802FA310;
    s32 t74;
    s32 t70;
    s32 acc;
    u8 *s;
    u8 *p;
    u8 *q;
    s32 pos;
    s32 end;
    u8 c;

    va_start(ap, fmt);
    fn_801F7400(buf, fmt, ap);
    span.start = fn_8017528C();
    fn_801884DC(&lbl_802FA170, 1);
    fn_8015CD34();
    fn_8015D1C4();
    fn_8015D25C(obj90);
    fn_8018898C(obj90, 0);
    fn_8015CD98();
    fn_80181D70(0, &lbl_8029524C);
    fn_801824C4(0, 1, 1);
    fn_801862C0(0, 0xFF, 0xFF, 4, 0xFF, 0xFF, 5);
    fn_801850C4(0, 4);
    fn_801849A4(4, 0, 0, 0, 0, 0, 2);
    fn_801849A4(5, 0, 0, 0, 0, 0, 2);
    fn_80184FD0(0, 0, 0, 0xF, 1, 1, 1);
    fn_801819CC(&lbl_8029526C);
    t74 = lbl_802FA310.f10;
    fn_80184810(4, &t74, &lbl_802FA310);
    t70 = lbl_80386954;
    fn_80184CB0(0, &t70, lbl_8038AC10, lbl_8038AC14, lbl_8038AC18, lbl_8038AC14);

    pos = fn_8017528C();
    s = buf;
    acc = 0;
    p = lbl_80386AF0->ptr;
    lbl_80386AF0->ptr = p + 1;
    *p = 0xA8;
    q = lbl_80386AF0->ptr;
    lbl_80386AF0->ptr = q + 2;
    *(u16 *)q = 0;

    while ((c = *s) != 0) {
        if (c == 0xA) {
            st->f0 = (u16)st->f4;
            st->f2 += 1;
        } else if (c == 0xD) {
        } else if (c == 0x20) {
            st->f0 += 1;
        } else if (c < 0x20) {
            acc = fn_8015F888(acc, 0x2E, st->f0, st->f2,
                              st->fC, st->fE, st->f8);
            st->f0 += 1;
        } else if (c & 0x80) {
            acc = fn_8015FADC(acc, (c << 8) | s[1], st->f0, st->f2,
                              st->fC, st->fE, st->f8);
            s += 1;
            st->f0 += 2;
        } else {
            acc = fn_8015F888(acc, c, st->f0, st->f2,
                              st->fC, st->fE, st->f8);
            st->f0 += 1;
        }
        s += 1;
    }

    fn_801818A4();
    end = fn_8017528C();
    span.elapsed = end - span.start;
    lbl_80386AF0->ptr = (u8 *)pos;
    p = lbl_80386AF0->ptr;
    lbl_80386AF0->ptr = p + 1;
    *p = 0xA8;
    q = lbl_80386AF0->ptr;
    lbl_80386AF0->ptr = q + 2;
    *(u16 *)q = (u16)(acc * 2);
    lbl_80386AF0->ptr = (u8 *)end;
    fn_801767B4(&span, 1, 1);
}

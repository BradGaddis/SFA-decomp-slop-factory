#pragma reghelp on
#include "types.h"

typedef struct Ent Ent;
typedef void (*Handler)(Ent *, s32 *, s32 *);

struct Ent {
    u8 pad000[0x44];
    s32 f044; s32 f048; s32 f04C; s32 f050;
    u8 pad054[0x96C - 0x54];
    s32 f96C;
    u8 pad970[0xD28 - 0x970];
    void *fD28[0x28C / 4];
    s32 fFB4; s32 fFB8;
    u8 padFBC[0xFD0 - 0xFBC];
    s32 fFD0; s32 fFD4;
    u8 padFD8[0xFF4 - 0xFD8];
    s32 fFF4; s32 fFF8;
    u8 padFFC[0x1004 - 0xFFC];
    s32 f1004;
};

typedef struct {
    u8 pad0[0x1B0];
    s32 f1B0;
    u8 pad1B4[0x204 - 0x1B4];
    Ent *f204[8];
} Glob;

__declspec(section ".data") extern Glob lbl_8036C3E8;

s32 fn_801D946C(s32, s32);
void fn_801CEA24(void *);
void fn_801CEA04(void *);
void fn_801DA6BC(Ent *, s32 *, s32 *);

void fn_801DAABC(void) {
    Ent **p;
    s32 i;
    s32 sp10;
    s32 spC;
    u32 orig;
    Handler h;
    s32 ok1;
    s32 ok2;
    s32 t;

    p = lbl_8036C3E8.f204;
    i = 0;
    lbl_8036C3E8.f1B0 = lbl_8036C3E8.f1B0 + 1;
    do {
    Ent *e;
        e = *p;
        if (e != 0) {
            if (e->f048 != 4) { ok1 = 0; }
            else if (e->f050 != 0) { ok1 = 0; }
            else if (e->f96C != 0) { ok1 = 0; }
            else { ok1 = 1; }
            if (ok1 != 0) { e->fFD0 = e->fFD0 + e->fFD4; }
            t = *(volatile s32 *) &e->fFF4;
            if (t == -1) { ok2 = 0; }
            else if (e->f04C != 4) { ok2 = 0; }
            else { ok2 = 1; }
            if (ok2 != 0) { e->fFF4 = e->fFF4 + e->fFD4; }
            if (fn_801D946C((s32) e, 0x47) == 1) {
                fn_801CEA24(&orig);
#pragma scheduling off
                { u32 idx = fn_801D946C((s32) e, 0xFU);
                  Handler hp = (Handler) e->fD28[idx];
                  s32 *a1 = &spC;
                  s32 *a2 = &sp10;
                  (hp == 0 ? (Handler) fn_801DA6BC : hp)(e, a1, a2); }
#pragma scheduling reset
                fn_801CEA04(&orig);
                if (e->fFB4 != spC || e->fFB8 != sp10) {
                    if (fn_801D946C((s32) e, 0x47) == 1) { e->fFF8 = e->fFD0; }
                    else { e->fFF8 = e->f1004; }
                    e->fFB4 = spC;
                    e->fFB8 = sp10;
                }
                e->f044 = 1;
            }
        }
        i += 1;
        p += 1;
    } while (i < 8);
}

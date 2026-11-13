#include "types.h"

typedef struct { s16 x; s16 y; } Sample;

typedef struct {
    u8 pad0[0x260];
    u8 stopwatch[0x24];
    u8 pad284[0xC];
    s16 cnt[3][0x10];
    Sample smp[3][0x100];
    s16 en[10];
} Blob;

extern Blob lbl_80299748;
extern __declspec(section ".sdata2") const f32 lbl_80386D30;
extern __declspec(section ".sdata2") const u8 lbl_80386D34[];
extern __declspec(section ".sdata") u32 lbl_80385BA0;
extern __declspec(section ".sdata") u32 lbl_80385BA4;
extern __declspec(section ".sdata") u32 lbl_80385BA8;
extern __declspec(section ".sdata") s16 lbl_80385BAC[];
extern __declspec(section ".sdata") s16 lbl_80385BB4[];
extern __declspec(section ".sdata") s16 lbl_80385BBC[];
extern __declspec(section ".sdata") s16 lbl_80385BC2;
extern __declspec(section ".sdata") s16 lbl_80385BC4;
extern __declspec(section ".sdata") f32 lbl_80385BC8;

void fn_80135B44(void *, const void *, s16 *, s16 *, s16 *, s16 *);
void fn_80135B70(void *);

void fn_800167FC(void) {
    Blob *p = &lbl_80299748;
    s16 *bac = lbl_80385BAC;
    s16 *bb4 = lbl_80385BB4;
    s16 *bbc = lbl_80385BBC;
    s16 *c = p->cnt[0];
    s32 i;
    u32 b0;

    lbl_80385BC2 = 0;
    lbl_80385BA0 = 0;
    lbl_80385BA4 = 0;
    lbl_80385BA8 = 0;
    lbl_80385BC8 = lbl_80386D30;
    lbl_80385BC4 = 0;
    for (i = 0; i < 10; i++) {
        *(s16 *)((u8 *)p + 0xEF0 + i * 2) = 1;
    }
    for (i = 0; i < 3; i++) {
        bac[i] = 0;
        c[i * 0x10] = 0;
        bb4[i] = 0;
        bbc[i] = 0;
    }
    fn_80135B44(p->stopwatch, lbl_80386D34, bbc, bb4, c, bac);
    fn_80135B70(p->stopwatch);
}

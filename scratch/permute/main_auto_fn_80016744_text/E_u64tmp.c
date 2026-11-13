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
extern __declspec(section ".sdata2") s32 lbl_80386CE0;
extern __declspec(section ".sdata2") s32 lbl_80386CE4;
extern __declspec(section ".sdata") u32 lbl_80385BA8;
extern __declspec(section ".sdata") s16 lbl_80385BAC[];
extern __declspec(section ".sdata") s16 lbl_80385BB4[];
extern __declspec(section ".sdata") s16 lbl_80385BBC[];
extern u64 fn_80135BAC(void *);

void fn_80016744(void) {
    s16 v[4];
    u64 t;
    *(u32 *)&v[0] = (u32)lbl_80386CE0;
    *(u32 *)&v[2] = (u32)lbl_80386CE4;
    t = fn_80135BAC(lbl_80299748.stopwatch);
    lbl_80385BA8 = (u32)t;
    lbl_80385BAC[0] = 0;
    lbl_80299748.smp[0][0].x = 0;
    lbl_80299748.smp[0][0].y = v[0];
    lbl_80385BBC[0] = 1;
    lbl_80385BB4[0] = 0;
    lbl_80299748.cnt[0][0] = v[0];
    lbl_80385BAC[1] = 0;
    lbl_80299748.smp[1][0].x = 0;
    lbl_80299748.smp[1][0].y = v[1];
    lbl_80385BBC[1] = 1;
    lbl_80385BB4[1] = 0;
    lbl_80299748.cnt[1][0] = v[1];
    lbl_80385BAC[2] = 0;
    lbl_80299748.smp[2][0].x = 0;
    lbl_80299748.smp[2][0].y = v[2];
    lbl_80385BBC[2] = 1;
    lbl_80385BB4[2] = 0;
    lbl_80299748.cnt[2][0] = v[2];
}

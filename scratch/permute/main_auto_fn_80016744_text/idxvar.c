#include "types.h"
typedef struct { s16 x; s16 y; } Sample;
typedef struct { u8 pad0[0x260]; u8 stopwatch[0x24]; u8 pad284[0xC]; s16 cnt[3][0x10]; Sample smp[3][0x100]; s16 en[10]; } Blob;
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
    s32 i;
    s16 *cp;
    Sample *sp;
    *(u32 *)&v[0] = (u32)lbl_80386CE0;
    *(u32 *)&v[2] = (u32)lbl_80386CE4;

    lbl_80385BA8 = (u32)fn_80135BAC(lbl_80299748.stopwatch);

    for (i = 0; i < 3; i++) {
        cp = (s16 *)((u8 *)&lbl_80299748 + 0x290) + i * 0x10;
        sp = (Sample *)((u8 *)&lbl_80299748 + 0x2F0) + i * 0x100;
        lbl_80385BAC[i] = 0;
        sp->x = 0;
        sp->y = v[i];
        lbl_80385BBC[i] = 1;
        lbl_80385BB4[i] = 0;
        *cp = v[i];
    }
}

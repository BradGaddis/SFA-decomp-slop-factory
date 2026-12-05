#include "types.h"

typedef struct {
    s64 a;
    s64 b;
} U2;

typedef struct {
    u8 b[0x112];
} Fmt;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 arr[60];
    U2 v0;
    U2 v1;
    U2 v2;
    s64 k138;
    s64 k140;
    s64 k148;
    s64 k150;
    s64 k158;
    s64 k160;
    s64 k168;
    s64 k170;
    s64 lastTime;
    s64 accum;
    s64 mx;
    s32 c190;
    s32 c194;
    s32 c198;
    s32 c19C;
    s32 c1A0;
    s32 c1A4;
    s32 c1A8;
    s32 c1AC;
    s32 c1B0;
    s32 c1B4;
    s32 c1B8;
} S;

extern u8 lbl_8021A7C0[];
extern s32 lbl_8037EEF0[];
extern void *memset(void *, int, u32);
extern char *fn_801FA8E4(char *, const char *);
extern u32 strlen(const char *);

void fn_801DC930(S *th, s32 arg1) {
    Fmt buf;
    u32 *g = (u32 *) lbl_8037EEF0;

    memset(th, 0, 0x1C0);
    th->f00 = 1;
    th->f04 = 0;
    th->f08 = 0;
    th->f0C = 1;
    th->f10 = 10;
    memset(th->arr, 0, 0xF0);
    th->f14 = 0;
    th->c19C++;
    th->v0.a = 0;
    th->v0.b = 1;
    th->v1.a = 0;
    th->v1.b = 1;
    th->v2.a = 0;
    th->v2.b = 1;
    th->k138 = 0x412B;
    th->k140 = 1000000;
    th->k148 = 200000;
    th->k150 = 1000000;
    th->k158 = -0x412B;
    th->k160 = 1000000;
    th->k168 = -0x412B;
    th->k170 = 1000000;
    th->lastTime = -1;
    th->accum = 0;
    th->mx = 0;
    th->c190 = 0;
    th->c194 = 0;
    th->c198 = 0;
    th->c19C = 0;
    th->c1A0 = 0;
    th->c1A4 = 0;
    th->c1A8 = 0;
    th->c1AC = 0;
    th->c1B0 = 0;
    th->c1B4 = 0;
    th->c1B8 = 0;
    *(Fmt *) &buf = *(Fmt *) lbl_8021A7C0;
    if (g[1] != 0) {
        memset((void *) g[1], 0, g[0]);
        g[3] = g[1];
        fn_801FA8E4((char *) g[3], (char *) &buf);
        g[3] += strlen((char *) &buf);
        g[2] = g[3];
    }
}

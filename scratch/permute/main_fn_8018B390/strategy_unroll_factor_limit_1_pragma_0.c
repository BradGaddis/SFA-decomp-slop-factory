#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    s32 id;         /* 0x00 */
    u8 pad0[4];     /* 0x04 */
    u32 key;        /* 0x08 */
    u8 pad1[4];     /* 0x0C */
    f32 f10;        /* 0x10 */
    u8 pad2[0x14];
} Voice;

typedef struct {
    u8 f0;          /* 0x00 */
    u8 pad0[0x13];
    f32 f14;        /* 0x14 */
    u8 pad1[4];
    f32 f1C;        /* 0x1C */
    u8 pad2[8];
    f32 f28;        /* 0x28 */
    u32 key;        /* 0x2C */
    u8 pad3[0x18];
} VoiceRec;         /* 0x48 */

typedef struct {
    f32 f0;         /* 0x00 */
    s32 f4;         /* 0x04 */
    s32 f8;         /* 0x08 */
    Voice *fC;      /* 0x0C */
} Emitter;          /* 0x10 */

extern Emitter lbl_80325948[];
__declspec(section ".data") extern u32 lbl_80301848[];
__declspec(section ".data") extern VoiceRec lbl_802FD048[];

extern s32 fn_8018CCF4(u32 key);
extern s32 fn_801944B8(void *arg0, VoiceRec *arg1);
extern s32 fn_8018CE38(u32 key, s32 start);
extern void fn_80194548(Voice *v);

void fn_8018B390(s32 arg0) {
    Emitter *e;
    Voice *v;
    VoiceRec *r;
    f32 f;
    s32 i;
    s32 idx;
    s32 prev;

    for (i = 0; i < 0x100; i++) {
        e = &lbl_80325948[i];
        if (e->f4 <= 0) {
            continue;
        }
        v = e->fC;
        if (v == NULL) {
            continue;
        }
        f = (f32) arg0 * e->f0 + v->f10;
        prev = v->id;
        if ((prev >= 0) && (prev < 0x100) && (lbl_80301848[prev] != 0U) && (prev == fn_8018CCF4(v->key))) {
            r = &lbl_802FD048[prev];
            r->f28 = f;
            v->f10 = f;
            fn_801944B8(v, r);
            idx = fn_8018CE38(v->key, prev + 1);
            if (idx >= 0) {
                lbl_802FD048[idx].f28 = f;
            }
        }
        e->f4 -= arg0;
        if ((e->f4 <= 0) && (e->f8 != 0)) {
            v = e->fC;
            prev = v->id;
            if ((prev >= 0) && (prev < 0x100) && (lbl_80301848[prev] != 0U)) {
                r = &lbl_802FD048[prev];
                r->f0 = 4;
                r->f1C = r->f14;
            }
            fn_80194548(v);
            idx = fn_8018CE38(lbl_802FD048[prev].key, prev + 1);
            if ((idx >= 0) && (idx >= 0) && (idx < 0x100) && (lbl_80301848[idx] != 0U)) {
                lbl_802FD048[idx].f0 = 4;
                lbl_802FD048[idx].f1C = lbl_802FD048[idx].f14;
            }
        }
    }
}

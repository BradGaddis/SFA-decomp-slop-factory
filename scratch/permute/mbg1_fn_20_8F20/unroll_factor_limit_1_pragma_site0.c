#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct {
    u8 pad0;
    s16 buf84AC[1]; /* 0x84AC */
    u8 pad1[0x84CC - 0x84AE];
    f32 f84CC; /* 0x84CC */
    s8 f84D0;  /* 0x84D0 */
    u8 pad2[3];
    f32 f84D4; /* 0x84D4 */
} State;

extern u8 lbl_20_bss_18[];
extern u8 lbl_20_data_B388[];
extern u8 lbl_20_rodata_E8[];

extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern void fn_20_8A00(void);
extern void fn_20_8D00(s32, void *);

void fn_20_8F20(u16 arg0) {
    State *s = (State *) lbl_20_bss_18;
    u8 *g = lbl_20_bss_18;
    u8 *d = lbl_20_data_B388;
    u8 *r = lbl_20_rodata_E8;
    s16 *src = s->buf84AC;
    s32 v4ac;
    f32 v;
    f32 sum;
    s32 n;
    u32 i;
    s32 irq;

    if (arg0 == 0) {
        if (s->f84D0 == 0) {
            s->f84D0 = 1;
            s->f84CC = *(f32 *) (r + 0x70);
        }
        irq = OSDisableInterrupts();
        v4ac = *(s32 *) (d + 0x4AC);
        if (v4ac < 0x460) {
            v = ((*(f32 *) (r + 0x78) * (f32) (u32) (0x460 - v4ac)) + *(f32 *) (r + 0x74)) / *(f32 *) (r + 0x74) * (f32) *(s32 *) (d + 0x3B4);
            s->f84D4 = v;
            if (v > *(f64 *) (r + 0x80)) {
                s->f84D4 = *(f32 *) (r + 0x88);
            }
        } else if (v4ac > 0x690) {
            s->f84D4 = (f32) *(s32 *) (d + 0x3B4) * (*(f32 *) (r + 0x74) / (f32) (u32) ((v4ac - 0x690) * 5 + 0x690));
        } else {
            s->f84D4 = (f32) *(s32 *) (d + 0x3B4);
        }
        sum = s->f84CC + s->f84D4;
        s->f84CC = sum;
        n = (s32) sum;
        s->f84CC = sum - (f32) (u32) n;
        fn_20_8D00(n, src);
        if (n != 0) {
            for (i = 0; i < (u32) n; i++) {
                s32 w;
                if (*(s32 *) (d + 0x4AC) == 0x2000) {
                    break;
                }
                w = *(s32 *) (d + 0x4A8);
                ((s16 *) (g + 0x44A8))[w] = src[i];
                *(s32 *) (d + 0x4A8) = w + 1;
                if (w + 1 == 0x2000) {
                    *(s32 *) (d + 0x4A8) = 0;
                }
                *(s32 *) (d + 0x4AC) = *(s32 *) (d + 0x4AC) + 1;
            }
        }
        OSRestoreInterrupts(irq);
    } else {
        fn_20_8A00();
    }
}

#include "types.h"

typedef struct Ctrl {
    u8  pad0[0x04];
    s32 state;      /* 0x04 */
    void *unk8;     /* 0x08 */
    u8  padC[0x02];
    s8  mode;       /* 0x0e */
    u8  padF[0x39];
    void *src48;    /* 0x48 */
    s32 unk4c;      /* 0x4c */
    u8  pad50[0x0c];
    u8  *buf;       /* 0x5c */
    s32 unk60;      /* 0x60 */
    s32 unk64;      /* 0x64 */
    s32 unk68;      /* 0x68 */
    s32 unk6c;      /* 0x6c */
    s32 unk70;      /* 0x70 */
    u8  pad74[0x04];
    void (*fn78)(s32, s32 *, s32 *, s32 *);  /* 0x78 */
    s32 arg7c;      /* 0x7c */
    void (*fn80)(s32, s32, s32);             /* 0x80 */
    s32 arg84;      /* 0x84 */
    u8  pad88[0x08];
    s32 out90;      /* 0x90 */
    s32 out94;      /* 0x94 */
} Ctrl;

s32 fn_801A4ADC(void *);

void fn_801992CC(Ctrl *p)
{
    u8 *src;
    s32 count;
    s16 *d1;
    s32 i;
    s16 *d0;

    src = (u8 *) p->src48;
    if (p->state == 1) {
        if (fn_801A4ADC(p->unk8) == 0) {
            p->fn78(p->arg7c, &p->unk68, &p->unk6c, &p->unk70);
            count = p->unk60 - p->unk68;
            if (count > p->unk6c) {
                count = p->unk6c;
            }
            if (count > p->unk4c) {
                count = p->unk4c;
            }
            d0 = (s16 *) (p->buf + p->unk68 * 2);
            if (p->mode == 2) {
                d1 = (s16 *) (p->buf + (p->unk64 + p->unk68) * 2);
                for (i = 0; i < count; i++) {
                    d0[i] = src[i * 4] | (src[i * 4 + 2] << 8);
                    d1[i] = src[i * 4 + 1] | (src[i * 4 + 3] << 8);
                }
            } else {
                for (i = 0; i < count; i++) {
                    d0[i] = src[i * 2] | (src[i * 2 + 1] << 8);
                }
            }
            p->out90 = count;
            p->out94 = p->mode * (count * 2);
            p->state = 2;
        }
    }
    if (p->state == 2) {
        p->fn80(p->arg84, p->out94, p->out90);
        p->state = 3;
    }
}

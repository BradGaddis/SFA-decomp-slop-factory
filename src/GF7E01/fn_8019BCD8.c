#include "types.h"

typedef struct Ctrl {
    u8  pad0[0x04];
    s32 state;      /* 0x04 */
    void *unk8;     /* 0x08 */
    u8  padC[0x34];
    s32 len;        /* 0x40 */
    s32 unk44;      /* 0x44 */
    u8  pad48[0x08];
    s32 unk50;      /* 0x50 */
    s32 unk54;      /* 0x54 */
    s32 unk58;      /* 0x58 */
    s16 *buf;       /* 0x5c */
    u8  pad60[0x08];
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
    u8  pad98[0x44];
    u32 flagdc;     /* 0xdc */
} Ctrl;

typedef struct Stream {
    u8  pad0[0x10];
    s32 count;      /* 0x10 */
    s32 unk14;      /* 0x14 */
    s32 unk18;      /* 0x18 */
    s32 unk1c;      /* 0x1c */
    s16 *srcA;      /* 0x20 */
    s16 *srcB;      /* 0x24 */
    u8  pad28[0x14];
} Stream;

extern void (*lbl_8034C560)(Ctrl *, s16, s16 *, s16 *);

void fn_8019C048(Ctrl *);
void fn_801A48D4(Stream *);
s32  fn_801A4ADC(Stream *);
s32  fn_801A49CC(Stream *);
void fn_801A49D4(Stream *);
void fn_8019DBD0(void);
void fn_8019DBB0(void);

void fn_8019BCD8(Ctrl *p)
{
    s32 unk44;
    s32 len;
    s32 pos;
    s16 *buf;
    s32 n;
    s32 c54;
    s32 c58;
    s32 tmp;
    s32 i;
    s32 idx;
    s32 r;
    s32 c50;
    s32 val;
    s16 *d;
    s16 *s;

    if (p->state == 1) {
        if (fn_801A4ADC((Stream *) p->unk8) == 0) {
            p->fn78(p->arg7c, &p->unk68, &p->unk6c, &p->unk70);
            fn_8019C048(p);
            p->state = 2;
        }
    }
    if (p->state == 2) {
        fn_801A48D4((Stream *) p->unk8);
        if (fn_801A4ADC((Stream *) p->unk8) == 3) {
            if (p->flagdc != 0) {
                Stream *st = (Stream *) p->unk8;
                fn_8019DBD0();
                i = 0;
                idx = 0;
                while (i < (st->count << 5)) {
                    s16 *v = (s16 *) ((u8 *) st->srcA + idx);
                    lbl_8034C560(p, *v, v, (s16 *) ((u8 *) st->srcB + idx));
                    idx += 2;
                    i++;
                }
                fn_8019DBB0();
            }
            c58 = p->unk58;
            tmp = p->unk70 + (c58 - 1);
            c54 = p->unk54;
            pos = p->unk68;
            buf = p->buf;
            len = p->len;
            unk44 = p->unk44;
            n = (c58 - 1) - (tmp % c58);
            r = fn_801A49CC((Stream *) p->unk8);
            c50 = p->unk50;
            val = (r * c58) / c50;
            if ((tmp / c58) * c50 <= r) {
                val -= n;
            }
            p->out90 = val;
            pos += val;
            p->out94 = r * c54;
            if (pos >= len) {
                pos -= len;
                if (p->unk50 == 2 || p->flagdc != 0) {
                    d = buf;
                    s = buf + len;
                    for (i = pos; i != 0; i--) {
                        *d++ = *s++;
                    }
                    s = buf + (unk44 + len);
                    d = buf + unk44;
                    for (i = pos; i != 0; i--) {
                        *d++ = *s++;
                    }
                } else {
                    s = buf + len;
                    for (i = pos; i != 0; i--) {
                        *buf++ = *s++;
                    }
                }
            }
            fn_801A49D4((Stream *) p->unk8);
            p->fn80(p->arg84, p->out94, p->out90);
            p->state = 3;
        }
    }
}

#include "types.h"

typedef struct {
    f32 f;
    s16 h;
    u8 pad[0x42];
} TmpF;

extern u8 lbl_80328460[];
extern u8 lbl_80216390[];
extern const f32 lbl_8038B04C;

extern s32 fn_80194654(s32, s32, s32, s32);
extern s32 fn_80194BD4(s32, s32, s32);
extern s32 fn_801949DC(s32, s32, s32);
extern void fn_8018CEDC(u8 *, ...);
extern void fn_8018CE8C(u8 *, ...);
extern u32 fn_80146244(u32, u32, u32);
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32);
extern s32 fn_8018A130(s16, TmpF *);
extern void fn_80191B34(u32, u32, s32, s32, s32, s32, u32, u32, u32, u32);
extern void fn_80148934(u32, u32);
extern void fn_80148980(u32, u8 *);
extern void fn_80148814(u32, u32);
extern void fn_80148B34(u32, u16 *);
extern void fn_80148A90(u32, u8 *);

u32 fn_8018F87C(s32 arg0, s32 arg1, u32 arg2)
{
    u8 *ent;
    u8 *fmt;
    u8 *ep;
    u8 *e12;
    u8 *e34;
    u8 *p;
    s32 len;
    s32 i;
    s32 saved;
    u32 r22;
    u32 r24;
    u32 r23;
    s32 t5;
    s32 t6;
    s32 t7;
    u32 v;
    u32 prod;
    u32 a;
    u32 b;
    u16 dims[8];
    TmpF tmp;

    ent = lbl_80328460 + arg0 * 0x114;
    fmt = lbl_80216390;
    len = arg1;
    t7 = 0;

    *(s32 *)(ent + 0x94) = fn_80194654(len, 1, 0, 1);
    if (*(s32 *)(ent + 0x94) < 0) {
        fn_8018CEDC(fmt + 0x154, len);
        return 0x80000000U;
    }

    arg1 = arg2;
    while (fn_80194BD4(*(u32 *)(ent + 0x94), arg1, 1) < 0) {
    }

    while (fn_801949DC(*(u32 *)(ent + 0x94), *(u32 *)(ent + 0xa0), 0x20) < 0) {
    }

    p = (u8 *)*(u32 *)(ent + 0xa0);
    a = *(u32 *)(p + 0x00);
    b = *(u32 *)(p + 0x04);
    *(u32 *)(ent + 0x2c) = a;
    *(u32 *)(ent + 0x30) = b;
    a = *(u32 *)(p + 0x08);
    b = *(u32 *)(p + 0x0c);
    *(u32 *)(ent + 0x34) = a;
    *(u32 *)(ent + 0x38) = b;
    a = *(u32 *)(p + 0x10);
    b = *(u32 *)(p + 0x14);
    *(u32 *)(ent + 0x3c) = a;
    *(u32 *)(ent + 0x40) = b;
    a = *(u32 *)(p + 0x18);
    b = *(u32 *)(p + 0x1c);
    *(u32 *)(ent + 0x44) = a;
    *(u32 *)(ent + 0x48) = b;

    if (*(u16 *)(ent + 0x30) != 0x66) {
        fn_8018CEDC(fmt + 0x178, *(u16 *)(ent + 0x30));
        return 0x80000000U;
    }

    if ((s8)*(u8 *)(ent + 0x48) == 0) {
        while (fn_801949DC(*(u32 *)(ent + 0x94), *(u32 *)(ent + 0xa0),
                           (s8)*(u8 *)(ent + 0x47) * 0x60) < 0) {
        }
    }

    ep = ent;
    e34 = ent + 0x34;
    e12 = ent + 0x12;
    for (i = 0; i < (s32)(s8)*(u8 *)(ent + 0x47); i++) {
        if ((s8)*(u8 *)(ent + 0x48) == 0) {
            if ((s8)*(u8 *)(ent + 0x47) == 1) {
                r24 = *(u32 *)(ent + 0xa4) * 2 + 2;
                r23 = *(u32 *)(ent + 0xac) * 2 - 1;
                *(u32 *)(ent + 0xc0) =
                    (*(u32 *)(ent + 0xa4) + (s32)*(u32 *)(ent + 0x9c) / 2) * 2;
            } else if (i == 0) {
                r24 = *(u32 *)(ent + 0xa4) * 2 + 2;
                *(u32 *)(ent + 0xc0) =
                    (*(u32 *)(ent + 0xa4) + (s32)*(u32 *)(ent + 0x9c) / 4) * 2;
                r23 = *(u32 *)(ent + 0xa8) * 2 - 1;
            } else {
                r24 = *(u32 *)(ent + 0xa8) * 2 + 2;
                r23 = *(u32 *)(ent + 0xac) * 2 - 1;
            }
        } else {
            if ((s8)*(u8 *)(ent + 0x47) == 1) {
                r24 = *(u32 *)(ent + 0xa4) >> 1;
                r23 = (*(u32 *)(ent + 0xac) >> 1) - 1;
                *(u32 *)(ent + 0xc0) =
                    (*(u32 *)(ent + 0xa4) + (s32)*(u32 *)(ent + 0x9c) / 2) >> 1;
            } else if (i == 0) {
                r24 = *(u32 *)(ent + 0xa4) >> 1;
                r23 = (*(u32 *)(ent + 0xa8) >> 1) - 1;
                *(u32 *)(ent + 0xc0) =
                    (*(u32 *)(ent + 0xa4) + (s32)*(u32 *)(ent + 0x9c) / 4) >> 1;
            } else {
                r24 = *(u32 *)(ent + 0xa8) >> 1;
                r23 = (*(u32 *)(ent + 0xac) >> 1) - 1;
            }
        }

        saved = OSDisableInterrupts();
        *(u32 *)(ep + 0x4c) = fn_80146244(0x1f, 0, 0);
        if (*(u32 *)(ep + 0x4c) != 0) {
            *(s16 *)e12 = (s16)(s8)*e34;
            if (fn_8018A130(*(s16 *)(ent + 0x12), &tmp) != 0) {
                return 0x80000000U;
            }
            if ((s8)*(u8 *)(ent + 0x47) == 2) {
                if (i == 0) {
                    r22 = (s8)*(u8 *)(ent + 0x46) + *(u32 *)(ent + 0xd8) - 0x40;
                } else {
                    r22 = (s8)*(u8 *)(ent + 0x46) + *(u32 *)(ent + 0xd8) + 0x3f;
                }
            } else {
                r22 = (s8)*(u8 *)(ent + 0x46) + *(u32 *)(ent + 0xd8);
            }
            t5 = (s32)((f32)(s8)*(u8 *)(ent + 0x35) * tmp.f *
                       *(f32 *)(ent + 0xdc) * *(f32 *)(ent + 0xd4) *
                       lbl_8038B04C) - 0x388;
            if ((s8)*(u8 *)(ent + 0x36) == 1) {
                t6 = (s32)((f32)(s8)*(u8 *)(ent + 0x37) * tmp.f *
                           *(f32 *)(ent + 0xdc) * *(f32 *)(ent + 0xd4) *
                           lbl_8038B04C) - 0x388;
                t7 = -0x388;
            } else if ((s8)*(u8 *)(ent + 0x36) == 2) {
                t7 = (s32)((f32)(s8)*(u8 *)(ent + 0x37) * tmp.f *
                           *(f32 *)(ent + 0xdc) * *(f32 *)(ent + 0xd4) *
                           lbl_8038B04C) - 0x388;
                t6 = -0x388;
            } else {
                t6 = -0x388;
                t7 = -0x388;
            }

            fn_80191B34(*(u32 *)(ep + 0x4c), 0, t5, t6, t7, tmp.h + r22 - 0x40,
                        0x7f, 0, 0, 1);

            p = (u8 *)*(u32 *)(ent + 0xa0) + i * 0x60;
            if (*(u32 *)(ent + 0x3c) != 0xffffffffU) {
                *(u32 *)(ent + 0x0c) = *(u32 *)(ent + 0x3c);
                *(u32 *)(ent + 0xec) = arg2;
                *(u32 *)(ent + 0xc4) =
                    (*(u16 *)(p + 0x14) << 16) + *(u16 *)(p + 0x16);
                if ((s8)*(u8 *)(ent + 0x47) == 2) {
                    *(u32 *)(ent + 0x00) = *(u32 *)(ent + 0xc4);
                }
                if ((s8)*(u8 *)(ent + 0x47) == 1) {
                    *(u32 *)(ent + 0x00) = *(u32 *)(ent + 0xc4) >> 1;
                }
            } else {
                *(u32 *)(ent + 0xec) = arg2;
                *(u32 *)(ent + 0x0c) = *(u32 *)(ent + 0x3c);
                *(u32 *)(ent + 0x00) =
                    (*(u32 *)(p + 0x04) >> 1) * (s8)*(u8 *)(ent + 0x47);
            }

            *(u32 *)(ent + 0xf8) = 0;
            *(u32 *)(ent + 0x100) = 0;
            *(u32 *)(ent + 0xfc) = 0;
            fn_8018CE8C(fmt + 0x194,
                        *(u32 *)(ent + 0x0c) * (s8)*(u8 *)(ent + 0x47),
                        *(u32 *)(ent + 0x0c) / *(u16 *)(ent + 0x32));
            fn_8018CE8C(fmt + 0x1bc, *(u32 *)(ent + 0xc4),
                        *(u32 *)(ent + 0x00));

            v = *(u32 *)(p + 0x08);
            *(u32 *)(ent + 0x04) = v;
            *(u16 *)(ent + 0x14) = (s8)*(u8 *)(ent + 0x35);
            *(u16 *)(ent + 0x16) = r22;
            *(u16 *)(p + 0x0c) = 1;
            *(u16 *)(p + 0x0e) = 0;
            *(u16 *)(p + 0x10) = r24 >> 16;
            *(u16 *)(p + 0x12) = r24;
            *(u16 *)(p + 0x14) = r23 >> 16;
            *(u16 *)(p + 0x16) = r23;
            *(u16 *)(p + 0x18) = r24 >> 16;
            *(u16 *)(p + 0x1a) = r24;

            prod = __mulhwu(*(u32 *)(p + 0x08) << 16, 0x10624dd3U);
            dims[2] = 0;
            dims[3] = 0;
            dims[4] = 0;
            dims[5] = 0;
            dims[6] = 0;
            dims[0] = (u16)(prod >> 27);
            dims[1] = (u16)(prod >> 11);

            fn_80148934(*(u32 *)(ep + 0x4c), 1);
            fn_80148980(*(u32 *)(ep + 0x4c), p + 0x0c);
            fn_80148814(*(u32 *)(ep + 0x4c), 1);
            fn_80148B34(*(u32 *)(ep + 0x4c), dims);
            fn_80148A90(*(u32 *)(ep + 0x4c), p + 0x1c);
        }
        OSRestoreInterrupts(saved);
        ep += 4;
    }

    if ((s8)*(u8 *)(ent + 0x48) == 0) {
        *(u32 *)(ent + 0xbc) = *(u32 *)(ent + 0xa4) * 2 + 2;
    } else {
        *(u32 *)(ent + 0xbc) = *(u32 *)(ent + 0xa4) >> 1;
    }
    return 0;
}

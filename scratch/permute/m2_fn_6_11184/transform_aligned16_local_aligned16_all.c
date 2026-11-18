typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

extern u8 lbl_802995E0[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D20[];
extern u8 lbl_80385C90[];
extern u8 lbl_80385120_8; /* lbl_80385120 + 0x8 */
extern u8 lbl_6_data_B90[];
extern u8 lbl_6_data_B9C[];

extern s32 fn_8001CAB4(s32);
extern s32 fn_8001C924(s32);
extern void fn_8001D904(void);
extern void fn_801FA8E4(u8 *, s32);

#define I(o, off) (*(s32 *)((u8 *)(o) + (off)))
#define U(o, off) (*(u32 *)((u8 *)(o) + (off)))
#define H(o, off) (*(u16 *)((u8 *)(o) + (off)))
#define B(o, off) (*(u8 *)((u8 *)(o) + (off)))
#define SB(o, off) (*(s8 *)((u8 *)(o) + (off)))

void fn_6_11184(u8 *o)
{
    u8 *q;
    u8 __attribute__((aligned(16))) t;
    s32 __attribute__((aligned(16))) n;
    u8 __attribute__((aligned(16))) mode;

    q = (u8 *)fn_8001CAB4(SB(o, 0x2fd));
    B(lbl_80385C90, 1) = B(lbl_802995E0, 0x1d);
    fn_8001D904();
    n = B(o, 0x300);
    B(lbl_802995E0, 0x17) = n;
    B(lbl_802995E0, 0x18) = B(o, 0x303);
    mode = B(o, 0x303);
    t = *(u32 *)(lbl_6_data_B9C + SB(q, 0x10) * 4);
    B(lbl_802A2B60, 0x120) = t;
    B(lbl_802A2B60, 0x124) = t == 2 ? 2 : 0;
    B(lbl_802A2B60, 0x121) = SB(q, 0x17) == 0;
    B(lbl_802A2B60, 0x122) = SB(q, 0x15) == 0;
    B(lbl_802A2B60, 0x123) = SB(q, 0x16) == 0;
    B(lbl_802A2B60, 0x125) = B(q, 0x18);
    B(lbl_802A2B60, 0x126) = (s8) mode == 0;
    switch (n) {
    case 0:
    default:
        if (B(o, 0x301) == 0) {
            t = B(lbl_802995E0, 0x18);
            B(lbl_80385C90, 0) = t;
            B(lbl_802A2D20, 0) = *(&lbl_80385120_8 + t);
            I(lbl_802995E0, 0x24) = 0;
            B(q, 0x11) = t;
            I(lbl_802995E0, 0x28) = 0;
            H(q, 0x60) = 0;
            H(lbl_802995E0, 0x40) = 0;
        } else {
            I(lbl_802995E0, 0x24) = (s8) * (u8 *)(lbl_6_data_B90 + SB(q, 0x13));
            B(lbl_802A2D20, 0) = B(q, 0x12);
            B(lbl_80385C90, 0) = B(q, 0x11);
            I(lbl_802995E0, 0x28) = I(q, 0x2c);
            H(lbl_802995E0, 0x40) = H(q, 0x60);
        }
        break;
    case 1:
        t = *(u8 *)(lbl_6_data_B90 + B(o, 0x302));
        I(lbl_802995E0, 0x24) = (s8)t;
        B(lbl_80385C90, 0) = mode;
        B(lbl_802A2D20, 0) = *(&lbl_80385120_8 + (u8) mode);
        break;
    case 2:
        I(lbl_802995E0, 0x24) = 0;
        B(lbl_80385C90, 0) = mode;
        B(lbl_802A2D20, 0) = *(&lbl_80385120_8 + (u8) mode);
        I(lbl_802995E0, 0x28) = 0;
        H(lbl_802995E0, 0x40) = 0;
        B(q, 0x6d) = 1;
        break;
    }
    fn_801FA8E4(o + 0x306, fn_8001C924(SB(o, 0x2fd)));
}

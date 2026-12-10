typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

extern u8 *lbl_7_bss_10;
extern u8 lbl_7_data_71C[];
extern u8 lbl_7_data_73C[];

extern s32 fn_8009F818(s32, s32);
extern u32 fn_8009F84C(void);
extern void *fn_8015FFD4(u32);
extern void fn_8017AF20(s32, u32, u32, u32);
extern s32 fn_8009F928(s32);
extern void fn_8018CF2C(s32, s32, void *);
extern void fn_8_7CDC(void *, u32);
extern s32 fn_8_68C8(s32);
extern void fn_8_4D70(void *);
extern void fn_8_4E04(s32);
extern void fn_8_4E54(s32, s32);
extern void fn_80177F4C(void *, s32);
extern void fn_80160030(u32);
extern void fn_800B0340(s32, u32, u32, u32);
extern s32 fn_80017B64(void);
extern void fn_800A7208(s32);
extern void fn_800A16B4(s32);
extern void fn_800A6ECC(s32);
extern void fn_800A8D5C(void *);
extern void *fn_800C3A04(void *);
extern void fn_800C3E38(s32);
extern void fn_7_84D0(void);

s32 fn_7_7D94(s32 arg0) {
    struct { u32 sp8; void *spC; u32 pad[8]; } stk;
    u8 *base;
    s32 tmp31;
    s32 tmp28;
    u32 count;
    u32 i;
    u32 off;

    switch (arg0) {
    case 1: goto case1;
    case 0: goto case0;
    default: goto ret;
    }
case0:
    {
                base = lbl_7_bss_10;
                tmp31 = *(s32 *)(base + 0x48);
                tmp28 = fn_8009F818(tmp31, 0);
                count = fn_8009F84C();
                *(u32 *)(base + 0x2D8) = (u32)fn_8015FFD4(count << 2);
                i = 0;
                off = 0;
                while (i < count) {
                    s8 b = *(s8 *)(base + 0x22E);
                    *(u32 *)(*(u8 **)(base + 0x2D8) + off) = (u32)((s32)b + 0x10010000);
                    fn_8017AF20(fn_8009F818(tmp28, (s32)i), (u32)((s32)*(s8 *)(base + 0x22E) + 0x10010000), 1U, 0xFAU);
                    *(u8 *)(base + 0x22E) = (u8)(*(u8 *)(base + 0x22E) + 1);
                    off += 4;
                    i++;
                }
                tmp28 = fn_8009F818(tmp31, 1);
                count = fn_8009F84C();
                i = 0;
                while (i < count) {
                    s8 b = *(s8 *)(base + 0x22F);
                    fn_8017AF20(fn_8009F818(tmp28, (s32)i), (u32)((s32)b + 0x10020000), 1U, 0xFAU);
                    *(u8 *)(base + 0x22F) = (u8)(*(u8 *)(base + 0x22F) + 1);
                    i++;
                }
                tmp28 = fn_8009F818(tmp31, 2);
                if ((u32)tmp28 > 1U) {
                    count = fn_8009F84C();
                    i = 0;
                    while (i < count) {
                        fn_8017AF20(fn_8009F818(tmp28, (s32)i), 0U, 0U, 0xFAU);
                        i++;
                    }
                }
    }
    goto ret;

case1:
    {
        u8 *bss;
        s32 r31v;
        s32 r29v;
        s32 r27v;
        u32 n;
        void *p;

        r31v = fn_8009F928(*(s32 *)(lbl_7_bss_10 + 0x48));
        r29v = fn_8009F818(*(s32 *)(lbl_7_bss_10 + 0x48), 1);
        fn_8018CF2C(fn_8009F818(*(s32 *)(lbl_7_bss_10 + 0x48), 0), r29v, &stk.sp8);
        *(u32 *)(lbl_7_bss_10 + 0x40) = (u32)fn_8015FFD4(0x5000U);
        fn_8_7CDC(*(void **)(lbl_7_bss_10 + 0x40), 0x5000U);

        bss = lbl_7_bss_10;
        *(s32 *)(bss + 0x2D4) = fn_8009F818(*(s32 *)(bss + 0x48), 2);
        r27v = fn_8_68C8(*(s32 *)(bss + 0x2D4));
        fn_8_4D70((void *)fn_7_84D0);
        fn_8_4E04(r27v);
        *(s32 *)(bss + 0x2D0) = r27v;
        fn_8_4E54(*(s32 *)(bss + 0x2D0), *(s32 *)(bss + 0x2D8));

        {
            s8 aa = *(s8 *)(bss + 0xAA);
            if (aa == 2) {
                *(void **)(bss + 0x2E0) = &lbl_7_data_73C;
            } else if (aa < 2) {
                if (aa >= 1) {
                    *(void **)(bss + 0x2E0) = &lbl_7_data_71C;
                }
            }
        }

        *(s32 *)(lbl_7_bss_10 + 0x210) = fn_8009F818(*(s32 *)(lbl_7_bss_10 + 0x48), 3);

        if (*(s8 *)(lbl_7_bss_10 + 0xAA) == 2) {
            s32 tmp;
            s32 r29b;
            u32 n2;

            *(s32 *)(lbl_7_bss_10 + 0x2FC) = fn_8009F818(*(s32 *)(lbl_7_bss_10 + 0x48), 4);
            fn_80177F4C(&stk.spC, fn_8009F818(*(s32 *)(lbl_7_bss_10 + 0x2FC), 0));
            tmp = (s32)*(u16 *)((u8 *)stk.spC + 2) >> 1;
            r29b = fn_8009F818(*(s32 *)(lbl_7_bss_10 + 0x2FC), 0);
            n = (u32)(tmp << 7);
            n2 = (u32)(tmp << 1);
            p = fn_8015FFD4(n);
            *(u32 *)(lbl_7_bss_10 + 0x204) = (u32)p;
            if (p != 0) {
                void *q = fn_8015FFD4(n);
                *(u32 *)(lbl_7_bss_10 + 0x208) = (u32)q;
                if (q == 0) {
                    fn_80160030(*(u32 *)(lbl_7_bss_10 + 0x204));
                } else {
                    void *r = fn_8015FFD4(n2 << 5);
                    *(u32 *)(lbl_7_bss_10 + 0x200) = (u32)r;
                    if (r == 0) {
                        fn_80160030(*(u32 *)(lbl_7_bss_10 + 0x204));
                        fn_80160030(*(u32 *)(lbl_7_bss_10 + 0x208));
                    } else {
                        fn_800B0340(r29b, *(u32 *)(lbl_7_bss_10 + 0x208), *(u32 *)(lbl_7_bss_10 + 0x204), *(u32 *)(lbl_7_bss_10 + 0x200));
                    }
                }
            }
        }

        fn_800A7208((r31v + (fn_80017B64() + 0x1F)) & 0xFFFFFFE0);
        *(s32 *)(lbl_7_bss_10 + 0xAC) = 0;
        *(s32 *)(lbl_7_bss_10 + 0xC8) = 0;
        fn_800A16B4(0);
        fn_800A6ECC(0);
        fn_800A8D5C((void *)0);
        if (*(void **)(lbl_7_bss_10 + 0x58) == (void *)0) {
            *(void **)(lbl_7_bss_10 + 0x58) = fn_800C3A04(lbl_7_bss_10);
            fn_800C3E38(*(s32 *)(lbl_7_bss_10 + 0x58));
        }
        *(s8 *)(lbl_7_bss_10 + 0xA9) = 1;
    }

ret:
    return 0;
}
#include "types.h"

extern void fn_801E4588(void *);
extern void fn_801E0D0C(void *);
extern void fn_801E1178(u32);
extern void fn_801A8644(void *);
extern void fn_801E088C(u32);
extern s32 fn_801D71A0(u32);
extern void fn_801E3E14(s32);
extern void fn_801E0538(const u8 *, ...);
extern void fn_801E5BFC(void *);
extern void *fn_801E420C(void);
extern void *memset(void *, s32, u32);
extern u8 lbl_8021B234[];
extern u8 lbl_8021B254[];
extern u8 lbl_802981A8[];

void fn_801E1238(u8 *p) {
    s32 i;
    s32 off;
    u32 v;

    if (p != 0) {
        fn_801E4588(p);
        *(s32 *) (p + 4) = 0;
        fn_801E0D0C(p);
        v = *(u32 *) (p + 0xAC);
        if (v != 0) {
            fn_801E1178(v);
        }
        v = *(u32 *) (p + 0x4C);
        if (v != 0) {
            fn_801A8644((void *) v);
        }
        v = *(u32 *) (p + 0x44);
        if (v != 0) {
            fn_801E088C(v);
        }
        if (*(u32 *) (p + 0x1D4) != 0) {
            void **obj = *(void ***) (p + 0x1D4);
            (*(void (**)(void *)) ((u8 *) *obj + 0xC))(obj);
        }
        if (*(u32 *) (p + 0x1F4) != 0) {
            void **obj = *(void ***) (p + 0x1F4);
            (*(void (**)(void *)) ((u8 *) *obj + 0xC))(obj);
        }
        if ((*(u32 *) (p + 0x40) != 0) && (fn_801D71A0(*(u32 *) (p + 0x40)) != 0)) {
            fn_801E3E14(-0x132);
            fn_801E0538(lbl_8021B234);
        }
        fn_801E5BFC(p + 0x294);
        i = 0;
        do {
            off = ((0x1F - i) * 4) + 0x214;
            v = *(u32 *) (p + off);
            if (v != 0) {
                if (*(u32 *) (p + 0x200) == 0) {
                    u8 *o = fn_801E420C();
                    (*(void (**)(void *, u32)) ((u8 *) o + 0x2C))(*(void **) (o + 0x30), v);
                }
                *(s32 *) (p + 0x210) -= 1;
                *(u32 *) (p + off) = 0;
            }
            i++;
        } while (i < 0x20);
        if (*(s32 *) (p + 0x210) != 0) {
            fn_801E0538(lbl_8021B254);
        }
        memset(p, 0, 0x2B8);
        *(s32 *) (p + 4) = 0;
        *(u8 **) p = lbl_802981A8;
    }
}

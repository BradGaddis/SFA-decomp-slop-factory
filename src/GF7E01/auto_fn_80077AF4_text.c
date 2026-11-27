#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct { f32 x; f32 y; f32 z; } Vec3;
typedef struct { s16 x; s16 y; s16 z; } ShortVec;

__declspec(section ".data") extern u8 lbl_8022BB20[];
__declspec(section ".data") extern u8 lbl_8022BFB0[];
__declspec(section ".data") extern u8 lbl_802A2B60[];
extern u32 lbl_80385B14;

extern void fn_800134B4(void *, void *, void *);
extern void fn_80013454(void *, void *, void *);
extern void fn_800139B8(void *, void *, u32, u32);
extern void fn_8001295C(void *, void *, u32);
extern u32 fn_800335CC(void *, void *, void *, void *, u32);
extern u32 fn_8005DF68(s8, void *, void *, void *, u32);

void fn_80077AF4(u32 arg0) {
    Vec3 sp28;
    Vec3 sp1C;
    ShortVec sp8;
    Vec3 sp10;
    f32 sp58[11];
    u32 g;
    f32 sp34[9];
    u8 *table;
    s8 b1FA;
    s8 b200;
    u16 id;
    u32 r7;

  b1FA = *(s8 *)(g + 0x1fa);
     g = arg0;
    if ((u32)lbl_80385B14 == (u32)b1FA) {
        fn_800134B4(&sp58, (void *)(*(u32 *)(g + 0x32c) + 0xb88), (void *)(g + 0x2a4));
        table = (u8 *)&lbl_8022BB20 + 0x20;
        b200 = *(s8 *)(g + 0x200);
        if ((*(u32 *)(table + b200 * 0x24) & 0x10) != 0) {
            fn_80013454(&sp10, &lbl_8022BFB0, (void *)(*(u32 *)(g + 0x32c) + 0xb88));
            fn_80013454(&sp10, &sp10, (void *)(g + 0x2a4));
            sp28.x = sp10.x;
            sp28.y = sp10.y;
            sp28.z = sp10.z;
            sp8.x = *(s16 *)(g + 0x154) + *(s16 *)(g + 0x1e6);
            sp8.y = *(s16 *)(g + 0x156) + *(s16 *)(g + 0x1e8);
            sp8.z = 0;
            fn_8001295C(&sp34, &sp8, 4);
            sp1C.x = sp34[6];
            sp1C.y = sp34[7];
            sp1C.z = sp34[8];
        } else {
            sp10.x = *(f32 *)(g + 0x13c);
            sp10.y = sp58[10];
            sp10.z = *(f32 *)(g + 0x144);
            sp28.x = sp10.x;
            sp28.y = sp10.y;
            sp28.z = sp10.z;
            fn_800139B8(&sp58, (void *)(g + 0x1e0), 4, 0);
            sp1C.x = sp58[6];
            sp1C.y = sp58[7];
            sp1C.z = sp58[8];
        }
        if ((s8)*(u8 *)(g + 0x1fe) < 0x13) {
            if ((*(u32 *)(table + (*(s8 *)(g + 0x200)) * 0x24) & 1) != 0) {
                id = *(u16 *)(g + 0x24e);
                if (id < 0x3200) {
                    r7 = *(u8 *)((u8 *)&lbl_8022BB20 + (*(s8 *)(g + 0x200)) * 0x24 + 0xa);
                } else if (id < 0x6400) {
                    r7 = 1;
                } else if (id < 0x9600) {
                    r7 = 2;
                } else {
                    r7 = 3;
                }
            } else {
                r7 = *(u8 *)((u8 *)&lbl_8022BB20 + (*(s8 *)(g + 0x200)) * 0x24 + 0xa);
            }
            fn_800335CC((void *)g, (void *)(g + 0x368), &sp28, &sp1C, r7);
        }
    } else if ((u8)lbl_802A2B60[0x13d] == 1) {
        if (*(u32 *)(g + 0x104) != 0) {
            sp28.x = *(f32 *)(g + 0x80);
            sp28.y = *(f32 *)(g + 0x84);
            sp28.z = *(f32 *)(g + 0x88);
            fn_8005DF68(b1FA, (void *)(g + 0x80), (void *)(*(u32 *)(g + 0x104) + 0xe0), (void *)g, 0);
        }
    }
}

#include "types.h"

typedef struct {
    u32 w0;
    u32 w1;
} Blk8;

typedef struct {
    u32 a;
    u32 b;
} Pair;

typedef struct {
    Blk8 e[10];
} Blk80;

typedef struct {
    Blk8 e[24];
    u32 tail;
} Blk196;

extern void fn_801EF0B0(void *, void *, s32);

extern u8 lbl_6_bss_264[];
extern u8 lbl_6_bss_418[];

void fn_6_D610(u8 *src) {
    u8 *dst = lbl_6_bss_264;
    *(u8 **) (lbl_6_bss_418 + 0) = src;
    *(Pair *) (dst + 0x00) = *(Pair *) (src + 0x00);
    *(Pair *) (dst + 0x08) = *(Pair *) (src + 0x08);
    *(u8 *) (dst + 0x10) = *(u8 *) (src + 0x10);
    *(u8 *) (dst + 0x11) = *(u8 *) (src + 0x11);
    *(u8 *) (dst + 0x12) = *(u8 *) (src + 0x12);
    *(u8 *) (dst + 0x13) = *(u8 *) (src + 0x13);
    *(u8 *) (dst + 0x14) = *(u8 *) (src + 0x14);
    fn_801EF0B0(dst + 0x15, src + 0x15, 4);
    *(Pair *) (dst + 0x1a) = *(Pair *) (src + 0x1a);
    *(Pair *) (dst + 0x22) = *(Pair *) (src + 0x22);
    *(u16 *) (dst + 0x2a) = *(u16 *) (src + 0x2a);
    *(u32 *) (dst + 0x2c) = *(u32 *) (src + 0x2c);
    *(u32 *) (dst + 0x30) = *(u32 *) (src + 0x30);
    *(u32 *) (dst + 0x34) = *(u32 *) (src + 0x34);
    *(Pair *) (dst + 0x38) = *(Pair *) (src + 0x38);
    *(Pair *) (dst + 0x40) = *(Pair *) (src + 0x40);
    *(Pair *) (dst + 0x48) = *(Pair *) (src + 0x48);
    *(Pair *) (dst + 0x50) = *(Pair *) (src + 0x50);
    *(Pair *) (dst + 0x58) = *(Pair *) (src + 0x58);
    *(u16 *) (dst + 0x60) = *(u16 *) (src + 0x60);
    *(u16 *) (dst + 0x62) = *(u16 *) (src + 0x62);
    *(u16 *) (dst + 0x64) = *(u16 *) (src + 0x64);
    *(u16 *) (dst + 0x66) = *(u16 *) (src + 0x66);
    *(u32 *) (dst + 0x68) = *(u32 *) (src + 0x68);
    *(u8 *) (dst + 0x6c) = *(u8 *) (src + 0x6c);
    *(u8 *) (dst + 0x6d) = *(u8 *) (src + 0x6d);
    *(s16 *) (dst + 0x6e) = *(s16 *) (src + 0x6e);
    *(u32 *) (dst + 0x70) = *(u32 *) (src + 0x70);
    *(u32 *) (dst + 0x74) = *(u32 *) (src + 0x74);
    *(Blk80 *) (dst + 0x78) = *(Blk80 *) (src + 0x78);
    *(Pair *) (dst + 0xc8) = *(Pair *) (src + 0xc8);
    *(Pair *) (dst + 0xd0) = *(Pair *) (src + 0xd0);
    *(Pair *) (dst + 0xd8) = *(Pair *) (src + 0xd8);
    *(Pair *) (dst + 0xe0) = *(Pair *) (src + 0xe0);
    *(Pair *) (dst + 0xe8) = *(Pair *) (src + 0xe8);
    *(Blk196 *) (dst + 0xf0) = *(Blk196 *) (src + 0xf0);
}

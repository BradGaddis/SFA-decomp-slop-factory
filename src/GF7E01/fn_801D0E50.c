#include "types.h"

void *fn_801D6574(void);

/*
 * Copy one record out of the source object into the packet buffer that the
 * helper above hands back.  The destination is re-read through the out
 * parameter for every store, which is what the retail code does.
 */
#define DST(k) (*(u32 *)(*(u8 **)out + (k)))
#define SRC(k) (*(u32 *)(src + (k)))
#define SRC16(k) (*(s16 *)(src + (k)))
#define SRC8(k) (*(u8 *)(src + (k)))

void fn_801D0E50(u8 *self, u8 *src, u8 **out) {
    u8 *work;
    u32 *pkt;

    work = *(u8 **)(self + 0x1FB8);
    pkt = fn_801D6574();
    *out = (u8 *)pkt + 8;
    pkt[0] = 1;
    *(u32 *)(work + 0x70) = (u32)src;

    DST(0x00) = SRC(0x58);
    DST(0x04) = SRC(0x5C);
    DST(0x08) = SRC(0x60);
    DST(0x0C) = SRC(0x64);
    DST(0x10) = SRC(0x70);
    DST(0x14) = SRC(0x38);
    DST(0x18) = SRC(0x3C);
    DST(0x1C) = *(u32 *)(self + 0x38);
    DST(0x20) = SRC(0x08);
    DST(0x24) = SRC(0x40);
    DST(0x28) = SRC(0x44);
    DST(0x2C) = SRC(0x48);
    DST(0x30) = SRC(0x4C);
    DST(0x34) = SRC(0x50);
    DST(0x38) = SRC(0x54);
    DST(0x3C) = SRC(0x98);
    DST(0x40) = SRC(0x9C);
    if (*(s32 *)(src + 0x98) == 0) {
        DST(0x48) = 2;
    } else {
        DST(0x48) = 1;
    }
    *(u64 *)(*(u8 **)out + 0x50) = *(u64 *)(src + 0xD8);
    DST(0x58) = SRC(0x90);
    DST(0x5C) = SRC(0x94);
    DST(0x60) = SRC(0xA0);
    DST(0x64) = SRC(0xA4);
    *(s16 *)(*(u8 **)out + 0x68) = SRC16(0xA8);
    *(s16 *)(*(u8 **)out + 0x6A) = SRC16(0xAA);
    *(u8 *)(*(u8 **)out + 0x6C) = SRC8(0xAD);
    *(u8 *)(*(u8 **)out + 0x6D) = SRC8(0xAE);
    *(u8 *)(*(u8 **)out + 0x6E) = SRC8(0xAF);
    *(u8 *)(*(u8 **)out + 0x6F) = SRC8(0xB1);
    *(u8 *)(*(u8 **)out + 0x70) = SRC8(0xB2);
    *(u8 *)(*(u8 **)out + 0x71) = SRC8(0xB3);
    *(u8 *)(*(u8 **)out + 0x72) = SRC8(0xB4);
    *(u8 *)(*(u8 **)out + 0x73) = SRC8(0xB5);
    *(u8 *)(*(u8 **)out + 0x74) = SRC8(0xB6);
    *(u8 *)(*(u8 **)out + 0x75) = SRC8(0xB7);
    *(u8 *)(*(u8 **)out + 0x76) = SRC8(0xB8);
    *(u8 *)(*(u8 **)out + 0x77) = SRC8(0xB9);
    *(u8 *)(*(u8 **)out + 0x78) = SRC8(0xBA);
    *(u8 *)(*(u8 **)out + 0x79) = SRC8(0xBB);
    *(u8 *)(*(u8 **)out + 0x7A) = SRC8(0xBC);
}

#include "types.h"

typedef struct {
    u32 count; /* 0x0 */
    u32 value; /* 0x4 */
    u8 *ptr;   /* 0x8 */
} BitReader;

__declspec(section ".data") extern BitReader lbl_20_bss_8;

static inline u32 getbit(BitReader *br) {
    u32 bit;

    if (br->count == 0) {
        br->value = *br->ptr;
        br->ptr = br->ptr + 1;
        br->count = 8;
    }
    bit = br->value & 0x80;
    br->value <<= 1;
    br->count--;
    return bit;
}

static inline u32 readcode(BitReader *br, u32 n) {
    u32 code = 0;
    u32 i;

    for (i = 0; i < n; i++) {
        if (br->count == 0) {
            u8 *p = br->ptr;
            br->value = *p++;
            br->ptr = p;
            br->count = 8;
        }
        code <<= 1;
        if (br->value & 0x80) {
            code |= 1;
        }
        br->value <<= 1;
        br->count--;
    }
    return code;
}

void fn_20_1A0(u8 *src, u8 *dst, s32 n, s32 seed, s32 len, u32 poly) {
    BitReader *br = &lbl_20_bss_8;
    u8 buf[0x150];
    u8 *out = dst;
    u8 *q;
    u8 *p;
    u8 t;
    u32 i;
    u32 j;
    s32 sum = seed;
    u32 crc;

    for (i = 0; i < 0x100; i += 8) {
        q = src + i;
        q[0] += sum;
        sum = q[0];
        q[1] += sum;
        sum = q[1];
        q[2] += sum;
        sum = q[2];
        q[3] += sum;
        sum = q[3];
        q[4] += sum;
        sum = q[4];
        q[5] += sum;
        sum = q[5];
        q[6] += sum;
        sum = q[6];
        q[7] += sum;
        sum = q[7];
    }

    for (i = 0; i < 0x80; i += 8) {
        q = src + i;
        for (j = 0; j < 8; j++) {
            t = q[j];
            q[j] = src[0xFF - (i + j)];
            src[0xFF - (i + j)] = t;
        }
    }

    for (i = 0; i < 0x149; i++) {
        buf[i] = src[i];
    }

    br->ptr = src + 0x100;
    br->count = 0;

    do {
        if (readcode(br, 1) == 1) {
            *dst++ = buf[readcode(br, 8) + 0x49];
        } else if (readcode(br, 1) == 1) {
            *dst++ = buf[readcode(br, 6) + 9];
        } else if (readcode(br, 1) == 1) {
            *dst++ = buf[readcode(br, 3) + 1];
        } else {
            *dst++ = buf[0];
        }
    } while (--n);

    crc = 0;
    p = out;
    for (i = 0; i < (u32) len; i++) {
        crc ^= *p;
        for (j = 0; j < 8; j++) {
            if (crc & 1) {
                crc >>= 1;
                crc ^= poly;
            } else {
                crc >>= 1;
            }
        }
        p++;
    }
    out[len - 1] = (u8) (crc >> 8);
    out[len - 2] = (u8) crc;
}

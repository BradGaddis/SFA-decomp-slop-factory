#include "types.h"

extern void fn_8018CEDC(const char *, ...);
extern void fn_8018D5FC(s32, u16 *, u16 *);

__declspec(section ".data") extern M2C_UNK lbl_80216038;
__declspec(section ".data") extern s32 lbl_80327A60[];
__declspec(section ".data") extern u8 lbl_80305948[];

u32 fn_8018D354(u32 arg0, u32 arg1, u32 arg2) {
    u8 *adv;
    s32 *slot;
    s32 acc;
    s32 off;
    void *temp_r27;
    s32 j;
    s32 i;
    const char *fmt = (const char *)&lbl_80216038;
    u8 *p = (u8 *)arg0;

    if ((s32)p[0] != 0x43 || (s32)p[2] != 0x44) {
        fn_8018CEDC(fmt + 0x5C, (s32)arg1);
        return 0x8000001CU;
    }
    if (*(u16 *)(p + 4) != 0x110) {
        fn_8018CEDC(fmt + 0x88, (s32)arg1);
        return 0x8000001CU;
    }
    slot = lbl_80327A60;
    for (i = 0; i < 0x80; i++) {
        if (slot[0] == -1) {
            *(s32 *)((u8 *)lbl_80327A60 + i * 0xC) = (s32)*(s16 *)(p + 6);
            slot = (s32 *)((u8 *)lbl_80327A60 + i * 0xC);
            slot[1] = (s32)arg1;
            slot[2] = (s32)arg0;
            *(u16 *)arg2 = (u16)i;
            break;
        }
        slot += 3;
    }
    if (i == 0x80) {
        fn_8018CEDC(fmt + 0xF8);
        return 0x8000001AU;
    }
    adv = p + 0x10;
    j = 0;
    acc = j;
    off = j;
    for (j = 0; j < (s32)*(u16 *)(p + 8); j++) {
        *(u32 *)((u8 *)lbl_80305948 + (((u16 *)arg2)[0] << 0xA) + off) = (u32)(adv + acc);
        temp_r27 = *(void **)((u8 *)lbl_80305948 + (((u16 *)arg2)[0] << 0xA) + off);
        if ((s32)p[3] == 0x70) {
            fn_8018D5FC((s32)arg1 + *(s32 *)temp_r27, (u16 *)temp_r27 + 0x30, (u16 *)temp_r27 + 0x31);
            temp_r27 = *(void **)((u8 *)lbl_80305948 + (((u16 *)arg2)[0] << 0xA) + off);
            fn_8018D5FC((s32)arg1 + *(s32 *)temp_r27, (u16 *)temp_r27 + 0x34, (u16 *)temp_r27 + 0x35);
            temp_r27 = *(void **)((u8 *)lbl_80305948 + (((u16 *)arg2)[0] << 0xA) + off);
            fn_8018D5FC((s32)arg1 + *(s32 *)temp_r27, (u16 *)temp_r27 + 0x32, (u16 *)temp_r27 + 0x33);
        }
        acc += 0xB0;
        {
            u8 *q = *(u8 **)((u8 *)lbl_80305948 + (((u16 *)arg2)[0] << 0xA) + off);
            q[6] = (u8)(s32)((f32)q[6] * *(f32 *)(q + 0x34));
        }
        {
            u8 *q = *(u8 **)((u8 *)lbl_80305948 + (((u16 *)arg2)[0] << 0xA) + off);
            s16 *r = (s16 *)q;
            r[2] = (s16)(s32)((f32)r[2] * *(f32 *)((u8 *)r + 0x30));
        }
        off += 4;
    }
    p[3] = 0x50;
    return 0U;
}

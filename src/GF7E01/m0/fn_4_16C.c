#include "types.h"

__declspec(section ".data") extern u8 lbl_802A2E54[];
__declspec(section ".data") extern u8 lbl_802A2B60[];
__declspec(section ".data") extern u8 lbl_4_bss_0[];
__declspec(section ".data") extern u8 lbl_4_data_0[];
__declspec(section ".rodata") extern const u8 lbl_4_rodata_70[4];
__declspec(section ".rodata") extern volatile const f32 lbl_4_rodata_74;
__declspec(section ".rodata") extern volatile const f32 lbl_4_rodata_78;
__declspec(section ".rodata") extern const f32 lbl_4_rodata_7C;
__declspec(section ".rodata") extern const f64 lbl_4_rodata_80;
extern f32 lbl_80385B08;

extern u32 fn_8001DBB8(u32);
extern void *memset(void *, int, u32);

s32 fn_4_16C(void) {
    s32 score[4];
    s32 rank[4];
    s8 flag[4];
    s8 cnt[4];
    s32 i;
    s32 j;
    s32 n;
    s32 *p;
    u8 *pb;
    s32 *ps;

    ps = score;
    pb = lbl_4_bss_0;
    score[0] = 0;
    score[1] = 0;
    score[2] = 0;
    score[3] = 0;
    *(u32 *)cnt = *(const u32 *)lbl_4_rodata_70;
    n = 0;
    for (i = 0; i < 4; i++) {
        flag[i] = 0;
        if (lbl_802A2B60[0x152] & (1 << i)) {
            if (*(s8 *)(lbl_802A2B60 + i * 0x48 + 0x15) <= 0) {
                if (lbl_802A2E54[0] & 1) {
                    if (*(s16 *)(lbl_802A2B60 + i * 0x48 + 0x18) <= 0) {
                        continue;
                    }
                } else {
                    if (*(s16 *)(lbl_802A2B60 + i * 0x48 + 0x1C) <= 0) {
                        continue;
                    }
                }
                if (fn_8001DBB8(i) == 0) {
                    continue;
                }
            }
            {
                u32 idx = *(lbl_802A2E54 + i + 0x14);
                if ((s8)cnt[idx] == 0) {
                    n++;
                }
                flag[i] = 1;
                cnt[idx] = cnt[idx] + 1;
                score[idx] += *(u16 *)(lbl_802A2E54 + i * 0x74 + 0x28);
                *(f32 *)(lbl_802A2E54 + i * 4 + 0x18) = *(f32 *)(lbl_802A2B60 + 0x160);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_802A2B60[0x152] & (1 << i)) {
            *(u16 *)(lbl_802A2B60 + i * 0x48 + 0x24) =
                (u16)score[*(lbl_802A2E54 + i + 0x14)];
        }
    }
    if (*(lbl_802A2E54 + 1) & 1) {
        for (i = 0; i < 4; i++) {
            if (lbl_802A2B60[0x152] & (1 << i)) {
                if ((s32)(*(lbl_802A2E54 + 3) -
                          *(s16 *)(lbl_802A2B60 + i * 0x48 + 0x24)) <= 1) {
                    *(u8 *)(lbl_802A2B60 + i * 0x48 + 0x17) = 1;
                }
            }
        }
    }
    if (*(lbl_802A2E54 + 1) & 4) {
        score[0] = 0;
        score[1] = 0;
        score[2] = 0;
        score[3] = 0;
        for (i = 0; i < 4; i++) {
            if (lbl_802A2B60[0x152] & (1 << i)) {
                s32 v = (s32)(lbl_4_rodata_78 *
                                  *(f32 *)(lbl_802A2E54 + i * 4 + 0x18) +
                              lbl_4_rodata_74) +
                        *(u16 *)(lbl_802A2E54 + i * 0x74 + 0x28);
                if (flag[i]) {
                    v += 1000;
                }
                j = *(lbl_802A2E54 + i + 0x14);
                if (score[j] < v) {
                    score[j] = v;
                }
            }
        }
    }
    if ((s8)*(lbl_802A2E54 + 5) == 7) {
        if (pb[0x264] != *(lbl_802A2E54 + 8)) {
            pb[0x264] = *(lbl_802A2E54 + 8);
            if (pb[0x265] >= 6) {
                pb[0x265] = 5;
            }
            *(f32 *)(pb + 0x260) = lbl_4_rodata_7C;
            *(f32 *)(lbl_802A2B60 + 0x164) =
                (f32)lbl_4_data_0[pb[0x265]];
            pb[0x265] = pb[0x265] + 1;
        }
        score[0] = 0;
        score[1] = 0;
        score[2] = 0;
        score[3] = 0;
        for (i = 0; i < 4; i++) {
            if (lbl_802A2B60[0x152] & (1 << i)) {
                if (i == *(lbl_802A2E54 + 8)) {
                    *(u16 *)(lbl_802A2B60 + i * 0x48 + 0x24) = 1;
                    *(f32 *)(lbl_802A2E54 + i * 0x74 + 0x98) =
                        *(f32 *)(lbl_802A2E54 + i * 0x74 + 0x98) + lbl_80385B08;
                    score[*(lbl_802A2E54 + i + 0x14)] += 0x2A30;
                } else {
                    *(u16 *)(lbl_802A2B60 + i * 0x48 + 0x24) = 0;
                    score[*(lbl_802A2E54 + i + 0x14)] +=
                        (s32) * (f32 *)(lbl_802A2E54 + i * 0x74 + 0x98);
                }
            }
        }
    }
    memset(rank, 0, 0x10);
    p = ps;
    for (j = 0; j < 4; j++, p++) {
        for (i = 0; i < 4; i++) {
            if (*p > score[i]) {
                rank[i] = rank[i] + 1;
            }
        }
    }
    {
        s32 order = 0;
        for (j = 0; j < 4; j++) {
            s32 hit = 0;
            for (i = 0; i < 4; i++) {
                if (rank[i] == j) {
                    rank[i] = order;
                    hit = 1;
                }
            }
            if (hit) {
                order++;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_802A2B60[0x152] & (1 << i)) {
            *(lbl_802A2E54 + i + 0x10) =
                (u8)rank[*(lbl_802A2E54 + i + 0x14)];
        }
    }
    return n;
}

#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    u32 pool;
};

extern void fn_801F75F0(const char *fmt, ...);
extern void fn_801F7510(void *f, const char *fmt, ...);
extern void abort(void);
extern M2C_UNK __files;
extern u32 lbl_8_bss_10;
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18;
extern u32 lbl_8_bss_1C;
extern u32 lbl_8_bss_20;
extern Blk **lbl_8_bss_24;
extern Blk *lbl_8_bss_28;
extern Blk *lbl_8_bss_2C;
extern u32 lbl_8_bss_30;
extern u32 lbl_8_bss_34;
extern char lbl_8_rodata_284[];
extern char lbl_8_rodata_2A0[];
extern char lbl_8_rodata_2D0[];
extern char lbl_8_rodata_304[];
extern char lbl_8_rodata_330[];
extern char lbl_8_rodata_364[];
extern char lbl_8_rodata_B70[];

static inline void lwfree(void *ptr)
{
    Blk *b;
    u32 idx;
    u32 size;
    u32 end;
    u32 limit;

    if (ptr == NULL) {
        return;
    }
    b = (Blk *)((u8 *)ptr - 16);
    if (((u32)b & 0xf) != 0) {
        fn_801F75F0(lbl_8_rodata_304, ptr);
        return;
    }
    if (b->pool != 0) {
        fn_801F75F0(lbl_8_rodata_330, b->pool, 0);
        return;
    }
    end = lbl_8_bss_10 + lbl_8_bss_14;
    if ((u32)ptr < lbl_8_bss_10 || (u32)ptr >= end) {
        fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10, ptr, end);
        return;
    }
    if (b->next != NULL) {
        b->next->prev = b->prev;
    }
    if (b->prev != NULL) {
        b->prev->next = b->next;
    }
    if (lbl_8_bss_2C == b) {
        lbl_8_bss_2C = b->prev;
    }
    limit = lbl_8_bss_34;
    idx = b->idx;
    size = (1u << (b->idx + lbl_8_bss_30 + 1)) + 16;
    if (idx >= limit) {
        size = ((idx + 0xf) & ~0xfu) + 16;
    }
    if ((Blk *)lbl_8_bss_18 == (Blk *)((u8 *)b + size)) {
        lbl_8_bss_18 = (u32)b;
        lbl_8_bss_1C += size;
        return;
    }
    if (idx >= limit) {
        if (lbl_8_bss_28 != NULL) {
            lbl_8_bss_28->next = b;
        }
        b->next = NULL;
        b->prev = lbl_8_bss_28;
        lbl_8_bss_28 = b;
    } else {
        b->prev = lbl_8_bss_24[b->idx];
        lbl_8_bss_24[b->idx] = b;
    }
}

void fn_8_3C03C(void *arg0, u32 arg1)
{
    Blk *var_r4;
    Blk *var_r8_2;
    Blk *old;
    Blk *newbuf;
    int *var_r3;
    Blk **var_r7;
    s32 var_r3_2;
    u32 var_r5;
    u32 var_r6;
    u32 var_r7_2;
    u32 var_r8;
    u32 var_ctr;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r5;
    u32 temp_r6;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r11;
    Blk *temp_r4;
    Blk *temp_r4_2;

    if (arg1 <= (u32)M2C_FIELD(arg0, u32 *, 0)) {
        goto block_77;
    }
    var_r8 = lbl_8_bss_30;
    var_r6 = 0;
    var_r7 = lbl_8_bss_24;
    var_ctr = lbl_8_bss_34;
    if ((u32)lbl_8_bss_34 <= 0U) {
        goto block_6;
    }
loop_2:
    var_r3 = (int *)*var_r7;
    var_r5 = 0;
    goto loop_4;
block_3:
    var_r3 = (int *)(*var_r3);
    var_r5 += 1;
loop_4:
    if (var_r3 != NULL) {
        goto block_3;
    }
    var_r7 += 1;
    temp_r3 = 1u << (var_r8 + 1);
    var_r8 += 1;
    var_r6 += (temp_r3 + 0x10) * var_r5;
    var_ctr -= 1;
    if (var_ctr != 0U) {
        goto loop_2;
    }
block_6:
    if (arg1 <= (u32)(var_r6 + lbl_8_bss_1C)) {
        goto block_8;
    }
    fn_801F7510((u8 *)&__files + 0xA0, lbl_8_rodata_B70);
    abort();
block_8:
    var_r3_2 = 0;
    temp_r5 = arg1 * 4;
    old = (Blk *)M2C_FIELD(arg0, Blk **, 8);
    if (temp_r5 != 0) {
        goto block_10;
    }
    fn_801F75F0(lbl_8_rodata_284);
    newbuf = NULL;
    goto block_46;
block_10:
    temp_r0 = (u32)(temp_r5 - 1) >> lbl_8_bss_30;
    if (temp_r0 != 0) {
        goto block_12;
    }
    goto block_14;
block_12:
    var_r3_2 = 0x1F - __cntlzw(temp_r0);
    if (var_r3_2 < (s32)lbl_8_bss_34) {
        goto block_14;
    }
    var_r3_2 = -1;
block_14:
    if (var_r3_2 == -1) {
        goto block_20;
    }
    var_r4 = lbl_8_bss_24[var_r3_2];
    if (var_r4 == NULL) {
        goto block_20;
    }
    if ((u32)var_r4 < lbl_8_bss_10) {
        goto block_18;
    }
    if ((u32)var_r4 < (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_19;
    }
block_18:
    fn_801F75F0(lbl_8_rodata_2A0);
    newbuf = NULL;
    goto block_46;
block_19:
    lbl_8_bss_24[var_r3_2] = var_r4->prev;
    goto block_40;
block_20:
    var_r4 = (Blk *)lbl_8_bss_18;
    var_r7_2 = 1u << (lbl_8_bss_30 + (var_r3_2 + 1));
    if (var_r3_2 != -1) {
        goto block_22;
    }
    var_r7_2 = (temp_r5 + 0xF) & 0xFFFFFFF0;
block_22:
    temp_r11 = var_r7_2 + 0x10;
    if (temp_r11 <= lbl_8_bss_1C) {
        goto block_38;
    }
    var_r8_2 = lbl_8_bss_28;
    goto loop_35;
block_24:
    temp_r7 = M2C_FIELD(var_r8_2, u32 *, 8);
    temp_r6 = (((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r11;
    if (temp_r6 != 0U) {
        goto block_32;
    }
    temp_r4 = M2C_FIELD(var_r8_2, Blk **, 4);
    if (temp_r4 == NULL) {
        goto block_27;
    }
    temp_r4->prev = M2C_FIELD(var_r8_2, Blk **, 0);
block_27:
    temp_r4_2 = M2C_FIELD(var_r8_2, Blk **, 0);
    if (temp_r4_2 == NULL) {
        goto block_29;
    }
    temp_r4_2->next = M2C_FIELD(var_r8_2, Blk **, 4);
block_29:
    if (lbl_8_bss_28 != var_r8_2) {
        goto block_31;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r8_2, Blk **, 0);
block_31:
    var_r4 = var_r8_2;
    goto block_36;
block_32:
    if (temp_r6 <= 0x10U) {
        goto block_34;
    }
    var_r4 = (Blk *)((u8 *)var_r8_2 + temp_r6);
    M2C_FIELD(var_r8_2, u32 *, 8) = temp_r7 - temp_r11;
    goto block_36;
block_34:
    var_r8_2 = M2C_FIELD(var_r8_2, Blk **, 0);
loop_35:
    if (var_r8_2 != NULL) {
        goto block_24;
    }
block_36:
    if (var_r8_2 != NULL) {
        goto block_40;
    }
    fn_801F75F0(lbl_8_rodata_2D0, temp_r5);
    newbuf = NULL;
    goto block_46;
block_38:
    temp_r7_2 = lbl_8_bss_1C - temp_r11;
    lbl_8_bss_1C = temp_r7_2;
    lbl_8_bss_18 += temp_r11;
block_40:
    if (var_r3_2 != -1) {
        goto block_42;
    }
    var_r4->idx = temp_r5;
    goto block_43;
block_42:
    var_r4->idx = var_r3_2;
block_43:
    var_r4->next = NULL;
    if (lbl_8_bss_2C == NULL) {
        goto block_45;
    }
    lbl_8_bss_2C->next = var_r4;
block_45:
    newbuf = var_r4 + 1;
    var_r4->prev = lbl_8_bss_2C;
    lbl_8_bss_2C = var_r4;
    var_r4->pool = 0;
block_46:
    M2C_FIELD(arg0, Blk **, 8) = newbuf;
    if (old == NULL) {
        goto block_77;
    }
    {
        u32 *src = (u32 *)old;
        u32 *dst = (u32 *)newbuf;
        u32 *end = src + M2C_FIELD(arg0, u32 *, 4);
        while (src < end) {
            *dst++ = *src++;
        }
    }
    lwfree(old);
block_77:
    M2C_FIELD(arg0, u32 *, 0) = arg1;
}
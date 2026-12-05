#include "types.h"

extern void fn_801F75F0(void *fmt, ...);
extern void fn_801F7510(void *file, void *fmt, ...);
extern void abort(void);

void fn_8_2710C(void *, void *, void *);
void fn_8_27174(void *, void *, void *);
void fn_8_271E0(void *, void *);
void fn_8_3B7D8(void *, void *, s32, void *, s32, void *);
void *fn_8_47CCC(s32, void *);
void fn_8_4AA88(void *, u32, s32);
void *fn_8_4AB4(u32);
void fn_8_4AFDC(void *, void *, void *, void *, void *);
void fn_8_4B2A8(void *, s32, s32, s32, s32);
void fn_8_7634(s32, void *);
void *memcpy(void *, const void *, u32);

extern u8 __files[];
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
extern u8 *lbl_8_bss_1C;
extern u8 *lbl_8_bss_24;
extern u8 *lbl_8_bss_28;
extern u32 lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_128C;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1334;
__declspec(section ".data") extern M2C_UNK lbl_8_data_1D68;
extern u8 lbl_8_rodata_304[];
extern u8 lbl_8_rodata_330[];
extern u8 lbl_8_rodata_364[];
extern u8 lbl_8_rodata_4F8[];
extern u8 lbl_8_rodata_644[];
extern u8 lbl_8_rodata_ADC[];

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

typedef struct Str Str;
struct Str {
    u32 len;
    u32 cap;
    u8 *data;
};

typedef struct Obj Obj;
struct Obj {
    void *vt;
    s32 f4;
    u8 f8;
    u8 pad9[3];
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    Str inner;
};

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
        fn_801F75F0(lbl_8_rodata_364);
        return;
    }
    if (b->next != NULL) {
        b->next->prev = b->prev;
    }
    if (b->prev != NULL) {
        b->prev->next = b->next;
    }
    if ((Blk *)lbl_8_bss_2C == b) {
        lbl_8_bss_2C = (u32)b->prev;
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
            ((Blk *)lbl_8_bss_28)->next = b;
        }
        b->next = NULL;
        b->prev = (Blk *)lbl_8_bss_28;
        lbl_8_bss_28 = (u8 *)b;
    } else {
        b->prev = ((Blk **)lbl_8_bss_24)[b->idx];
        ((Blk **)lbl_8_bss_24)[b->idx] = b;
    }
}

void fn_8_47400(s32 arg0, u8 *arg1) {
    u32 sp1C;
    u32 sp18;
    u32 sp14;
    u32 sp10;
    u32 spC;
    u32 sp8;
    Str sD;
    Str sC;
    Str sB;
    Str sA;
    u32 *sel;
    u32 n;
    Obj *obj;
    u8 *ptr;
    u8 *next;
    u8 **self;

    sD.cap = 0;
    sD.len = 0;
    sD.data = 0;
    sD.cap = 0;
    self = M2C_FIELD(arg1, u8 ***, 0x2C);
    for (ptr = (*(void *(**)(u8 **))((u8 *)(*self) + 0x28))(self); ptr != NULL; ptr = next) {
        sp1C = (u32)ptr;
        next = M2C_FIELD(ptr, u8 **, 0x14);
        fn_8_271E0(&sC, fn_8_47CCC(M2C_FIELD(arg1, s32 *, 0x28) + 0x150, &sp1C));
        fn_8_27174(&sB, next == NULL ? lbl_8_rodata_4F8 : lbl_8_rodata_644, &sC);
        fn_8_2710C(&sA, &sB, &sD);
        sp14 = -1U;
        if ((s32)sA.len < 0) {
            fn_801F7510(__files + 0xA0, lbl_8_rodata_ADC);
            abort();
        }
        sel = &sp14;
        sp18 = sA.len;
        if (sA.len < sp14) {
            sel = &sp18;
        }
        n = *sel;
        if ((u8 *)&sD == (u8 *)&sA) {
            fn_8_4B2A8(&sD, 0, 0, 0, 0);
            fn_8_4AA88(&sD, n, 1);
        } else {
            fn_8_4AA88(&sD, n, 0);
            memcpy(sD.data, sA.data, n);
        }
        if (sA.data != NULL) {
            lwfree(sA.data);
        }
        if (sB.data != NULL) {
            lwfree(sB.data);
        }
        if (sC.data != NULL) {
            lwfree(sC.data);
        }
    }
    obj = fn_8_4AB4(0x28);
    if (obj != 0) {
        obj->vt = &lbl_8_data_1334;
        obj->vt = &lbl_8_data_128C;
        obj->f4 = 0;
        obj->vt = &lbl_8_data_1D68;
        obj->f8 = 1;
        obj->fC = 0;
        obj->f10 = -1;
        obj->f14 = 0;
        obj->f18 = 0;
        obj->inner.cap = sD.cap;
        fn_8_3B7D8(&sp10, (u8 *)&obj->inner, 1, &lbl_8_data_1D68, 0, obj);
        *(u8 *)&sp8 = *(u8 *)&spC;
        fn_8_4AFDC((u8 *)&obj->inner, (void *)sD.data, (void *)(sD.data + sD.len), &sp10, &sp8);
    }
    fn_8_7634(arg0, obj);
    if (sD.data != NULL) {
        lwfree(sD.data);
    }
}

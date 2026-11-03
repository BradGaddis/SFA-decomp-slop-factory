#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

class VA217DC {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
};
class VB217DC {
public:
    virtual void v0(void *p);
    virtual void v1(void *p);
    virtual void v2(void *p);
    virtual void v3(void *p);
    virtual void v4(void *p);
    virtual void v5(void *p);
    virtual void v6(void *p);
    virtual void v7(void *p);
    virtual void v8(void *p);
    virtual void v9(void *p);
    virtual void v10(void *p);
    virtual void v11(void *p);
    virtual void v12(void *p);
    virtual void v13(void *p);
    virtual void v14(void *p);
    virtual void v15(void *p);
    virtual void v16(void *p);
    virtual void v17(void *p);
    virtual void v18(void *p);
    virtual void v19(void *p);
    virtual void v20(void *p);
    virtual void v21(void *p);
    virtual void v22(void *p);
    virtual void v23(void *p);
    virtual void v24(void *p);
    virtual void v25(void *p);
};

class Del217DC {
public:
    virtual ~Del217DC();
};

typedef struct R217DC R217DC;
struct R217DC { s32 cnt; };

typedef struct Sp217DC Sp217DC;
struct Sp217DC { Del217DC *ptr; R217DC *ref; };

typedef struct Src217DC Src217DC;
struct Src217DC { u32 pad0; u32 pad4; Sp217DC sp; };

struct B217DC {
    u32 vt;
    u8 pad[0x130];
    u32 m134;
    Src217DC *f138;
};

extern "C" {
extern void fn_801F75F0(const char *fmt, ...);
extern u32 lbl_8_bss_10[];
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18[];
extern u32 lbl_8_bss_1C[];
extern u32 lbl_8_bss_24[];
extern void *lbl_8_bss_28[];
extern void *lbl_8_bss_2C;
extern u32 lbl_8_bss_30[];
extern u32 lbl_8_bss_34;
extern char lbl_8_rodata_304[];
extern char lbl_8_rodata_330[];
extern char lbl_8_rodata_364[];
extern void fn_8_39790(void *a, void *b, void *c);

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
    end = lbl_8_bss_10[0] + lbl_8_bss_14;
    if ((u32)ptr < lbl_8_bss_10[0] || (u32)ptr >= end) {
        fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10[0], ptr, end);
        return;
    }
    if (b->next != NULL) {
        b->next->prev = b->prev;
    }
    if (b->prev != NULL) {
        b->prev->next = b->next;
    }
    if ((Blk *)lbl_8_bss_2C == b) {
        lbl_8_bss_2C = b->prev;
    }
    limit = lbl_8_bss_34;
    idx = b->idx;
    size = (1u << (b->idx + lbl_8_bss_30[0] + 1)) + 16;
    if (idx >= limit) {
        size = ((idx + 0xf) & ~0xfu) + 16;
    }
    if ((Blk *)lbl_8_bss_18[0] == (Blk *)((u8 *)b + size)) {
        lbl_8_bss_18[0] = (u32)b;
        lbl_8_bss_1C[0] += size;
        return;
    }
    if (idx >= limit) {
        if (lbl_8_bss_28[0] != NULL) {
            ((Blk *)lbl_8_bss_28[0])->next = b;
        }
        b->next = (Blk *)NULL;
        b->prev = (Blk *)lbl_8_bss_28[0];
        lbl_8_bss_28[0] = b;
    } else {
        b->prev = ((Blk **)lbl_8_bss_24[0])[b->idx];
        ((Blk **)lbl_8_bss_24[0])[b->idx] = b;
    }
}

static inline void sp_dtor(Sp217DC *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (R217DC *)NULL;
        p->ptr = (Del217DC *)NULL;
    }
}

void fn_8_217DC(B217DC *arg0)
{
    Sp217DC t;
    u32 qv;
    u32 out;
    ((VA217DC *)arg0)->v24();
    t = arg0->f138->sp;
    if (t.ref != NULL) {
        t.ref->cnt++;
    }
    qv = (u32)arg0->f138;
    fn_8_39790(&out, (void *)&arg0->m134, &qv);
    ((VB217DC *)t.ptr)->v18((void *)&arg0->m134);
    sp_dtor((Sp217DC *)(void *)&t);
}

}

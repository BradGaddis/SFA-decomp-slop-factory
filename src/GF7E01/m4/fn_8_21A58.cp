#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

class VA21A58 {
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
class VB21A58 {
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
};

class Del21A58 {
public:
    virtual ~Del21A58();
};

typedef struct R21A58 R21A58;
struct R21A58 { s32 cnt; };

typedef struct Sp21A58 Sp21A58;
struct Sp21A58 { Del21A58 *ptr; R21A58 *ref; };

typedef struct Src21A58 Src21A58;
struct Src21A58 { u32 pad0; u32 pad4; Sp21A58 sp; };

struct B21A58 {
    u32 vt;
    u8 pad[0x130];
    u32 m134;
    Src21A58 *f138;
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

static inline void sp_dtor(Sp21A58 *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (R21A58 *)NULL;
        p->ptr = (Del21A58 *)NULL;
    }
}

void fn_8_21A58(B21A58 *arg0)
{
    Sp21A58 t;
    u32 qv;
    u32 out;
    ((VA21A58 *)arg0)->v24();
    t = arg0->f138->sp;
    if (t.ref != NULL) {
        t.ref->cnt++;
    }
    qv = (u32)arg0->f138;
    fn_8_39790(&out, (void *)&arg0->m134, &qv);
    ((VB21A58 *)t.ptr)->v17((void *)&arg0->m134);
    sp_dtor((Sp21A58 *)(void *)&t);
}

}

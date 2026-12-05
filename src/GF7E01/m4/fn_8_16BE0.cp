#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

class Cmd {
public:
    virtual ~Cmd();
    virtual void v1();
};

class CUnit {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(void *a, void *b);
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
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41(void *a);
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
};

extern "C" void fn_801F75F0(const char *fmt, ...);
extern u32 lbl_8_bss_10;
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18;
extern u32 lbl_8_bss_1C;
extern u32 lbl_8_bss_20;
extern void **lbl_8_bss_24;
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
extern u32 lbl_8_bss_30;
extern u32 lbl_8_bss_34;
extern char lbl_8_rodata_304[];
extern char lbl_8_rodata_330[];
extern char lbl_8_rodata_364[];
extern char lbl_8_data_1124[];
extern char lbl_8_data_11E4[];
extern char lbl_8_data_128C[];
extern char lbl_8_data_1334[];
extern char lbl_8_data_1A6C[];
extern "C" void *fn_8_4AB4(u32 size);
extern "C" void fn_8_3C03C(void *a, s32 b, void *c, u8 d, void *e, s32 f);
extern "C" void fn_8_3B7DC(void *v, u32 *pos, u32 n, u32 *val);
extern "C" void fn_8_7634(void *out, void *obj);
extern "C" void fn_8_3C618(void *a, void *b);
extern "C" void fn_8_4131C(void *out, void *map, void *key, void *val);

static inline void lwfree(void *ptr)
{
    Blk *b;
    u32 idx;
    u32 size;
    u32 end;
    u32 limit;
    if (ptr == 0) {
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
    if (b->next != 0) {
        b->next->prev = b->prev;
    }
    if (b->prev != 0) {
        b->prev->next = b->next;
    }
    if ((Blk *)lbl_8_bss_2C == b) {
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
        if (lbl_8_bss_28 != 0) {
            ((Blk *)lbl_8_bss_28)->next = b;
        }
        b->next = 0;
        b->prev = (Blk *)lbl_8_bss_28;
        lbl_8_bss_28 = b;
    } else {
        b->prev = ((Blk **)lbl_8_bss_24)[b->idx];
        ((Blk **)lbl_8_bss_24)[b->idx] = b;
    }
}

class Sp {
public:
    Cmd *obj;
    u32 *ctrl;
    Sp() { }
};

static inline void sp_release(Sp *p)
{
    Cmd *o;
    if (p->ctrl != 0) {
        if ((*p->ctrl -= 1) == 0) {
            lwfree(p->ctrl);
            o = p->obj;
            delete o;
        }
        p->ctrl = 0;
        p->obj = 0;
    }
}

typedef struct Vec Vec;
struct Vec {
    u32 cap;
    u32 count;
    u32 *data;
};

typedef struct CObjA CObjA;
struct CObjA {
    void *vt;
    u32 f04;
    u32 f08;
    u32 f0C;
    u8 f10;
    u8 pad0[3];
    void *f14;
    u8 *f18;
    u32 f1C;
    Vec vec;
};

typedef struct CObjB CObjB;
struct CObjB {
    void *vt;
    u32 f04;
    u32 f08;
    u32 f0C;
    u8 f10;
    u8 pad0[3];
    void *f14;
    u32 f18;
    u32 f1C;
    u8 f20;
    u8 pad1[3];
    void *f24;
    u8 pad2[0x10];
};

typedef struct Arg4 Arg4;
struct Arg4 {
    u8 *f00;
    s32 f04;
    u32 f08;
    u32 f0C;
};

extern "C" void fn_8_16BE0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4)
{
    u32 in[4];
    s32 sp18;
    u8 *sp1C;
    Sp s24;
    Sp s2C;
    Sp s34;
    Sp s3C;
    Arg4 a44;
    CObjA *o1;
    CObjB *o2;
    CObjA *o3;
    CObjA *t3;
    u32 v;
    s32 i;

    o1 = (CObjA *)fn_8_4AB4(0x2C);
    if (o1 != 0) {
        *(void **)o1 = (void *)lbl_8_data_1334;
        *(void **)o1 = (void *)lbl_8_data_128C;
        o1->f04 = 0;
        *(void **)o1 = (void *)lbl_8_data_11E4;
        o1->f08 = 0;
        o1->f0C = 0;
        o1->f10 = *(u8 *)&in[2];
        o1->f14 = (u8 *)o1 + 0xC;
        *(void **)o1 = (void *)lbl_8_data_1A6C;
        o1->f18 = arg0;
        o1->f1C = (u32)arg1;
        o1->vec.cap = 0;
        o1->vec.count = 0;
        o1->vec.data = 0;
        fn_8_3C03C(&o1->vec, arg3, (u8 *)o1 + 0xC, *(u8 *)&in[2],
                   (void *)lbl_8_data_11E4, 0);
        for (i = 0; i < arg3; i++) {
            v = arg4[0] | (arg4[1] << 8) | (arg4[2] << 16) | (arg4[3] << 24);
            arg4 += 4;
            fn_8_3B7DC(&o1->vec, o1->vec.data + o1->vec.count, 1, &v);
        }
    }
    o2 = (CObjB *)fn_8_4AB4(0x38);
    if (o2 != 0) {
        *(void **)o2 = (void *)lbl_8_data_1334;
        *(void **)o2 = (void *)lbl_8_data_128C;
        o2->f04 = 0;
        *(void **)o2 = (void *)lbl_8_data_11E4;
        o2->f08 = 0;
        o2->f0C = 0;
        o2->f10 = *(u8 *)&in[1];
        o2->f14 = (u8 *)o2 + 0xC;
        *(void **)o2 = (void *)lbl_8_data_1124;
        o2->f18 = 0;
        o2->f1C = 0;
        o2->f20 = *(u8 *)&in[3];
        o2->f24 = (u8 *)o2 + 0x1C;
    }
    ((CUnit *)o2)->v41(arg0);
    t3 = (CObjA *)fn_8_4AB4(0x2C);
    if (t3 != 0) {
        *(void **)t3 = (void *)lbl_8_data_1334;
        *(void **)t3 = (void *)lbl_8_data_128C;
        t3->f04 = 0;
        *(void **)t3 = (void *)lbl_8_data_11E4;
        t3->f08 = 0;
        t3->f0C = 0;
        t3->f10 = *(u8 *)&in[0];
        t3->f14 = (u8 *)t3 + 0xC;
        *(void **)t3 = (void *)lbl_8_data_1A6C;
        t3->f18 = o1->f18;
        t3->f1C = o1->f1C;
        t3->vec.cap = 0;
        t3->vec.count = 0;
        t3->vec.data = 0;
        if (o1->vec.count != 0) {
            fn_8_3C618(&t3->vec, &o1->vec);
        }
        o3 = t3;
    } else {
        o3 = 0;
    }
    fn_8_7634(&s3C, o3);
    ((CUnit *)o2)->v13((u8 *)arg0 + 0x84, &s3C);
    sp_release(&s3C);
    fn_8_7634(&s34, o1);
    ((CUnit *)o1)->v13((u8 *)arg0 + 0x74, &s34);
    sp_release(&s34);
    if (arg2 == -1) {
        fn_8_7634(&s2C, o1);
        sp1C = arg0 + 0x138;
        fn_8_4131C(&sp18, arg0 + 0x134, &sp1C, &s2C);
        sp_release(&s2C);
    } else {
        fn_8_7634(&s24, o1);
        a44.f00 = arg0;
        a44.f04 = arg2;
        a44.f08 = 0;
        a44.f0C = 0;
        ((CUnit *)(*(void **)((u8 *)*(void **)((u8 *)arg0 + 0x148) + 8)))->v13(&a44, &s24);
        sp_release(&s24);
    }
}

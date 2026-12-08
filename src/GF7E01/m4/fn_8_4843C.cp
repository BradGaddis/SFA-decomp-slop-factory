#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

typedef struct Vec4 Vec4;
struct Vec4 {
    u32 w0;
    u32 w1;
    u32 w2;
    u32 w3;
};

typedef struct Out Out;
struct Out {
    void *obj;
    void *mem;
};

struct Ctx;

class VObj {
public:
    virtual void v00(u32);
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
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual Vec4 v19(u32);
    virtual void v20();
    virtual void v21();
    virtual s32 v22(u32, u32, u32);
};

struct Ctx {
    VObj *f00;
    u32 pad04;
    VObj *f08;
    u32 pad0C;
    VObj *f10;
    u32 pad14;
    Out out;
};

typedef struct Req Req;
struct Req {
    u8 pad00[0x28];
    void *f28;
    u32 f2C;
    s32 mode;
    Ctx *f34;
};

extern "C" {
extern void fn_801F75F0(const char *fmt, ...);
extern Out *fn_8_7634(Out *out, u32 size);
extern void fn_8_48750(u8 *arg0, u32 arg1, Vec4 *arg2, Vec4 arg3, s32 arg4,
                       u32 *arg5);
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
}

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

extern "C" void fn_8_4843C(Out *out, Req *req)
{
    Vec4 t4;
    Out tmp;
    s8 flag;
    VObj *o1;
    u8 *p;
    VObj *o2;

    flag = 0;
    if (req->mode == 4) {
        p = (u8 *)&req->f34->out;
    } else {
        fn_8_7634(&tmp, 0);
        flag = 1;
        p = (u8 *)&tmp;
    }
    o1 = req->f34->f08;
    o2 = req->f34->f10;
    fn_8_48750((u8 *)req->f28, req->f2C,
               &(t4 = req->f34->f00->v19((u32)req->f28)),
               o1->v19((u32)req->f28),
               o2->v22(t4.w2, t4.w1, t4.w0), (u32 *)p);
    if (flag != 0 && tmp.mem != 0) {
        if (--*(u32 *)tmp.mem == 0) {
            lwfree(tmp.mem);
            if (tmp.obj != 0) {
                ((VObj *)tmp.obj)->v00(1);
            }
        }
        tmp.mem = 0;
        tmp.obj = 0;
    }
    fn_8_7634(out, 0);
}

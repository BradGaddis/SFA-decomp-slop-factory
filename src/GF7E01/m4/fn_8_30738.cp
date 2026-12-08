/* Shared prelude for every m4 lwalloc-free host reconstruction.
 *
 * Concatenated in front of a per-unit body by tools/w_blob2_mk.py so a host file
 * carries only the code that is actually unit-specific.  The lwfree body is the
 * measured byte-exact shape: `limit` is copied to a local before the bin index is
 * read and the size expression re-reads b->idx, which is what makes mwcc colour
 * (idx, limit, size) as retail's (r7, r8, r6).
 */
#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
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

class Del2FA48 {
public:
    virtual ~Del2FA48();
};
struct Ref2FA48 { s32 cnt; };
class Sp2 {
public:
    Del2FA48 *ptr;
    Ref2FA48 *ref;
    Sp2() { }
    Sp2(const Sp2 &o) { ref = o.ref; ptr = o.ptr; if (o.ref != 0) { o.ref->cnt += 1; } }
};
struct P2FA48D { Del2FA48 *ptr; Ref2FA48 *ref; };
typedef struct Key2FA48 Key2FA48;
struct Key2FA48 { u32 unk0; s32 id; u32 unk8; u32 ver; };
typedef struct N2FA48 N2FA48;
struct N2FA48 { N2FA48 *left; N2FA48 *right; u8 pad[0x14]; Sp2 val; };

class Cmd {
public:
    virtual ~Cmd();
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual Sp2 d11(u32 a);
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41(Sp2 *ret, u32 a, void *b);
};

extern "C" {
extern void fn_8_3B174(N2FA48 **out, void *self, u32 key);
extern void fn_8_7634(Sp2 *p, u32 arg);
}
static inline void spd(Sp2 *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (Ref2FA48 *)NULL;
        p->ptr = (Del2FA48 *)NULL;
    }
}

extern "C" void fn_8_30738(Sp2 &arg0, Cmd *arg1, u32 arg2, u32 arg3)
{
    Sp2 *pt = &(arg1->d11(arg3));
    P2FA48D save;
    save.ptr = pt->ptr;
    save.ref = pt->ref;
    if (save.ref != NULL) save.ref->cnt++;
    spd(pt);
    if (save.ptr != NULL) {
        arg0.ptr = save.ptr;
        arg0.ref = save.ref;
        if (arg0.ref != NULL) arg0.ref->cnt++;
        spd((Sp2 *)(void *)&save);
        return;
    }
    {
        N2FA48 *x;
        void *q;
        fn_8_3B174(&x, (u8 *)arg1 + 0x18, arg3);
        if (x != (N2FA48 *)((u8 *)arg1 + 0x1c)) {
            q = *(void **)((u8 *)x + 0x1c);
            if (*(s32 *)((u8 *)q + 4) != 2) {
                *(u32 *)((u8 *)arg1 + 0x2c) = arg2;
                *(u32 *)((u8 *)arg1 + 0x30) = 0;
                arg1->d41(&arg0, 0, q);
                spd((Sp2 *)(void *)&save);
                return;
            }
        }
    }
    fn_8_7634(&arg0, 0);
    spd((Sp2 *)(void *)&save);
}
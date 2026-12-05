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
struct Ref2DCDC { s32 cnt; };
class SpD {
public:
    Del2FA48 *ptr;
    Ref2DCDC *ref;
    SpD() { }
    SpD(const SpD &o) { ref = o.ref; ptr = o.ptr; if (o.ref != 0) { o.ref->cnt += 1; } }
};
typedef struct Key2DCDC Key2DCDC;
struct Key2DCDC { u32 unk0; s32 id; u32 unk8; u32 ver; };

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
    virtual void d11();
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
    virtual void d41();
    virtual SpD d42(void *map, Key2DCDC *key);
};

extern "C" {
extern void fn_8_7634(void *out, u32 v);
}
static inline void spd(SpD *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (Ref2DCDC *)NULL;
        p->ptr = (Del2FA48 *)NULL;
    }
}

struct P2FA48D { Del2FA48 *ptr; Ref2DCDC *ref; };

extern "C" void fn_8_2DCDC(SpD *ret, u8 *node, Key2DCDC *key)
{
    if (*(u32 *)(node + 4) != 0) {
        SpD *pt = &(((Cmd *)(*(u32 *)(node + 4)))->d42(node, key));
        P2FA48D save;
        save.ptr = pt->ptr;
        save.ref = pt->ref;
        if (save.ref != NULL) {
            save.ref->cnt++;
        }
        spd(pt);
        if (save.ptr != NULL) {
            ret->ptr = save.ptr;
            ret->ref = save.ref;
            if (ret->ref != NULL) {
                ret->ref->cnt++;
            }
            spd((SpD *)(void *)&save);
            return;
        }
        spd((SpD *)(void *)&save);
    }
    fn_8_7634(ret, 0);
}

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
struct P2FA48 {
    Del2FA48 *ptr;
    Ref2FA48 *ref;
};
typedef struct Key2FA48 Key2FA48;
struct Key2FA48 { u32 unk0; s32 id; u32 unk8; u32 ver; };
typedef struct N2FA48 N2FA48;
struct N2FA48 { N2FA48 *left; N2FA48 *right; u8 pad[0x14]; P2FA48 val; };
extern "C" {
extern void fn_8_2DCDC(P2FA48 *ret, void *self, Key2FA48 *key);
extern void fn_8_3AE6C(N2FA48 **out, void *self, Key2FA48 *key);
extern void fn_8_7634(P2FA48 *p, u32 arg);
}
static inline void spd(P2FA48 *p)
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
extern "C" {

void fn_8_2FA48(P2FA48 *arg0, u8 *arg1, Key2FA48 *arg2)
{
    P2FA48 save;
    P2FA48 tmp;
    N2FA48 *n;
    N2FA48 *f;

    fn_8_2DCDC((P2FA48 *)(void *)&tmp, arg1, arg2);
    save.ref = tmp.ref;
    save.ptr = tmp.ptr;
    if (save.ref != NULL) {
        save.ref->cnt++;
    }
    spd((P2FA48 *)(void *)&tmp);
    if (save.ptr != NULL) {
        arg0->ptr = save.ptr;
        arg0->ref = save.ref;
        if (arg0->ref != NULL) arg0->ref->cnt++;
        spd((P2FA48 *)(void *)&save);
        return;
    }
    fn_8_3AE6C(&n, arg1 + 8, arg2);
    f = n;
    if (f != (N2FA48 *)(arg1 + 0xc)) {
        arg0->ptr = f->val.ptr;
        arg0->ref = f->val.ref;
        if (arg0->ref != NULL) arg0->ref->cnt++;
        spd((P2FA48 *)(void *)&save);
        return;
    }
    fn_8_7634(arg0, 0);
    spd((P2FA48 *)(void *)&save);
}

}

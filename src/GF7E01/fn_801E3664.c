#include "types.h"

typedef struct SfaObj SfaObj;
struct SfaObj {
    void *f0;
    s32 f4;
    u8 pad08[0x14];
    s32 f1c;
    u8 pad20[0x20];
    void *f40;
    void *f44;
    u8 pad48[4];
    void *f4c;
    u8 pad50[0x5c];
    void *fac;
    u8 padb0[0xcc];
    void *f17c;
    u8 pad180[0x54];
    void *f1d4;
    u8 pad1d8[0x1c];
    void *f1f4;
    u8 pad1f8[0x8];
    void *f200;
    u32 f204;
    u32 f208;
    u32 f20c;
    s32 f210;
    void *f214[32];
    u8 f294[0x24];
};

typedef struct SfaReq SfaReq;
struct SfaReq {
    u8 pad00[8];
    s32 w;
    s32 h;
};

typedef struct SfaOut SfaOut;
struct SfaOut {
    void *p0;
    void *p1;
};

typedef struct SfaAlloc SfaAlloc;
struct SfaAlloc {
    s32 f0;
    s32 f4;
    void *f8;
    void *fC;
    u8 pad10[0x60];
};

typedef struct SfaAllocVt SfaAllocVt;
struct SfaAllocVt {
    u8 pad00[0x28];
    void *(*f28)(void *, s32);
    u8 pad2c[4];
    void *f30;
};

extern u8 lbl_8021B1BC[];
extern SfaAlloc lbl_8037F040;

extern void fn_801E0538(const char *, ...);
extern SfaAllocVt *fn_801E420C(void);

static inline void *slot_alloc(SfaObj *o, s32 size) {
    void *r;
    if (o->f210 >= 0x20) {
        fn_801E0538((const char *)lbl_8021B1BC);
        r = 0;
    } else if (size < 0) {
        r = 0;
    } else {
        if (o->f200 != 0) {
            if ((u32)(o->f20c + size) > (u32)o->f204) {
                r = 0;
            } else {
                r = (void *)o->f208;
                o->f208 = o->f208 + size;
                o->f20c = o->f20c + size;
            }
        } else {
            SfaAllocVt *vt = fn_801E420C();
            r = vt->f28(vt->f30, size);
        }
        if (r != 0) {
            o->f214[o->f210] = r;
            o->f210 = o->f210 + 1;
        }
    }
    return r;
}

s32 fn_801E3664(SfaObj *o, SfaReq *req, SfaOut *out) {
    s32 W = (req->w + 15) / 16;
    s32 H = (req->h + 15) / 16;
    s32 w16 = W * 16;
    s32 h16 = H * 16;
    s32 wb = (W >> 27) & 1;
    s32 hb = (H >> 27) & 1;
    s32 size = h16 * ((w16 + 31) / 32 * 32)
             + 2 * (((hb + h16) >> 1) * ((((wb + w16) >> 1) + 31) / 32 * 32))
             + 0x20;
    s32 ret = 0;

    if (lbl_8037F040.f0 != 0) {
        if (lbl_8037F040.f0 < 2) {
            goto fail;
        }
        if (lbl_8037F040.f4 < size) {
            goto fail;
        }
        if (lbl_8037F040.f4 >= size) {
            goto succ;
        }
    fail:
        ret = -1;
        out->p0 = 0;
        out->p1 = 0;
        goto done;
    succ:
        out->p0 = lbl_8037F040.f8;
        out->p1 = lbl_8037F040.fC;
        goto done;
    } else {
        out->p0 = slot_alloc(o, size);
        out->p1 = slot_alloc(o, size);
    }
done:
    if (out->p0 == 0 || out->p1 == 0) {
        ret = -1;
    }
    return ret;
}

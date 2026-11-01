typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Obj {
    u32 id;
    u8 pad04[0x47 - 0x04];
    u8 flags;
    u8 pad48[0x54 - 0x48];
    f32 f54;
    f32 f58;
    u8 pad5c[0x68 - 0x5C];
    f32 f68;
} Obj;

typedef struct {
    Obj *obj;
    u32 id;
} Handle;

static inline u8 isValid(Handle *h) {
    u8 ok = 0;
    if (h->obj != 0 && h->obj->id == h->id) {
        ok = 1;
    }
    return ok;
}

static inline Obj *getObj(Handle *h) {
    Obj *o = h->obj; switch (isValid(h)) { case 0: o = 0; break; default: break; } return o;
}

void fn_800D21CC(Handle *h, u32 on) {
    if (!isValid(h)) {
        return;
    }
    { Obj *o = getObj(h); if (on == 0) { o->flags |= 0x40; } else { o->flags &= ~0x40; } }
}

void fn_800D2250(Handle *h, f32 v) {
    if (!isValid(h)) {
        return;
    }
    getObj(h)->f68 = v;
}

void fn_800D22B4(Handle *h, f32 a, f32 b) {
    if (!isValid(h)) {
        return;
    }
    if (a != -1.0f) {
        getObj(h)->f54 = a;
    }
    getObj(h)->f58 = b;
}

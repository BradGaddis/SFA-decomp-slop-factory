typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

struct Sub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(u32 *);
};

struct Obj {
    char pad0[0x1D4];
    u16 stride;
    u8 count;
    char pad1D7[1];
    Sub *arr;
};

extern "C" void fn_800D5908(Obj *a, u32 *p, s32 mask)
{
    s32 i;
    for (i = 0; i < a->count; i++) {
        if (mask & 1) {
            u32 t = *p;
            ((Sub *)((u8 *)a->arr + a->stride * i))->v4(&t);
        }
        mask >>= 1;
    }
}

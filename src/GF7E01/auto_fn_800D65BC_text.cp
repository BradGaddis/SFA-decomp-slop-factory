typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

struct Sub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
};

struct Obj {
    char pad0[0x1D4];
    u16 stride;
    u8 count;
    char pad1D7[1];
    Sub *arr;
};

extern "C" void fn_8003CE84(void *, void *);
extern "C" void fn_8003CFD0(void *, void *);
extern "C" u8 lbl_802B2900[];

extern "C" void fn_800D65BC(Obj *a)
{
    s32 i;
    for (i = 0; i < a->count; i++)
        ((Sub *)((u8 *)a->arr + a->stride * i))->v7();
    a->count = 0;
    fn_8003CE84(lbl_802B2900, a);
    fn_8003CFD0(lbl_802B2900, a);
}

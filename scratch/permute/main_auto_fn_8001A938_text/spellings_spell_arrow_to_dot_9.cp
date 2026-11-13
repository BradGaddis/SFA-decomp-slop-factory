
extern "C" {
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    u8 pad00[0x20];
    void* f20;
    u8 pad24[4];
    void* f28;
    u8 pad2c[0x0c];
    u32 f38;
    u8 pad3c[0x0c];
    s32 f48;
    u8 pad4c[4];
    s32 f50;
    u8 f54;
    u8 pad55[0x2b];
    s32 f80;
    s32 arr[4];
} Obj;

extern u8 lbl_802B2900[];
extern void* lbl_8029E2C0[];
extern u8 lbl_80386148;

void* fn_8003D1D4(void*, u32, s32, u32);
void fn_801FA8E4(void*, const u8*);
void fn_8001B098(void);
void fn_8001AFD8(void);
void* fn_80194654(u8*, u32, u32, u32, u32);
s32 fn_801952E4(void*);
void fn_80194930(void*);
void* fn_8015FFD4(u32);
void* fn_8001A884(void*, u8*, s32, void (*)(void));
void fn_8001AB7C(void);

Obj* fn_8001A938(u32 id, u8* name, s32 count, const s32* src)
{
    Obj* p;
    void* h;
    s32 i;

    p = (Obj*)fn_8003D1D4(lbl_802B2900, id, -1, 0x94);
    if (p != 0) {
        p->f28 = (void*)fn_8001B098;
        p->f20 = (void*)fn_8001AFD8;
        fn_801FA8E4((u8*)p + 0x55, name);
        *(Obj**)((u8*)p + 0x78) = p;

        if (count > 4) {
            count = 4;
        }
        for (i = 0; i < count; i++) {
            p->arr[i] = src[i];
        }
        for (; i < 4; i++) {
            p->arr[i] = 0;
        }
        p->f80 = count;

        h = fn_80194654(name, 1, 0, 3, 0);
        p->f48 = fn_801952E4(h);
        fn_80194930(h);
        p->f38 = (u32)fn_8015FFD4((p->f48 + 0x1f) & ~0x1f);
        lbl_80386148 = 0;
        p->f50 = (s32)fn_8001A884((void*)(*p).f38, name, p->f48, fn_8001AB7C);
        lbl_8029E2C0[p->f50] = p;
        p->f54 = 1;
    }
    return p;
}
}

#include "types.h"


extern "C" void fn_801F75F0(const char* fmt, ...);
extern "C" void exit(int);
extern "C" int memcmp(const void*, const void*, u32);

extern char lbl_8_rodata_108[];
extern char lbl_8_rodata_10C[];
extern char lbl_8_rodata_130[];

#define HDR(o) (*(u8**)((u8*)(o) + 4))
#define BASE(o) (*(u32*)((u8*)(o) + 0))

#define RB(o, off, hoff, stride, cofs)                                    \
    {                                                                     \
        u8* h = HDR(o);                                                   \
        u32 base = BASE(o);                                               \
        u32 newp = base + *(u32*)(h + (hoff));                            \
        u32 cnt = *(u32*)(h + (hoff) + (cofs));                           \
        u32 olde = *(u32*)((u8*)(o) + (off) + 4);                         \
        u32 oldp = *(u32*)((u8*)(o) + (off));                             \
        u32 p;                                                            \
        for (p = oldp; p != olde; p += (stride))                          \
            ;                                                             \
        *(u32*)((u8*)(o) + (off)) = newp;                                 \
        *(u32*)((u8*)(o) + (off) + 4) = newp;                             \
        *(u32*)((u8*)(o) + (off) + 8) = cnt;                              \
        olde = *(u32*)((u8*)(o) + (off) + 4);                             \
        *(u32*)((u8*)(o) + (off) + 4) =                                   \
            *(u32*)((u8*)(o) + (off)) +                                   \
            *(u32*)((u8*)(o) + (off) + 8) * (stride);                     \
        newp = *(u32*)((u8*)(o) + (off) + 4);                             \
        if (olde > newp) {                                                \
            for (p = newp; p != olde; p += (stride))                      \
                ;                                                         \
        }                                                                 \
    }

static inline void rbl(u8* o, u8* q, u8* hh) {
    u32 newp = BASE(o) + *(u32*)(hh + 0x74);
    u32 olde = *(u32*)(q + 0x60);
    u32 oldp = *(u32*)(q + 0x5C);
    u32 p;
    u32 cnt = *(u32*)(hh + 0x70);
    for (p = oldp; p != olde; p += 4)
        ;
    *(u32*)(q + 0x5C) = newp;
    *(u32*)(q + 0x60) = newp;
    *(u32*)(q + 0x64) = cnt;
    olde = *(u32*)(q + 0x60);
    *(u32*)(q + 0x60) = *(u32*)(q + 0x5C) + *(u32*)(q + 0x64) * 4;
    newp = *(u32*)(q + 0x60);
    if (olde > newp) {
        for (p = newp; p != olde; p += 4)
            ;
    }
}

extern "C" void fn_8_37AC(u8* o, u8* h) {
    *(u32*)(o + 0) = (u32)h;
    *(u32*)(o + 4) = (u32)h;
    if (h == 0)
        return;
    if (memcmp(*(u32**)(o + 4), lbl_8_rodata_108, 4) != 0) {
        fn_801F75F0(lbl_8_rodata_10C);
        exit(1);
    }
    if (*static_cast<u32*>(static_cast<void*>(HDR(o) + 4)) != 0x7764BB8Fu) {
        fn_801F75F0(lbl_8_rodata_130, 0x7764BB8Fu);
        exit(1);
    }
    RB(o, 0x08, 0x34, 0x0C, 4)
    RB(o, 0x14, 0x3C, 0x28, 4)
    RB(o, 0x20, 0x4C, 0x08, 4)
    RB(o, 0x38, 0x54, 0x04, 4)
    RB(o, 0x2C, 0x44, 0x0C, 4)
    RB(o, 0x44, 0x5C, 0x04, 4)
    RB(o, 0x50, 0x64, 0x04, 4)
    { int i; for (i = 0; i < 9; i++) rbl(o, o + i * 0xC, HDR(o) + i * 8); }
}

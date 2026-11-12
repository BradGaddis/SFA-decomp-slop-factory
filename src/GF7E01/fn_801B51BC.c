#include "types.h"

typedef struct Blob80 {
    u8 b[0x80];
} Blob80;

typedef struct Blob30 {
    u32 w[12];
} Blob30;

u32 fn_801B4FC4(u32, u32);
s32 fn_801B73DC(u8 *);
void fn_801DF934(void *);
void fn_801BCF9C(void);
void fn_801B0760(void);
u32 fn_801BE2D4(u8 *, u32, u8 *);
void fn_801BCFC8(u8 *);
void fn_801B2F90(u8 *);
void fn_801B2F70(u8 *);
void fn_801B2F6C(u8 *);
u32 fn_801B57C8(u8 *, u32);
void fn_801BCFC4(u8 *);
void fn_801DF900(void *);

u32 fn_801B51BC(u8 *arg0, u32 arg1, u8 *arg2)
{
    u8 sp8[0x18];
    s32 old25C;
    s32 old260;
    u32 ret;

    if (fn_801B73DC(arg0) != 0) {
        return fn_801B4FC4(0, 0xFF030209u);
    }
    fn_801DF934(sp8);
    fn_801BCF9C();
    fn_801B0760();
    if (*(s32 *) (arg0 + 0x358) == 2) {
        return fn_801BE2D4(arg0, arg1, arg2);
    }
    old25C = *(s32 *) (arg0 + 0x25C);
    old260 = *(s32 *) (arg0 + 0x260);
    *(Blob30 *) (arg0 + 0x264) = *(Blob30 *) arg2;
    fn_801BCFC8(arg0);
    fn_801B2F90(arg0);
    fn_801B2F70(arg0);
    fn_801B2F6C(arg0);
    ret = fn_801B57C8(arg0, arg1);
    fn_801BCFC4(arg0);
    *(Blob80 *) (*(u32 *) (arg2 + 0x24)) = *(Blob80 *) (arg0 + 0x1D0);
    *(s32 *) (arg2 + 0x28) = *(s32 *) (arg0 + 0x25C) - old25C;
    *(s32 *) (arg2 + 0x2C) = *(s32 *) (arg0 + 0x260) - old260;
    fn_801DF900(sp8);
    return ret;
}

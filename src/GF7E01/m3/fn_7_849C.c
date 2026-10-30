typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;

extern void fn_80177F4C(void *, void *);

typedef struct {
    u8 *p;
    u8 pad[0x24];
} Hdr;

s32 fn_7_849C(void *a)
{
    Hdr h;
    fn_80177F4C(&h, a);
    return (s32)(*(u16 *)(h.p + 2)) >> 1;
}

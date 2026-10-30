typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;

extern void fn_80177F4C(void *);

void fn_7_82C4(u8 *self, u32 b, u32 c)
{
    void *p;
    fn_80177F4C(self + 0x300);
    *(u32 *)(self + 0x2f8) = (u32)*(u16 *)(*(u8 **)(self + 0x300) + 4);
    *(u32 *)(self + 0x318) = c;
}

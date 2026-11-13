typedef unsigned char u8;
typedef unsigned int u32;
extern u8 lbl[];
extern void fn(u32,u32,u32,u32,u32,u32,u32);
void t(void) {
    u8 *base = lbl;
    fn((u32)(base+0x970), 0x1111, 0, (u32)((u32*)(base + 0x6CB0) + 0x400), 0x1000, base[4], 1);
}

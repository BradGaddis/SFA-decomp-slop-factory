typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef unsigned int size_t;
extern void *memset(void *, int, size_t);
void fn_8019DBD0(void);
void fn_8019DBB0(void);

void fn_8019F118(u8 *a) {
    u8 *p;
    if (a == 0) return;
    fn_8019DBD0();
    p = *(u8 **)(a + 0x80);
    if (p != 0) { if (p != 0) { p[0] = 0; memset(p, 0, 0x90); } }
    p = *(u8 **)(a + 0x84);
    if (p != 0) { if (p != 0) { p[0] = 0; memset(p, 0, 0x90); } }
    memset(a, 0, 4);
    fn_8019DBB0();
}

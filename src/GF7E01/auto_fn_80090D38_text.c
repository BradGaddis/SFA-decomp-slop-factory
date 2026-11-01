typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern u8 lbl_802C07B0[];
u32 fn_8018AA20(void);

u32 fn_80090D38(void)
{
    u32 i;
    u8 *p;
    u32 v = fn_8018AA20();

    for (i = 0, p = lbl_802C07B0; i < 0x80; i++, p += 0x74)
        *((u16 *)(p + 0x24)) = 0;
    return v;
}

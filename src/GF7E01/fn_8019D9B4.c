typedef unsigned int u32;
typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;

extern void *memset(void *, int, u32);

u32 fn_8019D9B4(void *arg0)
{
    s32 i;
    void *base;
    void *obj;
    u32 sp8[2];

    base = arg0;
    i = 0;
    while (i < (s8)((u8 *)arg0)[2]) {
        ((u32 *)base)[5] = 0;
        base = (void *)((u32 *)base + 1);
        i++;
    }

    i = 0;
    base = arg0;
    ((u32 *)arg0)[11] = 0;
    while (i < (s8)((u8 *)arg0)[2]) {
        obj = *(void **)((u8 *)base + 4);
        {
            void **vt = *(void ***)obj;
            ((void (*)(void *))vt[5])(obj);
            {
                u32 sz = ((u32 (*)(void *, int))(*(void ***)obj)[9])(obj, 0);
                ((void (*)(void *, int, u32, u32 *))(*(void ***)obj)[6])(obj, 0, sz, sp8);
            }
            memset((void *)sp8[0], 0, sp8[1]);
            ((void (*)(void *, int, u32 *))(*(void ***)obj)[7])(obj, 0, sp8);
        }
        base = (void *)((u8 *)base + 4);
        i++;
    }

    i = 0;
    base = arg0;
    while (i < (s8)((u8 *)arg0)[2]) {
        obj = *(void **)((u8 *)base + 0xC);
        {
            void **vt = *(void ***)obj;
            ((void (*)(void *))vt[5])(obj);
            {
                u32 sz = ((u32 (*)(void *, int))(*(void ***)obj)[9])(obj, 0);
                ((void (*)(void *, int, u32, u32 *))(*(void ***)obj)[6])(obj, 0, sz, sp8);
            }
            memset((void *)sp8[0], 0, sp8[1]);
            ((void (*)(void *, int, u32 *))(*(void ***)obj)[7])(obj, 0, sp8);
        }
        base = (void *)((u8 *)base + 4);
        i++;
    }

    ((s8 *)arg0)[1] = 2;
    return 0;
}
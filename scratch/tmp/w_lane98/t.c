typedef unsigned char u8;
typedef unsigned int u32;
extern u8 s8a[];
extern u32 s32a[];
typedef struct { u8 pad[0x160]; u32 v; } St;
extern St so;
void f1(void **p){ *p = (void*)(s8a + 0x160); }
void f2(void **p){ *p = (void*)&s32a[0x58]; }
void f3(void **p){ *p = (void*)&so.v; }
void f4(void **p){ *p = (void*)((char*)s8a + 0x160); }

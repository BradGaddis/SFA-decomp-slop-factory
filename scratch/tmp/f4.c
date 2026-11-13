typedef unsigned char u8;
typedef int s32;
typedef struct { u8 pad[0x54]; s32 f; } S;
extern S sym;
typedef struct { u8 pad[0x3B4]; s32 g; } T;
extern T sym2;
void k1(u8 *p){ *(void **)(p+0x16c) = (void*)&sym.f; }
void k2(u8 *p){ *(void **)(p+0x16c) = (void*)&sym2.g; }

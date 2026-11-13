typedef unsigned char u8;
typedef int s32;
extern u8 arr[];
void g1(u8 *p){ *(void **)(p+0x16c) = (void*)(arr+0x54); }
u8 *g2(void){ return arr+0x54; }
void g3(u8 *p, u8 *q){ *(void **)(p+0x16c) = q + 0x54; }

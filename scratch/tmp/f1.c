typedef unsigned char u8;
typedef int s32;
extern u8 arr[];
extern s32 sym;
void f1(u8 *p){ *(void **)(p+0x16c) = (void*)(arr+0x54); }
void f2(u8 *p){ *(void **)(p+0x16c) = (void*)((u8*)&sym+0x54); }
void f3(u8 *p){ *(void **)(p+0x16c) = (void*)(&arr[0x54]); }
void f4(u8 *p){ *(void **)(p+0x16c) = (void*)((char*)&sym+0x54); }

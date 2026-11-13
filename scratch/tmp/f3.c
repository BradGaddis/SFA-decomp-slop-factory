typedef unsigned char u8;
typedef int s32;
extern u8 e_arr[];
extern u8 s_arr[256];
extern s32 s32arr[];
extern u8 blob[0x10000];
void h1(u8 *p){ *(void **)(p+0x16c) = (void*)(e_arr+0x54); }
void h2(u8 *p){ *(void **)(p+0x16c) = (void*)(s_arr+0x54); }
void h3(u8 *p){ *(void **)(p+0x16c) = (void*)(&s32arr[21]); }
void h4(u8 *p){ *(void **)(p+0x16c) = (void*)(blob+0x54); }
void h5(u8 *p){ *(void **)(p+0x16c) = (void*)(e_arr+21*4); }

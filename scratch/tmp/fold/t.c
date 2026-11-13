#include "types.h"
typedef struct { u8 pad[0x174]; u8 f[4]; } T;
extern u8 arr[];
extern T obj;
extern void sink(void *);
extern void sinki(u32);
void a(void) { sink(arr + 0x174); }
void b(void) { sink(&arr[0x174]); }
void c(void) { sink(&obj.f[0]); }
void d(void) { sinki((u32)(arr + 0x174)); }
void e(void) { sinki((u32)arr + 0x174); }

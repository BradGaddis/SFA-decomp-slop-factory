typedef unsigned int u32;
typedef unsigned long ulong;
extern int sink(int);
int b1(u32 v) { if (v != 0UL) return sink(1); return 0; }
int b2(u32 v) { if (v != (u32)0) return sink(1); return 0; }
int b3(u32 v) { if ((ulong)v != 0UL) return sink(1); return 0; }
int b4(void* p) { if (p != (void*)0) return sink(1); return 0; }
int b5(u32 v) { if (v & 0xFFFFFFFFU) return sink(1); return 0; }
int b6(u32 v) { if ((v >> 0) != 0U) return sink(1); return 0; }
extern u32 gz;
int b7(u32 v) { if (v != gz) return sink(1); return 0; }
int b8(void* p) { return p != 0 ? sink(1) : 0; }

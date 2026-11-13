typedef unsigned int u32; typedef int s32;
float buf[64];

void a_(float *p, float v){ u32 n=5; do { *p += v; p++; } while (--n); }
void b_(float *p, float v){ s32 n=5; do { *p += v; p++; } while (--n); }
void c_(float *p, float v){ u32 i; for(i=0;i<5;i++){ *p += v; p++; } }
void d_(float *p, float v){ u32 n=5; while(n){ *p += v; p++; n--; } }
void e_(float *p, float v, u32 n){ u32 i; for(i=n;i!=0;i--){ *p += v; p++; } }
void f_(float *p, float v, u32 n){ do { *p += v; p++; } while (--n); }
void g_(float *p, float v, s32 n){ if(n){ do { *p += v; p++; } while (--n); } }
void h_(float *p, float v, u32 n){ u32 i; for(i=0;i<n;i++){ *p += v; p++; } }

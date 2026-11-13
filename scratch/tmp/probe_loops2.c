typedef unsigned int u32; typedef int s32;
void a_(float *p, float v){ register s32 n=5; do { *p += v; p++; } while (--n); }
void b_(float *p, float v){ register s32 n; for(n=5;n!=0;n--){ *p += v; p++; } }
void c_(float *p, float v, u32 n){ register u32 i; for(i=n;i!=0;i--){ *p += v; p++; } }
void d_(float *p, float v, u32 n){ register u32 i; for(i=0;i<n;i++){ *p += v; p++; } }

typedef unsigned int u32; typedef int s32;
int a_(int *p, int v){ register s32 n; for(n=5;n!=0;n--){ *p += v; p++; } return 0; }
int b_(int *p, int v){ register s32 n; for(n=0x10;n!=0;n--){ *p += v; p++; } return 0; }
int c_(int *p, int v, int n){ register s32 i; for(i=n;i!=0;i--){ *p += v; p++; } return 0; }
int d_(int *p, int v, int n){ register s32 i; for(i=0;i<n;i++){ *p += v; p++; } return 0; }
int e_(int *p, int v, int n){ s32 i; for(i=0;i<n;i++){ *p += v; p++; } return 0; }
int f_(int *p, int v, int n){ register s32 i; for(i=n;i>0;i--){ *p += v; p++; } return 0; }

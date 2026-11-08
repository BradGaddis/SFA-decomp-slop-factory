#pragma optimization_level 3
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;
typedef unsigned long long u64;
typedef signed long long s64;

extern s32 fn_800FADE0();
extern s32 fn_8016F89C();
extern u32 lbl_80385B14;
extern f32 lbl_8038A4E0;
extern f32 lbl_8038A4E4;
extern f32 lbl_8038A4E8;
extern f32 lbl_8038A4EC;
extern f32 lbl_8038A4F0;
extern f32 lbl_8038A4F4;
extern f32 lbl_8038A4F8;
extern f32 lbl_8038A4FC;
extern f32 lbl_8038A500;
extern f32 lbl_8038A504;
extern f32 lbl_8038A508;
extern f32 lbl_8038A50C;
extern f32 lbl_8038A510;
extern f32 lbl_8038A514;
extern f32 lbl_8038A518;
extern f32 lbl_8038A51C;
extern f32 lbl_8038A520;
extern f32 lbl_8038A524;
extern f32 lbl_8038A528;

void fn_8011374C(s32 p0) { f32 ft; s32 v0, v1, v3, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19, v20, v21, v22, v23, v24, v25, v26, v27, v28, v29; v0 = p0; if ((s32)lbl_80385B14 > 4) { goto L_80113B1C; } if ((s32)*(s32 *)((char *)v0 + 144) == 2) { goto L_80113794; } if ((s32)*(s32 *)((char *)v0 + 144) >= 2) { goto L_80113788; } if ((s32)*(s32 *)((char *)v0 + 144) >= 1) { goto L_801138BC; } return; L_80113788: if ((s32)*(s32 *)((char *)v0 + 144) >= 4) { goto L_80113B1C; } goto L_80113AAC; L_80113794: v1 = fn_800FADE0(v0 + 64, 0, 0x10000000 + 2, lbl_8038A4E0, lbl_8038A4E0, lbl_8038A4E4, lbl_8038A4E8, lbl_8038A4EC); *(f32 *)((char *)v0 + 124) = *(f32 *)((char *)v0 + 188); v5 = (s32)(fn_8016F89C(v0 + 64)); if ((s32)*(s32 *)((char *)v0 + 152) < 2) { goto L_80113838; } v3 = fn_800FADE0(v0 + 64, 0, 0x10000000 + 12423, lbl_8038A4F0, lbl_8038A4F4, lbl_8038A4F8, (lbl_8038A4FC + *(f32 *)((char *)v0 + 168)), lbl_8038A500); if ((s32)*(s32 *)((char *)v0 + 152) < 5) { goto L_80113828; } *(f32 *)((char *)v0 + 124) = (lbl_8038A504 * *(f32 *)((char *)v0 + 192)); goto L_80113830; L_80113828: *(f32 *)((char *)v0 + 124) = lbl_8038A504; L_80113830: v5 = (s32)(fn_8016F89C(v0 + 64)); L_80113838: v6 = fn_800FADE0(v0 + 64, 5, 0x10000000 + 14759, (lbl_8038A508 - *(f32 *)((char *)v0 + 176)), lbl_8038A50C, lbl_8038A4E4, lbl_8038A510, lbl_8038A514); *(f32 *)((char *)v0 + 124) = *(f32 *)((char *)v0 + 192); v7 = fn_8016F89C(v0 + 64); v8 = fn_800FADE0(v0 + 64, 3, 0x10000000 + 14760, (lbl_8038A508 + *(f32 *)((char *)v0 + 176)), lbl_8038A50C, lbl_8038A4E4, lbl_8038A510, lbl_8038A514); *(f32 *)((char *)v0 + 124) = *(f32 *)((char *)v0 + 192); v9 = fn_8016F89C(v0 + 64); return; L_801138BC: switch ((s32)*(s32 *)((char *)v0 + 152)) { case 1: case 2: case 3: goto L_801138E0; case 4: case 5: goto L_80113958; case 6: goto L_80113A00; default: goto L_80113B1C; } L_801138E0: v10 = fn_800FADE0(v0 + 64, 0, 0x10000000 + 12423, *(f32 *)((char *)v0 + 168), lbl_8038A4F4, lbl_8038A4F8, lbl_8038A4FC, lbl_8038A500); v11 = fn_8016F89C(v0 + 64); v12 = fn_800FADE0(v0 + 64, 5, 0x10000000 + 12419, *(f32 *)((char *)v0 + 172), lbl_8038A518, lbl_8038A4E4, lbl_8038A51C, lbl_8038A514); ft = *(f32 *)((char *)v0 + 180); *(f32 *)((char *)v0 + 100) = ft; *(f32 *)((char *)v0 + 96) = ft; *(f32 *)((char *)v0 + 124) = *(f32 *)((char *)v0 + 188); v13 = fn_8016F89C(v0 + 64); return; L_80113958: v14 = fn_800FADE0(v0 + 64, 0, 0x10000000 + 12423, *(f32 *)((char *)v0 + 168), lbl_8038A4F4, lbl_8038A4F8, lbl_8038A4FC, lbl_8038A500); v15 = fn_8016F89C(v0 + 64); v16 = fn_800FADE0(v0 + 64, 5, 0x10000000 + 12419, *(f32 *)((char *)v0 + 172), lbl_8038A518, lbl_8038A4E4, lbl_8038A51C, lbl_8038A514); v17 = fn_8016F89C(v0 + 64); v18 = fn_800FADE0(v0 + 64, 3, 0x10000000 + 12421, *(f32 *)((char *)v0 + 176), lbl_8038A518, lbl_8038A4E4, lbl_8038A520, lbl_8038A514); ft = *(f32 *)((char *)v0 + 184); *(f32 *)((char *)v0 + 100) = ft; *(f32 *)((char *)v0 + 96) = ft; *(f32 *)((char *)v0 + 124) = *(f32 *)((char *)v0 + 192); v19 = fn_8016F89C(v0 + 64); return; L_80113A00: v20 = fn_800FADE0(v0 + 64, 0, 0x10000000 + 12423, *(f32 *)((char *)v0 + 168), lbl_8038A4F4, lbl_8038A4F8, lbl_8038A4FC, lbl_8038A500); *(f32 *)((char *)v0 + 124) = *(f32 *)((char *)v0 + 188); v21 = fn_8016F89C(v0 + 64); v22 = fn_800FADE0(v0 + 64, 5, 0x10000000 + 12419, *(f32 *)((char *)v0 + 172), lbl_8038A518, lbl_8038A4E4, lbl_8038A51C, lbl_8038A514); *(f32 *)((char *)v0 + 124) = *(f32 *)((char *)v0 + 188); v23 = fn_8016F89C(v0 + 64); v24 = fn_800FADE0(v0 + 64, 3, 0x10000000 + 12421, *(f32 *)((char *)v0 + 176), lbl_8038A518, lbl_8038A4E4, lbl_8038A520, lbl_8038A514); *(f32 *)((char *)v0 + 124) = *(f32 *)((char *)v0 + 188); v25 = fn_8016F89C(v0 + 64); return; L_80113AAC: v26 = fn_800FADE0(v0 + 64, 5, 0x10000000 + 12419, lbl_8038A508, lbl_8038A524, lbl_8038A4E4, lbl_8038A51C, lbl_8038A514); *(f32 *)((char *)v0 + 124) = *(f32 *)((char *)v0 + 188); v27 = fn_8016F89C(v0 + 64); v28 = fn_800FADE0(v0 + 64, 3, 0x10000000 + 14480, lbl_8038A508, lbl_8038A524, lbl_8038A4E4, lbl_8038A528, lbl_8038A514); *(f32 *)((char *)v0 + 124) = *(f32 *)((char *)v0 + 188); v29 = fn_8016F89C(v0 + 64); L_80113B1C: return; }

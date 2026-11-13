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

extern s32 fn_8015CD34();
extern s32 fn_8015CD98();
extern s32 fn_8015D974();
extern s32 fn_80170E18();
extern s32 fn_8_4E4C();
extern void * lbl_6_bss_260;
extern u8 lbl_6_data_644[];
extern u8 lbl_6_rodata_510[];
extern u8 lbl_6_rodata_514[];
extern u8 lbl_6_rodata_570[];

void fn_6_D27C(s32 p0, s32 p1) { s32 v0, v1, v3, stk120, stk124, stk144, v4, stk148, v5, stk16, v6, v7, v8; f32 fs80; f32 fs84; f32 fs88; f32 fs96; f32 fs100; f32 fs104; f32 fs112; f32 fs116; f32 fs108; f32 fs128; f32 fs132; f32 fs136; f32 fs140; f32 fs16; f32 fs32; f32 fs48; f32 fs64; f32 fs20; f32 fs52; f32 fs36; f32 fs68; f32 fs24; f32 fs40; f32 fs56; f32 fs72; f32 fs28; f32 fs44; f32 fs60; f32 fs76; v0 = p1; v1 = p0; *(u32 *)((char *)lbl_6_bss_260 + 196) = *(u32 *)((char *)lbl_6_bss_260 + 196) + 1; v3 = (s32)*(u32 *)((char *)*(u32 *)((char *)lbl_6_bss_260 + 468) + 16) + (*(u32 *)((char *)lbl_6_bss_260 + 152) << 4); if ((u32)*(u32 *)((char *)lbl_6_bss_260 + 196) + 1 < (u32)((s8)((*(u8 *)((char *)*(u32 *)((char *)*(u32 *)((char *)lbl_6_bss_260 + 468) + 16) + (*(u32 *)((char *)lbl_6_bss_260 + 152) << 4) + 7))))) { goto L_0000D314; } v3 = (s32)*(u32 *)((char *)lbl_6_bss_260 + 0); if ((u32)*(u32 *)((char *)*(u32 *)((char *)*(u32 *)((char *)*(u32 *)((char *)lbl_6_bss_260 + 0) + 468) + 16) + (*(u32 *)((char *)*(u32 *)((char *)lbl_6_bss_260 + 0) + 152) << 4) + 12) == (u32)0) { goto L_0000D314; } v3 = (s32)*(u32 *)((char *)lbl_6_bss_260 + 0); if ((u32)*(u32 *)((char *)*(u32 *)((char *)*(u32 *)((char *)*(u32 *)((char *)lbl_6_bss_260 + 0) + 468) + 16) + (*(u32 *)((char *)*(u32 *)((char *)lbl_6_bss_260 + 0) + 152) << 4) + 12) != (u32)0) { goto L_0000D314; } v3 = (s32)(((s32 (*)())*(u32 *)((char *)*(u32 *)((char *)*(u32 *)((char *)*(u32 *)((char *)lbl_6_bss_260 + 0) + 468) + 16) + (*(u32 *)((char *)*(u32 *)((char *)lbl_6_bss_260 + 0) + 152) << 4) + 12))(*(u32 *)((char *)lbl_6_bss_260 + 0), *(u32 *)((char *)*(u32 *)((char *)*(u32 *)((char *)lbl_6_bss_260 + 0) + 468) + 16) + (*(u32 *)((char *)*(u32 *)((char *)lbl_6_bss_260 + 0) + 152) << 4), lbl_6_bss_260, (s32)lbl_6_bss_260)); L_0000D314: fs80 = (s32)*(f32 *)((char *)lbl_6_rodata_514 + 0); fs84 = (s32)*(f32 *)((char *)lbl_6_rodata_514 + 0); fs88 = (s32)*(f32 *)((char *)lbl_6_rodata_514 + 0); fs96 = (s32)*(f32 *)((char *)lbl_6_rodata_514 + 0); fs100 = (s32)*(f32 *)((char *)lbl_6_rodata_514 + 0); fs104 = ((f32)*(u32 *)((char *)v0 + 4)); fs112 = (s32)*(f32 *)((char *)lbl_6_rodata_510 + 0); fs116 = (s32)*(f32 *)((char *)lbl_6_rodata_510 + 0); stk120 = 0; fs108 = ((f32)*(u32 *)((char *)v0 + 8)); stk124 = 0; fs128 = *(f32 *)((char *)*(u32 *)((char *)v0 + 16) + 0); fs132 = *(f32 *)((char *)*(u32 *)((char *)v0 + 16) + 4); fs136 = *(f32 *)((char *)*(u32 *)((char *)v0 + 16) + 8); fs140 = (*(f32 *)((char *)*(u32 *)((char *)v0 + 16) + 12) + *(f32 *)((char *)*(u32 *)((char *)v0 + 20) + 12)); stk144 = (s32)(*(u32 *)((char *)lbl_6_data_644 + (*(u32 *)((char *)v0 + 12) << 2)) | 1300); v4 = fn_8_4E4C(v1, lbl_6_data_644, *(u32 *)((char *)v0 + 20), *(u32 *)((char *)v0 + 16), lbl_6_rodata_570, *(f32 *)((char *)*(u32 *)((char *)v0 + 16) + 12), *(f64 *)((char *)lbl_6_rodata_570 + 0)); stk148 = *(u32 *)((char *)v4 + (*(u32 *)((char *)v0 + 0) << 2)); v5 = fn_8015CD34(v4); fs16 = *(f32 *)((char *)*(u32 *)((char *)v0 + 24) + 0); fs32 = *(f32 *)((char *)*(u32 *)((char *)v0 + 24) + 4); fs48 = (s32)*(f32 *)((char *)lbl_6_rodata_514 + 0); fs64 = *(f32 *)((char *)*(u32 *)((char *)v0 + 24) + 16); fs20 = *(f32 *)((char *)*(u32 *)((char *)24 + v0) + 8); fs52 = (s32)*(f32 *)((char *)lbl_6_rodata_514 + 0); fs36 = (-*(f32 *)((char *)*(u32 *)((char *)v0 + 24) + 12)); fs68 = *(f32 *)((char *)*(u32 *)((char *)v0 + 24) + 20); fs24 = (s32)*(f32 *)((char *)lbl_6_rodata_514 + 0); fs40 = (s32)*(f32 *)((char *)lbl_6_rodata_514 + 0); fs56 = (s32)*(f32 *)((char *)lbl_6_rodata_510 + 0); fs72 = (s32)*(f32 *)((char *)lbl_6_rodata_514 + 0); fs28 = (s32)*(f32 *)((char *)lbl_6_rodata_514 + 0); fs44 = (s32)*(f32 *)((char *)lbl_6_rodata_514 + 0); fs60 = (s32)*(f32 *)((char *)lbl_6_rodata_514 + 0); fs76 = (s32)*(f32 *)((char *)lbl_6_rodata_510 + 0); v6 = fn_8015D974(*(f32 *)((char *)*(u32 *)((char *)v0 + 24) + 20), *(f32 *)((char *)lbl_6_rodata_514 + 0)); v7 = fn_80170E18(); /* add `extern f32 fn_8015CD98(s32);` at file scope if retail shows a bare `bl` with no conversion */
 v8 = fn_8015CD98(); }

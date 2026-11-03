typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct {
	s16 f0;
	s16 kind;
	s16 val;
} Ent;

typedef struct {
	u8 pad00[0x38];
	u8* f38;
	u8 pad3c[0x52 - 0x3c];
	s16 f52;
	u8 pad54[0x6c - 0x54];
	int f6c;
	u8 pad70[0x10c - 0x70];
	s8 f10c;
	s8 f10d;
	s8 f10e;
} Ctx;

typedef struct {
	u8 pad00[0xde];
	s16 fde;
	s16 fe0;
	u8 pad_e2[0x1fa - 0xe2];
	u8 f1fa;
	u8 f1fb;
	u8 f1fc;
	u8 f1fd;
	s8 f1fe;
} Obj;

extern u8 lbl_802A2B60[];
extern s8 lbl_8022C664[];
extern u8* lbl_8022C64C[];
extern u8 lbl_802A2D20[];
extern s8 lbl_80385CC0[8];

void* fn_8001DBB8(int);
u32 fn_80015AFC(u32);
void fn_800C25B8(s16);

void fn_80087A8C(Ctx* a)
{
	s16 buf[16];
	Ent* lst;
	Obj* p;
	int n;
	int i;
	int sel;
	s16 v8;
	s16 v9;

	p = (Obj*)fn_8001DBB8(0);
	lst = (Ent*)lbl_8022C64C[lbl_8022C664[lbl_802A2B60[0x13c]]];
	if (lst != 0 && p != 0) {
		n = 0;
		if (a->f6c <= 0) {
			v8 = *(s16*)(a->f38 + 0xde);
			v9 = p->fde;
			for (i = 0; n < 16 && lst[i].f0 >= 0; i++) {
				sel = 0;
				switch (lst[i].kind) {
				case 1:
					if (p->f1fe == 0 && v8 < lst[i].val) {
						sel = 1;
					}
					break;
				case 2:
					if (v8 < lst[i].val && a->f52 == 5) {
						sel = 1;
					}
					break;
				case 3:
					if (v8 >= lst[i].val && a->f52 == 5) {
						sel = 1;
					}
					break;
				case 4:
					if (v9 < lst[i].val && a->f52 == 5) {
						sel = 1;
					}
					break;
				}
				if (sel) {
					buf[n] = i;
					n++;
				}
			}
		}
		for (i = 0; n < 16 && lst[i].f0 >= 0; i++) {
			sel = 0;
			switch (lst[i].kind) {
			case 5:
				if (a->f10c != lbl_80385CC0[*(s8*)(a->f38 + 0x1fa)]) {
					a->f10c = lbl_80385CC0[*(s8*)(a->f38 + 0x1fa)];
					sel = 1;
				}
				break;
			case 6:
				if (a->f10d != 0 && a->f10e == 0) {
					sel = 1;
				}
				break;
			case 7:
				if (a->f10e != 0) {
					sel = 1;
				}
				break;
			}
			if (sel) {
				buf[n] = i;
				n++;
			}
		}
		if (n > 0) {
			int r = n * fn_80015AFC(0);

			r = r >> 8;
			fn_800C25B8(lst[buf[r]].f0);
			a->f6c = 0x25800;
		}
		{
			u8* q = lbl_802A2D20 + ((s8)*(u8*)(a->f38 + 0x1fb) << 4);
			s16* d = (s16*)(q + 0x24);

			d[2] = *(s16*)(a->f38 + 0xde);
			d[3] = *(s16*)(a->f38 + 0xe0);
		}
	}
	a->f10d = 0;
	a->f10e = 0;
}

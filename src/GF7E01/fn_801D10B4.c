#include "types.h"

extern s32 fn_801D64BC(u32 id);
extern void *fn_801D6208(u32 id, void *out);
extern void fn_801D0E50(u32 id, void *p, u32 *out);

s32 fn_801D10B4(u32 id, u32 *out)
{
	u32 local;
	void *p;

	if (fn_801D64BC(id) == -1) {
		*out = 0;
		return 0;
	}
	p = fn_801D6208(id, &local);
	if (p == NULL) {
		*out = 0;
		return 0;
	}
	fn_801D0E50(id, p, out);
	*(u32 *)(id + 0xFA4) = *(u32 *)(*out + 0x14);
	*(u32 *)(id + 0xFA8) = *(u32 *)(*out + 0x18);
	return 0;
}

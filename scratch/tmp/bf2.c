#include "types.h"
typedef struct { u8 a:1, b:1, c:1, d:1, e:1, f:1, g:1, h:1; } BB;
void g1(u8 *p) { ((BB*)p)[176].a = 1; }
void g2(u8 *p) { ((BB*)p)[176].h = 1; }

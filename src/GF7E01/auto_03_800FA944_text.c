typedef float f32;
typedef struct { f32 x, y, z; } Vec3;
extern const f32 lbl_80389C00;
extern const f32 lbl_80389C04;

void fn_800FA944(Vec3 *out, Vec3 *p0, Vec3 *p1, Vec3 *p2, Vec3 *p3, f32 t) {
    f32 one = lbl_80389C00;
    f32 three = lbl_80389C04;
    f32 u = one - t;
    f32 u2 = u * u;
    f32 u3 = u2 * u;
    f32 tu = three * u;
    f32 tu2 = three * u2;
    f32 t2 = t * t;
    f32 t3 = t2 * t;

    out->x = u3 * p0->x + tu2 * t * p1->x + tu * t2 * p2->x + t3 * p3->x;
    out->y = u3 * p0->y + tu2 * t * p1->y + tu * t2 * p2->y + t3 * p3->y;
    out->z = u3 * p0->z + tu2 * t * p1->z + tu * t2 * p2->z + t3 * p3->z;
}

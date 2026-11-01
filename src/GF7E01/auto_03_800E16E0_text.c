typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

void fn_800E16E0(Vec3 *out, const Vec3 *a, const Vec3 *b) {
    {
        f32 dx;
        f32 dy;
        f32 dz;

        dz = a->z - b->z;
        dy = a->y - b->y;
        dx = a->x - b->x;

        out->x = dx;
        out->y = dy;
        out->z = dz;
    }
}

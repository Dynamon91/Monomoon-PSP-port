#include "dynamic_push.h"
#include <math.h>

#define MM_PUSH_EPSILON 0.0001f

static MMAabb bounds(const MMBody *b) {
    MMAabb a = {b->position.x-b->half_size.x,
                b->position.y-b->half_size.y,
                b->position.x+b->half_size.x,
                b->position.y+b->half_size.y};
    return a;
}

/* Propagate a single body's requested displacement through a chain of
 * overlapping bodies. The dominant movement axis determines push direction.
 * This deliberately does not resolve static geometry; callers run the
 * static-solid solver before accepting the resulting body positions. */
int mm_push_dynamic_bodies(MMBody *bodies, size_t count, size_t root,
                           MMVec2 displacement, unsigned max_passes) {
    if (!bodies || root >= count) return 0;
    if (fabsf(displacement.x)+fabsf(displacement.y) < MM_PUSH_EPSILON)
        return 1;
    if (count == 1) {
        bodies[root].position.x += displacement.x;
        bodies[root].position.y += displacement.y;
        return 1;
    }

    /* C99 VLA keeps the routine allocation-free on the PSP. */
    unsigned char pushed[count];
    for (size_t i=0; i<count; ++i) pushed[i]=0;
    pushed[root]=1;
    bodies[root].position.x += displacement.x;
    bodies[root].position.y += displacement.y;

    const int axis_x = fabsf(displacement.x) >= fabsf(displacement.y);
    const float direction = axis_x
        ? (displacement.x >= 0.0f ? 1.0f : -1.0f)
        : (displacement.y >= 0.0f ? 1.0f : -1.0f);
    if (!max_passes) max_passes=(unsigned)count;

    for (unsigned pass=0; pass<max_passes; ++pass) {
        int changed=0;
        for (size_t i=0; i<count; ++i) {
            if (!pushed[i]) continue;
            MMAabb a=bounds(&bodies[i]);
            for (size_t j=0; j<count; ++j) {
                if (i==j || pushed[j]) continue;
                MMAabb b=bounds(&bodies[j]);
                if (!mm_aabb_overlaps(a,b)) continue;
                float amount;
                if (axis_x) {
                    amount = direction > 0.0f
                        ? a.right-b.left : b.right-a.left;
                    bodies[j].position.x += direction*(amount+MM_PUSH_EPSILON);
                } else {
                    amount = direction > 0.0f
                        ? a.bottom-b.top : b.bottom-a.top;
                    bodies[j].position.y += direction*(amount+MM_PUSH_EPSILON);
                }
                pushed[j]=1;
                changed=1;
            }
        }
        if (!changed) break;
    }

    /* A bounded pass count must not silently report an unresolved chain. */
    for (size_t i=0; i<count; ++i)
        for (size_t j=i+1; j<count; ++j)
            if (mm_aabb_overlaps(bounds(&bodies[i]),bounds(&bodies[j])))
                return 0;
    return 1;
}

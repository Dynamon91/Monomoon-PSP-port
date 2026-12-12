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

static int overlaps_static(const MMBody *body, const MMSolid *solids,
                           size_t solid_count) {
    MMAabb a=bounds(body);
    for (size_t i=0; i<solid_count; ++i)
        if (mm_aabb_overlaps(a,solids[i].bounds)) return 1;
    return 0;
}

/* The operation is transactional: no partial chain displacement escapes if
 * a body is blocked by static geometry or the bounded propagation fails. */
int mm_push_dynamic_bodies(MMBody *bodies, size_t count, size_t root,
                           MMVec2 displacement, const MMSolid *solids,
                           size_t solid_count, unsigned max_passes) {
    if (!bodies || root>=count || (!solids && solid_count)) return 0;

    /* C99 VLA snapshots keep the operation allocation-free on PSP. */
    MMVec2 original[count];
    unsigned char pushed[count];
    for (size_t i=0; i<count; ++i) {
        original[i]=bodies[i].position;
        pushed[i]=0;
    }
    if (fabsf(displacement.x)+fabsf(displacement.y)<MM_PUSH_EPSILON)
        return 1;

    pushed[root]=1;
    bodies[root].position.x+=displacement.x;
    bodies[root].position.y+=displacement.y;

    const int axis_x=fabsf(displacement.x)>=fabsf(displacement.y);
    const float direction=axis_x
        ? (displacement.x>=0.0f?1.0f:-1.0f)
        : (displacement.y>=0.0f?1.0f:-1.0f);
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
                    amount=direction>0.0f?a.right-b.left:b.right-a.left;
                    bodies[j].position.x+=direction*(amount+MM_PUSH_EPSILON);
                } else {
                    amount=direction>0.0f?a.bottom-b.top:b.bottom-a.top;
                    bodies[j].position.y+=direction*(amount+MM_PUSH_EPSILON);
                }
                pushed[j]=1;
                changed=1;
            }
        }
        if (!changed) break;
    }

    int valid=1;
    for (size_t i=0; i<count && valid; ++i) {
        if (overlaps_static(&bodies[i],solids,solid_count)) {
            valid=0;
            break;
        }
        for (size_t j=i+1; j<count; ++j) {
            if (mm_aabb_overlaps(bounds(&bodies[i]),bounds(&bodies[j]))) {
                valid=0;
                break;
            }
        }
    }
    if (!valid)
        for (size_t i=0; i<count; ++i) bodies[i].position=original[i];
    return valid;
}

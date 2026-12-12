#include "slope_collision.h"
#include <math.h>

#define MM_SLOPE_EPSILON 0.0001f
#define MM_SLOPE_GROUND_NORMAL_Y -0.5f

static float dot(MMVec2 a, MMVec2 b) {
    return a.x*b.x+a.y*b.y;
}

unsigned mm_collision_resolve_slopes(MMBody *body, MMVec2 previous_position,
                                     const MMSlope *slopes, size_t count) {
    if (!body || (!slopes && count)) return 0;
    unsigned resolved=0;
    for (size_t i=0; i<count; ++i) {
        MMVec2 edge={slopes[i].end.x-slopes[i].start.x,
                     slopes[i].end.y-slopes[i].start.y};
        float length=sqrtf(dot(edge,edge));
        if (length<MM_SLOPE_EPSILON) continue;
        MMVec2 tangent={edge.x/length,edge.y/length};
        /* Normalize endpoint order so either segment winding is accepted. */
        if (tangent.x<0.0f) { tangent.x=-tangent.x; tangent.y=-tangent.y; }
        /* Select the upward-facing normal in screen coordinates (Y down). */
        MMVec2 normal={tangent.y,-tangent.x};
        if (normal.y>=MM_SLOPE_GROUND_NORMAL_Y) continue;

        MMVec2 from_start={body->position.x-slopes[i].start.x,
                           body->position.y-slopes[i].start.y};
        MMVec2 old_from_start={previous_position.x-slopes[i].start.x,
                               previous_position.y-slopes[i].start.y};
        float support=fabsf(normal.x)*body->half_size.x+
                      fabsf(normal.y)*body->half_size.y;
        float gap=dot(from_start,normal);
        float old_gap=dot(old_from_start,normal);
        /* Only land from the upper side; do not pull bodies up through a
         * slope when they approach from below. Existing resting contact is
         * retained within epsilon to prevent one-frame grounding flicker. */
        if (gap>support+MM_SLOPE_EPSILON ||
            old_gap<support-MM_SLOPE_EPSILON) continue;

        float along=dot(from_start,tangent);
        float tangent_support=fabsf(tangent.x)*body->half_size.x+
                              fabsf(tangent.y)*body->half_size.y;
        if (along < -tangent_support || along > length+tangent_support)
            continue;

        float correction=support-gap;
        body->position.x+=normal.x*correction;
        body->position.y+=normal.y*correction;
        float into=dot(body->velocity,normal);
        if (into<0.0f) {
            body->velocity.x-=normal.x*into;
            body->velocity.y-=normal.y*into;
        }
        if (normal.y<MM_SLOPE_GROUND_NORMAL_Y) body->hit_floor=1;
        if (normal.x>0.5f) body->hit_left=1;
        if (normal.x< -0.5f) body->hit_right=1;
        ++resolved;
    }
    return resolved;
}

unsigned mm_collision_move_with_slopes(MMBody *body,
                                       const MMSolid *solids, size_t solid_count,
                                       const MMSlope *slopes, size_t slope_count,
                                       float delta_seconds,
                                       unsigned max_resolve_attempts) {
    if (!body || (!solids && solid_count) || (!slopes && slope_count) ||
        delta_seconds<=0.0f) return 0;
    const MMVec2 previous_position=body->position;
    mm_collision_move_aabb(body,solids,solid_count,delta_seconds,
                           max_resolve_attempts);
    return mm_collision_resolve_slopes(body,previous_position,slopes,slope_count);
}

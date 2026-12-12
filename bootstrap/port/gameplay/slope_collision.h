#ifndef MONOMOON_SLOPE_COLLISION_H
#define MONOMOON_SLOPE_COLLISION_H
#include "collision_world.h"

typedef struct {
    MMVec2 start;
    MMVec2 end;
} MMSlope;

/* Resolve a body that crossed onto an upward-facing line segment during the
 * last movement step. previous_position is the body centre before that step.
 * The AABB support radius is used; velocity into the slope is projected away,
 * retaining tangential motion. Returns the number of resolved contacts. */
unsigned mm_collision_resolve_slopes(MMBody *body, MMVec2 previous_position,
                                     const MMSlope *slopes, size_t slope_count);

/* Integrated movement entry point: swept static AABB movement first, then
 * finite upward-slope landing resolution using the pre-move body position.
 * Contact flags are reset by the static pass and slope contacts are added.
 * Returns the number of slope contacts resolved. */
unsigned mm_collision_move_with_slopes(MMBody *body,
                                       const MMSolid *solids, size_t solid_count,
                                       const MMSlope *slopes, size_t slope_count,
                                       float delta_seconds,
                                       unsigned max_resolve_attempts);
#endif

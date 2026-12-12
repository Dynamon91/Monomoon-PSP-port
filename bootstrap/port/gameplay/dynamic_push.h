#ifndef MONOMOON_DYNAMIC_PUSH_H
#define MONOMOON_DYNAMIC_PUSH_H
#include "collision_world.h"

/* Transactionally move root and propagate pushes along the dominant axis.
 * Returns 1 if the resulting bodies do not overlap one another or any static
 * solid. On failure every body is restored to its original position.
 * This validates static geometry; it does not slide or resolve against walls. */
int mm_push_dynamic_bodies(MMBody *bodies, size_t body_count, size_t root_index,
                           MMVec2 displacement, const MMSolid *solids,
                           size_t solid_count, unsigned max_passes);
#endif

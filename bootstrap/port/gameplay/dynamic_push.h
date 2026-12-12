#ifndef MONOMOON_DYNAMIC_PUSH_H
#define MONOMOON_DYNAMIC_PUSH_H
#include "collision_world.h"

/* Move root by displacement and propagate overlap pushes along the dominant
 * axis. Returns 1 when no body overlaps remain, 0 for invalid input or an
 * unresolved overlap after max_passes. Static geometry is handled separately. */
int mm_push_dynamic_bodies(MMBody *bodies, size_t body_count, size_t root_index,
                           MMVec2 displacement, unsigned max_passes);
#endif

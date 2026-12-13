# Collision subsystem — source findings and port boundary

## Original source behavior recovered
- The original custom object solver advances at a fixed 1/60 second step.
- `max_resolve_attempts` defaults to 10.
- It computes desired frame velocities and projected object bounds before collision resolution.
- It uses rectangular ShapeCast2D checks, accumulates collision normals, and computes a sloped/tangential frame velocity from the safe collision fraction and the cross product of the normal and desired velocity.
- A second pass checks projected AABB overlap between moving PhysicsObjects and propagates X/Y pushes through a queue.

## PSP implementation
- Added an upward-facing line-segment slope contact pass using the AABB support radius, landing-side crossing checks, and projection of inward velocity onto the slope tangent. Segment endpoint order is normalized so either winding is accepted. A combined API (`mm_collision_move_with_slopes`) now captures the pre-move centre, runs the swept static AABB pass, and then resolves slope landing contacts.
- Swept AABB time-of-impact against static axis-aligned rectangles.
- Earliest-hit selection, tangential sliding, and four contact flags.
- Configurable iterative resolution (default 10).
- Minimum-translation-vector recovery for pre-existing static-solid overlaps.
- Resting-contact detection preserves floor/ceiling/wall contact flags when a body is stationary or exactly touching a solid, so grounded state does not flicker between fixed ticks.
- Simultaneous X/Y collision normals for exact diagonal corner impacts, including merging equal-time contacts from separate solids. This avoids arbitrarily choosing one axis at a corner.

## Verification boundary
The static-collision host suite contains six cases: floor, wall with tangential motion, unobstructed movement, initial floor overlap, initial wall overlap, and diagonal corner impact. The slope suite contains four cases: direct landing on an ascending ramp with tangential velocity projection, rejecting an underside approach, ignoring a vertical segment, and landing after the integrated static movement sweep. A separate fixed-step simulation suite adds three tests for multi-tick advancement, equivalent 30 Hz/60 Hz render cadence, and bounded catch-up backlog. Workflow run 49047792491 passed all five host suites. The first slope CI attempt exposed an incorrect expected tangent direction in the test assertion; the assertion was corrected, and workflow run 49013522334 passed all four test groups.

## Known gaps — not parity
- No arbitrary convex/concave shapes; slope support is currently a separate line-segment landing pass, not continuous ShapeCast2D collision. It must be called after the movement step and is not yet wired into the main PSP harness.
- Static overlap correction uses a minimum-translation axis, not the original ShapeCast2D normal accumulation.
- No moving-object push queue or push acceptance rules.
- No moving platforms, room activation, or per-object target-velocity integration.
- Not yet integrated with a reconstructed MONOMOON room.

Next: wire the combined movement API into the PSP fixed-step scene update, then replace the simplified body-push prototype with the source-faithful push queue.

## Dynamic-body push prototype
- Added an allocation-free C99 push-chain routine for a selected moving body.
- It applies the requested displacement to the root, then propagates overlap displacement to contacted bodies along the dominant movement axis.
- The bounded pass count prevents an unbounded chain walk; unresolved overlaps return failure rather than being reported as success.
- Host regression cases cover a three-body horizontal chain, a vertical push, and an isolated body.
- The routine now checks every proposed body AABB against static solids and rejects the whole push transaction if any body would enter a wall; on rejection, all body positions are restored. Regression coverage includes a wall-blocked three-body chain and invalid solid input.
- This is still not full original-physics parity: blocked chains are rolled back rather than sliding around walls, and mass/weight, push resistance, diagonal corner constraints, moving-platform interactions, and the original queue acceptance rules remain unimplemented.

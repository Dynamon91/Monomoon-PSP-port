# Collision subsystem — source findings and port boundary

## Original source behavior recovered
- The original custom object solver advances at a fixed 1/60 second step.
- `max_resolve_attempts` defaults to 10.
- It computes desired frame velocities and projected object bounds before collision resolution.
- It uses rectangular ShapeCast2D checks, accumulates collision normals, and computes a sloped/tangential frame velocity from the safe collision fraction and the cross product of the normal and desired velocity.
- A second pass checks projected AABB overlap between moving PhysicsObjects and propagates X/Y pushes through a queue.

## PSP implementation
The portable C foundation currently provides:
- swept AABB time-of-impact against static axis-aligned rectangles;
- earliest-hit selection and tangential sliding;
- left/right/ceiling/floor contact flags;
- configurable iterative resolution (default 10);
- minimum-translation-vector recovery for pre-existing static-solid overlaps, before the frame sweep;
- deterministic axis selection for equal-penetration cases.

The host tests cover floor and wall sweeps, unobstructed movement, and initial overlap recovery against both a floor and a wall.

## Known gaps — not parity
- No arbitrary convex/concave shapes or slope normals.
- Initial overlap correction currently handles static AABBs only and uses a minimum-translation axis; it does not reproduce the original ShapeCast2D normal accumulation.
- No moving-object push queue or push acceptance rules.
- No moving platforms, room activation, or per-object target-velocity integration.
- The module is not yet integrated with a real reconstructed MONOMOON room or the player-motion harness's flat-floor scene.

Next: port the original normal-based slope response and dynamic-object push propagation while retaining 60 Hz update semantics.

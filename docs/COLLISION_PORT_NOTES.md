# Collision subsystem — source findings and port boundary

## Original source behavior recovered
- The original custom object solver advances at a fixed 1/60 second step.
- `max_resolve_attempts` defaults to 10.
- It computes desired frame velocities and projected object bounds before collision resolution.
- It uses rectangular ShapeCast2D checks, accumulates collision normals, and computes a sloped/tangential frame velocity from the safe collision fraction and the cross product of the normal and desired velocity.
- A second pass checks projected AABB overlap between moving PhysicsObjects and propagates X/Y pushes through a queue.

## PSP implementation
- Swept AABB time-of-impact against static axis-aligned rectangles.
- Earliest-hit selection, tangential sliding, and four contact flags.
- Configurable iterative resolution (default 10).
- Minimum-translation-vector recovery for pre-existing static-solid overlaps.
- Simultaneous X/Y collision normals for exact diagonal corner impacts, including merging equal-time contacts from separate solids. This avoids arbitrarily choosing one axis at a corner.

## Verification boundary
The host suite now contains six collision cases: floor, wall with tangential motion, unobstructed movement, initial floor overlap, initial wall overlap, and diagonal corner impact. The new corner case and the overlap regressions are awaiting CI execution; do not describe them as passed until a workflow run confirms it.

## Known gaps — not parity
- No arbitrary convex/concave shapes or continuous slope normals.
- Static overlap correction uses a minimum-translation axis, not the original ShapeCast2D normal accumulation.
- No moving-object push queue or push acceptance rules.
- No moving platforms, room activation, or per-object target-velocity integration.
- Not yet integrated with a reconstructed MONOMOON room.

Next: port the original normal-based slope response and dynamic-object push propagation while retaining 60 Hz update semantics.

## Dynamic-body push prototype
- Added an allocation-free C99 push-chain routine for a selected moving body.
- It applies the requested displacement to the root, then propagates overlap displacement to contacted bodies along the dominant movement axis.
- The bounded pass count prevents an unbounded chain walk; unresolved overlaps return failure rather than being reported as success.
- Host regression cases cover a three-body horizontal chain, a vertical push, and an isolated body.
- This is a first propagation primitive, not full original-physics parity: it does not yet test pushed bodies against static solids, model mass/weight or push resistance, handle diagonal corner push constraints, or reproduce the original queue acceptance rules. Callers must validate the resulting positions against static geometry.

# Collision subsystem — source findings and port boundary

## Original source behavior recovered

The exported Godot scripts reconstructed from the supplied PCK contain `PhysicsController` and `PhysicsObject`.

- The controller advances its custom object solver at a fixed `1.0 / 60.0` second step.
- `max_resolve_attempts` defaults to 10.
- It computes desired frame velocities and projected object bounds before collision resolution.
- It uses a rectangular ShapeCast2D, updates the cast transform, and performs up to 10 shape-cast checks per object in a pass.
- Collision normals are accumulated and normalized. The source calculates a sloped/tangential frame velocity from the safe collision fraction and the cross product of the normal and desired velocity.
- It tracks separate wall-stop flags for X and Y.
- A second pass checks projected AABB overlap between moving PhysicsObjects and attempts to propagate X/Y pushes through a queue. The outer resolver repeats while pushed objects remain, up to the configured attempt limit.
- After resolution, desired frame displacement is applied to each object's position.

The custom physics object defaults its local rectangle to -16..+16 on both axes unless exported scene values override them. Its collision offset is derived from the rectangle's center.

## PSP implementation milestone

`bootstrap/port/gameplay/collision_world.c` currently implements a narrower foundation:

- swept AABB time-of-impact against static axis-aligned rectangles;
- earliest-hit selection;
- separation by collision normal;
- remaining tangential displacement (wall/floor sliding);
- left/right/ceiling/floor contact flags;
- configurable iterative resolution count.

The module is portable C and builds with the PSP toolchain. Three host tests cover floor stopping, wall stopping with tangential motion, and unobstructed movement.

## Known gaps — do not treat as parity

- No arbitrary convex/concave shapes or slope normals.
- No initial-overlap depenetration.
- No moving-object push queue or push acceptance rules.
- No moving platforms, room activation, or per-object target-velocity integration.
- No direct integration with the PSP motion harness's flat-floor demo yet.

Next work should port the original normal-based slope response and push propagation while retaining the original 60 Hz update semantics.
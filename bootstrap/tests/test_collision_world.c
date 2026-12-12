#include "collision_world.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    MMSolid floor={{-100.0f,50.0f,100.0f,70.0f}};
    MMBody b={{0.0f,0.0f},{5.0f,5.0f},{0.0f,100.0f},0,0,0,0};
    mm_collision_move_aabb(&b,&floor,1,1.0f,10);
    assert(b.hit_floor && b.velocity.y==0.0f);
    assert(b.position.y<=45.01f && b.position.y>=44.9f);
    MMSolid wall={{20.0f,-100.0f,40.0f,100.0f}};
    b=(MMBody){{0.0f,0.0f},{5.0f,5.0f},{100.0f,30.0f},0,0,0,0};
    mm_collision_move_aabb(&b,&wall,1,1.0f,10);
    assert(b.hit_right && b.velocity.x==0.0f);
    assert(b.position.x<=15.01f && b.position.y>29.0f);
    b=(MMBody){{0.0f,0.0f},{5.0f,5.0f},{10.0f,0.0f},0,0,0,0};
    mm_collision_move_aabb(&b,0,0,1.0f,10);
    assert(b.position.x==10.0f);
    /* Starting embedded in the floor must be separated before movement. */
    b=(MMBody){{0.0f,48.0f},{5.0f,5.0f},{0.0f,0.0f},0,0,0,0};
    mm_collision_move_aabb(&b,&floor,1,1.0f/60.0f,10);
    assert(b.hit_floor && b.position.y<45.0f);
    /* Starting embedded in a wall must be ejected and horizontal velocity stopped. */
    b=(MMBody){{22.0f,0.0f},{5.0f,5.0f},{50.0f,0.0f},0,0,0,0};
    mm_collision_move_aabb(&b,&wall,1,1.0f/60.0f,10);
    assert(b.hit_right && b.velocity.x==0.0f && b.position.x<15.0f);
    puts("collision_world: 5 tests passed"); return 0;
}

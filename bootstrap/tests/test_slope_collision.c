#include "slope_collision.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

static int near(float a,float b) { return fabsf(a-b)<0.02f; }

int main(void) {
    /* Ramp rises 10 units over 20 units to the right. */
    MMSlope ramp={{0.0f,20.0f},{20.0f,10.0f}};
    MMBody body={{10.0f,8.0f},{5.0f,5.0f},{0.0f,100.0f},0,0,0,0};
    MMVec2 previous={10.0f,-5.0f};
    assert(mm_collision_resolve_slopes(&body,previous,&ramp,1)==1);
    assert(body.hit_floor);
    /* Normal velocity is removed; tangential motion remains. */
    assert(body.velocity.y<100.0f && body.velocity.x<0.0f);
    assert(near(body.velocity.x,-40.0f));
    assert(near(body.velocity.y,20.0f));

    /* A body approaching from below must not be snapped through the ramp. */
    MMBody below={{10.0f,30.0f},{5.0f,5.0f},{0.0f,-20.0f},0,0,0,0};
    MMVec2 below_previous={10.0f,35.0f};
    assert(mm_collision_resolve_slopes(&below,below_previous,&ramp,1)==0);
    assert(below.position.y==30.0f);

    /* A vertical segment is not treated as a floor slope. */
    MMSlope vertical={{5.0f,0.0f},{5.0f,20.0f}};
    MMBody untouched={{0.0f,10.0f},{2.0f,2.0f},{0.0f,0.0f},0,0,0,0};
    assert(mm_collision_resolve_slopes(&untouched,(MMVec2){0.0f,10.0f},
                                       &vertical,1)==0);
    puts("slope_collision: 3 tests passed");
    return 0;
}

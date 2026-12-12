#include "dynamic_push.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    MMBody chain[3] = {
        {{0.0f,0.0f},{5.0f,5.0f},{0.0f,0.0f},0,0,0,0},
        {{9.0f,0.0f},{5.0f,5.0f},{0.0f,0.0f},0,0,0,0},
        {{18.0f,0.0f},{5.0f,5.0f},{0.0f,0.0f},0,0,0,0}
    };
    assert(mm_push_dynamic_bodies(chain,3,0,(MMVec2){2.0f,0.0f},8));
    assert(chain[0].position.x==2.0f);
    assert(chain[1].position.x>12.0f);
    assert(chain[2].position.x>21.0f);
    assert(!mm_aabb_overlaps(
        (MMAabb){chain[0].position.x-5,chain[0].position.y-5,
                 chain[0].position.x+5,chain[0].position.y+5},
        (MMAabb){chain[1].position.x-5,chain[1].position.y-5,
                 chain[1].position.x+5,chain[1].position.y+5}));

    MMBody vertical[2] = {
        {{0.0f,0.0f},{4.0f,4.0f},{0.0f,0.0f},0,0,0,0},
        {{0.0f,7.0f},{4.0f,4.0f},{0.0f,0.0f},0,0,0,0}
    };
    assert(mm_push_dynamic_bodies(vertical,2,0,(MMVec2){0.0f,1.0f},4));
    assert(vertical[1].position.y>8.0f);

    MMBody isolated={ {0.0f,0.0f},{2.0f,2.0f},{0.0f,0.0f},0,0,0,0 };
    assert(mm_push_dynamic_bodies(&isolated,1,0,(MMVec2){3.0f,4.0f},1));
    assert(isolated.position.x==3.0f && isolated.position.y==4.0f);
    puts("dynamic_push: 3 tests passed");
    return 0;
}

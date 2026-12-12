#include "dynamic_push.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    MMBody chain[3] = {
        {{0.0f,0.0f},{5.0f,5.0f},{0.0f,0.0f},0,0,0,0},
        {{9.0f,0.0f},{5.0f,5.0f},{0.0f,0.0f},0,0,0,0},
        {{18.0f,0.0f},{5.0f,5.0f},{0.0f,0.0f},0,0,0,0}
    };
    assert(mm_push_dynamic_bodies(chain,3,0,(MMVec2){2.0f,0.0f},0,0,8));
    assert(chain[0].position.x==2.0f);
    assert(chain[1].position.x>12.0f);
    assert(chain[2].position.x>21.0f);

    MMBody vertical[2] = {
        {{0.0f,0.0f},{4.0f,4.0f},{0.0f,0.0f},0,0,0,0},
        {{0.0f,7.0f},{4.0f,4.0f},{0.0f,0.0f},0,0,0,0}
    };
    assert(mm_push_dynamic_bodies(vertical,2,0,(MMVec2){0.0f,1.0f},0,0,4));
    assert(vertical[1].position.y>8.0f);

    MMBody isolated={ {0.0f,0.0f},{2.0f,2.0f},{0.0f,0.0f},0,0,0,0 };
    assert(mm_push_dynamic_bodies(&isolated,1,0,(MMVec2){3.0f,4.0f},0,0,1));
    assert(isolated.position.x==3.0f && isolated.position.y==4.0f);

    /* A wall blocks the trailing body: the complete chain must roll back. */
    MMBody blocked[3] = {
        {{0.0f,0.0f},{5.0f,5.0f},{0.0f,0.0f},0,0,0,0},
        {{9.0f,0.0f},{5.0f,5.0f},{0.0f,0.0f},0,0,0,0},
        {{18.0f,0.0f},{5.0f,5.0f},{0.0f,0.0f},0,0,0,0}
    };
    MMSolid wall={{25.0f,-10.0f,40.0f,10.0f}};
    assert(!mm_push_dynamic_bodies(blocked,3,0,(MMVec2){2.0f,0.0f},&wall,1,8));
    assert(blocked[0].position.x==0.0f);
    assert(blocked[1].position.x==9.0f);
    assert(blocked[2].position.x==18.0f);

    /* Invalid solid pointer is rejected without changing the root. */
    assert(!mm_push_dynamic_bodies(&isolated,1,0,(MMVec2){1.0f,0.0f},0,1,1));
    assert(isolated.position.x==3.0f && isolated.position.y==4.0f);
    puts("dynamic_push: 5 tests passed");
    return 0;
}

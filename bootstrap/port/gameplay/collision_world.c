#include "collision_world.h"
#include <math.h>
#define MM_EPSILON 0.0001f
#define MM_CORNER_EPSILON 0.00001f
typedef struct { float t; MMVec2 normal; int hit; } SweepHit;
static MMAabb body_bounds(const MMBody *b) {
    MMAabb r = {b->position.x-b->half_size.x, b->position.y-b->half_size.y,
                b->position.x+b->half_size.x, b->position.y+b->half_size.y};
    return r;
}
int mm_aabb_overlaps(MMAabb a, MMAabb b) {
    return a.left < b.right && a.right > b.left &&
           a.top < b.bottom && a.bottom > b.top;
}
static void set_contact(MMBody *b, MMVec2 n) {
    if (n.x < 0.0f) b->hit_right=1;
    if (n.x > 0.0f) b->hit_left=1;
    if (n.y < 0.0f) b->hit_floor=1;
    if (n.y > 0.0f) b->hit_ceiling=1;
}
static int depenetrate(MMBody *b,const MMSolid *solids,size_t count,unsigned passes) {
    int corrected=0;
    for (unsigned p=0;p<passes;++p) {
        int found=0;
        MMAabb a=body_bounds(b);
        for (size_t i=0;i<count;++i) {
            MMAabb s=solids[i].bounds;
            if (!mm_aabb_overlaps(a,s)) continue;
            float left=a.right-s.left, right=s.right-a.left;
            float up=a.bottom-s.top, down=s.bottom-a.top;
            float m=left; MMVec2 n={-1.0f,0.0f}; int axis=0;
            if (right<m) {m=right;n.x=1.0f;n.y=0.0f;axis=0;}
            if (up<m) {m=up;n.x=0.0f;n.y=-1.0f;axis=1;}
            if (down<m) {m=down;n.x=0.0f;n.y=1.0f;axis=1;}
            if (axis==0) { b->position.x+=n.x*(m+MM_EPSILON); b->velocity.x=0.0f; }
            else { b->position.y+=n.y*(m+MM_EPSILON); b->velocity.y=0.0f; }
            set_contact(b,n); corrected=1; found=1; a=body_bounds(b);
        }
        if (!found) break;
    }
    return corrected;
}
static SweepHit sweep_one(MMAabb moving, MMVec2 delta, MMAabb target) {
    SweepHit out = {1.0f,{0.0f,0.0f},0};
    float xe, xx, ye, yx;
    if (delta.x > 0.0f) { xe=(target.left-moving.right)/delta.x; xx=(target.right-moving.left)/delta.x; }
    else if (delta.x < 0.0f) { xe=(target.right-moving.left)/delta.x; xx=(target.left-moving.right)/delta.x; }
    else { if (moving.right<=target.left || moving.left>=target.right) return out; xe=-INFINITY; xx=INFINITY; }
    if (delta.y > 0.0f) { ye=(target.top-moving.bottom)/delta.y; yx=(target.bottom-moving.top)/delta.y; }
    else if (delta.y < 0.0f) { ye=(target.bottom-moving.top)/delta.y; yx=(target.top-moving.bottom)/delta.y; }
    else { if (moving.bottom<=target.top || moving.top>=target.bottom) return out; ye=-INFINITY; yx=INFINITY; }
    float entry=fmaxf(xe,ye), leave=fminf(xx,yx);
    if (entry>leave || entry<0.0f || entry>1.0f) return out;
    /* At an exact corner both contact normals are valid. Preserve both
       instead of arbitrarily selecting one axis and allowing corner snagging. */
    if (fabsf(xe-ye)<=MM_CORNER_EPSILON) {
        out.normal.x=delta.x>0.0f?-1.0f:1.0f;
        out.normal.y=delta.y>0.0f?-1.0f:1.0f;
    } else if (xe>ye) out.normal.x=delta.x>0.0f?-1.0f:1.0f;
    else out.normal.y=delta.y>0.0f?-1.0f:1.0f;
    out.t=entry; out.hit=1; return out;
}
static void detect_resting_contacts(MMBody *body,const MMSolid *solids,size_t count) {
    MMAabb a=body_bounds(body);
    for(size_t i=0;i<count;++i) {
        MMAabb s=solids[i].bounds;
        int ox=a.left<s.right-MM_EPSILON && a.right>s.left+MM_EPSILON;
        int oy=a.top<s.bottom-MM_EPSILON && a.bottom>s.top+MM_EPSILON;
        if(ox && fabsf(a.bottom-s.top)<=MM_EPSILON && body->velocity.y>=0.0f) body->hit_floor=1;
        if(ox && fabsf(a.top-s.bottom)<=MM_EPSILON && body->velocity.y<=0.0f) body->hit_ceiling=1;
        if(oy && fabsf(a.right-s.left)<=MM_EPSILON && body->velocity.x>=0.0f) body->hit_left=1;
        if(oy && fabsf(a.left-s.right)<=MM_EPSILON && body->velocity.x<=0.0f) body->hit_right=1;
    }
}
void mm_collision_move_aabb(MMBody *body,const MMSolid *solids,size_t count,
                            float dt,unsigned attempts) {
    if (!body || (!solids && count) || dt<=0.0f) return;
    body->hit_left=body->hit_right=body->hit_ceiling=body->hit_floor=0;
    if (!attempts) attempts=10;
    depenetrate(body,solids,count,attempts);
    MMVec2 remaining={body->velocity.x*dt,body->velocity.y*dt};
    for (unsigned pass=0;pass<attempts;++pass) {
        if (fabsf(remaining.x)+fabsf(remaining.y)<MM_EPSILON) break;
        SweepHit closest={1.0f,{0.0f,0.0f},0}; MMAabb box=body_bounds(body);
        for (size_t i=0;i<count;++i) {
            SweepHit h=sweep_one(box,remaining,solids[i].bounds);
            if (h.hit && (!closest.hit || h.t<closest.t)) closest=h;
            else if (h.hit && closest.hit && fabsf(h.t-closest.t)<=MM_CORNER_EPSILON) {
                if (h.normal.x!=0.0f) closest.normal.x=h.normal.x;
                if (h.normal.y!=0.0f) closest.normal.y=h.normal.y;
            }
        }
        if (!closest.hit) { body->position.x+=remaining.x; body->position.y+=remaining.y; break; }
        float travel=sqrtf(remaining.x*remaining.x+remaining.y*remaining.y);
        float eps=travel>MM_EPSILON?MM_EPSILON/travel:MM_EPSILON;
        float safe=closest.t>eps?closest.t-eps:0.0f;
        body->position.x+=remaining.x*safe; body->position.y+=remaining.y*safe;
        remaining.x*=1.0f-safe; remaining.y*=1.0f-safe;
        set_contact(body,closest.normal);
        if (closest.normal.x!=0.0f) { remaining.x=0.0f; body->velocity.x=0.0f; }
        if (closest.normal.y!=0.0f) { remaining.y=0.0f; body->velocity.y=0.0f; }
    }
    detect_resting_contacts(body,solids,count);
}

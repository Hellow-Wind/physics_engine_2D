// src/physics/collision.h
#ifndef COLLISION_H
#define COLLISION_H

#include "body.h"

//AABB
static inline int aabb_overlap(const RigidBody *a,const RigidBody *b,Vec2 *normal,float *penetration){
    float ax0 = a->position.x - a->width * 0.5f;
    float ax1 = a->position.x + a->width * 0.5f;
    float ay0 = a->position.y - a->height * 0.5f;
    float ay1 = a->position.y + a->height * 0.5f;

    float bx0 = b->position.x - b->width * 0.5f;
    float bx1 = b->position.x + b->width * 0.5f;
    float by0 = b->position.y - b->height * 0.5f;
    float by1 = b->position.y + b->height * 0.5f;

    //检查相交
    if(ax1<=bx0 || ax0>=bx1)return 0;
    if(ay1<=by0 || ay0>=by1)return 0;

    //香蕉
    float px = (ax1<bx1 ? ax1-bx0 : bx1-ax0);
    float py = (ay1<by1 ? ay1-by0 : by1-ay0);

    if(px<py){
        *penetration = px;
        *normal = (a->position.x < b->position.x) ? vec2(1,0) : vec2(-1,0);
    }else{
        *penetration = py;
        *normal = (a->position.y < b->position.y) ? vec2(0,1) : vec2(0,-1);
    }
    return 1;
}

#endif

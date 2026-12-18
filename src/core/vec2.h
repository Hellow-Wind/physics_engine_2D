// src/core/vec2.h
#ifndef VEC2_H
#define VEC2_H

#include <math.h>

typedef struct{
    float x,y;
}Vec2;

//构造
static inline Vec2 vec2(float x,float y){
    Vec2 v = {x,y};
    return v;
}

//加法
static inline Vec2 vec2_add(Vec2 a,Vec2 b){
    return vec2(a.x+b.x,a.y+b.y);
}

//减法
static inline Vec2 vec2_sub(Vec2 a,Vec2 b){
    return vec2(a.x-b.x,a.y-b.y);
}

//数乘
static inline Vec2 vec2_scale(Vec2 a,float s){
    return vec2(a.x*s,a.y*s);
}

//点乘
static inline float vec2_dot(Vec2 a,Vec2 b){
    return a.x*b.x + a.y*b.y;
}

//叉乘（模）
static inline float vec2_cross(Vec2 a,Vec2 b){
    return a.x*b.y - a.y*b.x;
}

//模长
static inline float vec2_length(Vec2 a){
    return sqrtf(a.x*a.x + a.y*a.y);
}

//归一化
static inline Vec2 vec2_normalize(Vec2 a){
    float len = vec2_length(a) + 1e-8f;//防nan，抄自chipmunk2d
    return vec2(a.x/len,a.y/len);
}

//法向量（逆时针）
static inline Vec2 vec2_perp(Vec2 a){
    return vec2(-a.y,a.x);
}

//旋转(逆时针)
static inline Vec2 vec2_rotate(Vec2 v,float angle){
    float c = cosf(angle);
    float s = sinf(angle);
    return vec2(v.x*c-v.y*s,v.x*s+v.y*c);
}


#endif
// src/core/vec2_array.h
#ifndef VEC2_ARRAY_H
#define VEC2_ARRAY_H

#include <stdlib.h>
#include <string.h>
#include "vec2.h"

typedef struct{
    Vec2 *data;
    int count ;
    int capacity;
}Vec2Array;

//构造
static inline Vec2Array *vec2arr_create(/*int n*/){
    Vec2Array *a = (Vec2Array *)malloc(sizeof(Vec2Array));
    a->capacity = 8;//回头用宏改成默认8可输入
    a->count = 0;
    a->data = 0;
    a->data = (Vec2 *)malloc(sizeof(Vec2)*a->capacity);
    return a;
}

//释放
static inline void vec2arr_destroy(Vec2Array *a){
    free(a->data);
    free(a);
}

//添加元素
static inline void vec2arr_push(Vec2Array *a,Vec2 v){
    if(a->count == a->capacity){                          //扩容
        a->capacity *= 2;//抄自vector平均时间复杂度o(1);
        a->data = (Vec2 *)realloc(a->data,sizeof(Vec2)*a->capacity);
    }
    a->data[a->count] = v;
    a->count++;
}

#endif
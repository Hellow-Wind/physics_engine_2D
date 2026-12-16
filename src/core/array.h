// src/core/array.h
#ifndef ARRAY_H
#define ARRAY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

typedef struct{
    void *data;
    int count ;
    int capacity;
    size_t elemSize;
}DynArray;

//构造
static inline DynArray *dynarr_create(size_t elemSize,int initialCapacity){//后面有时间改成宏定义
    if(initialCapacity <= 0){
        fprintf(stderr, "dynarr_create: invalid initialCapacity %d\n", initialCapacity);
        abort();
    }
    DynArray *a = (DynArray *)malloc(sizeof(DynArray));
    a->elemSize = elemSize;
    a->capacity = initialCapacity;//回头用宏改成默认8可输入
    a->count = 0;
    a->data = malloc(a->elemSize*a->capacity);
    return a;
}

//释放
static inline DynArray *dynarr_destroy(DynArray *a){
    free(a->data);
    free(a);
    return NULL;//防悬空
}

//添加元素
static inline void dynarr_push_back(DynArray *a,const void *elem){
    if(a->count == a->capacity){
        int newCap = a->capacity * 2;//抄自vector平均时间复杂度o(1);
        void *tmp = realloc(a->data,a->elemSize*newCap);
        if(!tmp){
            fprintf(stderr, "dynarray: realloc failed\n");
            abort();
        }
        a->data = tmp;
        a->capacity = newCap;
    }
    char *dest = (char *)a->data + a->count*a->elemSize;//void *不能索引，靠1字节的char计算位数
    memcpy(dest,elem,a->elemSize);
    a->count++;
}

//去除末尾（有空加）
//static inline void dynarr_pop_back(DynArray *a){}

//啊啊啊啊没有模板好难受wwwwwwwww
//索引
static inline void *dynarr_at(const DynArray *a,int i){
    assert(i >= 0 && i < a->count);    //越界检查
    return (char *)a->data + i*a->elemSize;
}

//修改
static inline void dynarr_set(DynArray *a,int i,const void *elem){
    assert(i >= 0 && i < a->count);
    char *dest = (char *)a->data + i*a->elemSize;
    memcpy(dest,elem,a->elemSize);
}

//删除并拿最后一个->o(1)
static inline void dynarr_remove(DynArray *a,int i){
    assert(i >= 0 && i < a->count);
    int lastIdx = a->count-1;
    if(i!=lastIdx){
        char *dest = (char *)a->data + i*a->elemSize;
        char *last = (char *)a->data + (a->count-1)*a->elemSize;
        memcpy(dest,last,a->elemSize);
    }
    a->count--;
}

//清空o(1)
static inline void dynarr_clear(DynArray *a){
    a->count = 0;
}

#endif
#include <stdio.h>
#include "src/core/array.h"
#include "src/core/vec2.h"

static void test_push(){
    printf("=== test_push ===\n");
    DynArray *a = dynarr_create(sizeof(Vec2),4);
    for(int i=0;i<20;++i){
        Vec2 v = vec2((float)i,(float)i*10);
        dynarr_push_back(a,&v);
    }
    printf("count = %d, capacity = %d\n",a->count,a->capacity);
    Vec2 *first = (Vec2 *)dynarr_at(a,0);
    Vec2 *last = (Vec2 *)dynarr_at(a,19);
    printf("first=(%.1f,%.1f) last=(%.1f,%.1f)\n",first->x, first->y, last->x, last->y);
    a = dynarr_destroy(a);
}

static void test_at(){
    printf("=== test_at ===\n");
    DynArray *a = dynarr_create(sizeof(Vec2),4);
    for(int i=0;i<20;++i){
        Vec2 v = vec2((float)i,(float)i*10);
        dynarr_push_back(a,&v);
    }
    Vec2 *p = (Vec2 *)dynarr_at(a,1);
    printf("at(1) = (%.1f, %.1f)\n", p->x, p->y);

    p->x = 99;
    Vec2 *p2 = (Vec2 *)dynarr_at(a,1);
    printf("after modify = (%.1f, %.1f)\n", p2->x, p2->y);
    a = dynarr_destroy(a);
}

static void test_set(){
    printf("=== test_set ===\n");
    DynArray *a = dynarr_create(sizeof(Vec2),4);
    for(int i=0;i<20;++i){
        Vec2 v = vec2((float)i,(float)i*10);
        dynarr_push_back(a,&v);
    }
    Vec2 nv = vec2(999,888);
    dynarr_set(a,1,&nv);
    Vec2 *p = (Vec2 *)dynarr_at(a,1);
    printf("after set = (%.1f, %.1f)\n", p->x, p->y);
    a = dynarr_destroy(a);
}

static void test_remove(){
    printf("=== test_remove ===\n");
    DynArray *a = dynarr_create(sizeof(Vec2),4);
    for(int i=0;i<20;++i){
        Vec2 v = vec2((float)i,(float)i*10);
        dynarr_push_back(a,&v);
    }//删第一个swap
    dynarr_remove(a,1);
    printf("count=%d\n", a->count);//4
    Vec2 *p1 = (Vec2 *)dynarr_at(a,1);
    Vec2 *plast = (Vec2 *)dynarr_at(a, 3);
    printf("after remove(1): a[1]=(%.1f,%.1f) a[3]=(%.1f,%.1f)\n",p1->x, p1->y, plast->x, plast->y); 
    a = dynarr_destroy(a);
}

static void test_clear(){
    printf("=== test_clear ===\n");
    DynArray *a = dynarr_create(sizeof(Vec2),4);
    for(int i=0;i<20;++i){
        Vec2 v = vec2((float)i,(float)i*10);
        dynarr_push_back(a,&v);
    }
    dynarr_clear(a);
    printf("after clear: count=%d\n", a->count); 
    // clear 后还能 push（复用了容量）
    Vec2 v = vec2(7, 8);
    dynarr_push_back(a, &v);
    printf("after push: count=%d\n", a->count);    // 1
    Vec2 *p = (Vec2 *)dynarr_at(a, 0);
    printf("a[0]=(%.1f,%.1f)\n", p->x, p->y);      // (7, 8)
    a = dynarr_destroy(a);
}

int main(){
    test_push();
    test_at();
    test_set();
    test_remove();
    test_clear();
    return 0;
}

//gcc test_dynarray.c -o test_dynarray -Wall -Wextra -lm -fsanitize=address,undefined -g
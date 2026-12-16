#include <stdio.h>
#include "src/core/vec2_array.h"

int main(){
    Vec2Array *a = vec2arr_create();

    for(int i=0;i<20;++i){
        vec2arr_push(a,vec2((float)i,(float)i*2));
    }

    printf("count = %d, capacity = %d\n",a->count,a->capacity);
    printf("first: (%.1f,%.1f)\n",a->data[0].x,a->data[0].y);
    printf("last: (%.1f,%.1f)\n",a->data[19].x,a->data[19].y);

    vec2arr_destroy(a);
    return 0;
}

//gcc test_array.c -o test_array -Wall -Wextra -lm -fsanitize=address,undefined -g
#include <stdio.h>
#include <math.h>
#include "src/core/vec2.h"

int main(){
    /*
    Vec2 a = vec2(1,0);
    Vec2 b = vec2(0,1);

    Vec2 c = vec2_add(a,b);
    printf("add: (%.1f,%.1f)\n",c.x,c.y);

    float d = vec2_dot(a,b);
    printf("dot: %.1f\n",d);

    float cr = vec2_cross(a,b);
    printf("dot: %.1f\n",cr);
    */
    /*
    Vec2 v = vec2(3,4);
    printf("length: %.4f\n",vec2_length(v));

    Vec2 n = vec2_normalize(v);
    printf("normalize: (%.4f,%.4f)\n",n.x,n.y);

    Vec2 z = vec2_normalize(vec2(0,0));
    printf("zero norm: (%.4f,%.4f)\n",z.x,z.y);

    Vec2 p = vec2_perp(vec2(1,0));
    printf("perp: (%.4f,%.4f)\n",p.x,p.y);
    */

    Vec2 v = vec2(1,0);
    float half_pi = M_PI/2;

    Vec2 r = vec2_rotate(v,half_pi);
    printf("rotate (1,0) by 90°: (%.4f, %.4f)\n", r.x, r.y);   // 期望 (0.0000, 1.0000)

    Vec2 r2 = vec2_rotate(vec2(1,1),0.0f);
    printf("rotate by 0: (%.4f, %.4f)\n", r2.x, r2.y);         // 期望 (1.0000, 1.0000)

    Vec2 p = vec2_perp(vec2(1,0));
    printf("perp: (%.4f, %.4f)\n", p.x, p.y);              // (0.0000, 1.0000)

    return 0;
}

//gcc test_vec2.c  -o test_vec2  -Wall -Wextra -lm -fsanitize=address,undefined -g
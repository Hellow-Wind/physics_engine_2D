#include <stdio.h>
#include "src/physics/body.h"

int main(){
    RigidBody b = {0};

    body_set_mass(&b,2.0f);
    printf("mass=2: mass=%.1f invMass=%.4f\n", b.mass, b.invMass);
     // 期望 2.0, 0.5000

    body_set_mass(&b,0.0f);
    printf("mass=0: mass=%.1f invMass=%.4f\n", b.mass, b.invMass);
    // 期望 0.0, 0.0000

    body_set_inertia(&b,4.0f);
    printf("inertia=4: inertia=%.1f invInertia=%.4f\n", b.inertia, b.invInertia);
    // 期望 4.0, 0.2500

    body_set_inertia(&b, 0.0f);
    printf("inertia=0: inertia=%.1f invInertia=%.4f\n", b.inertia, b.invInertia);
    // 期望 0.0, 0.0000

    RigidBody c = {0};
    printf("zero init: mass=%.1f invMass=%.4f\n", c.mass, c.invMass);
    // 期望 0.0, 0.0000 

    //body_set_mass(&b,-1.0f);
    //printf("mass=-1: mass=%.1f invMass=%.4f\n", b.mass, b.invMass);
    // 期望 error

    //body_set_inertia(&b,-1.0f);
    //printf("inertia=-1: inertia=%.1f invInertia=%.4f\n", b.inertia, b.invInertia);
    // 期望 error

    return 0;
}

//gcc test_body.c  -o test_body  -Wall -Wextra -lm -fsanitize=address,undefined -g

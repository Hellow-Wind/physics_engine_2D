// src/physics/body.h
#ifndef BODY_H
#define BODY_H

#include <stdio.h>
#include <stdlib.h>
#include "../core/vec2.h"

typedef struct{
    Vec2 position;
    Vec2 velocity;
    float angle;
    float angularVelocity;

    float mass,invMass;//mass=0[static],mass>0[dynamic]
    float inertia,invInertia;//I = m·(w²+h²)/12

    Vec2 force;
    float torque;

    float linearDamping,angularDamping;
    int type; // 0[static], 1[dynamic]

    float width,height;
}RigidBody;

//set
static inline void body_set_mass(RigidBody *b,float mass){
    if (mass < 0) {
        fprintf(stderr, "body_set_mass: negative mass %f\n", mass);
        abort();
    }
    else if(mass == 0){
        b->mass = 0;
        b->invMass = 0;
    }else{
        b->mass = mass;
        b->invMass = 1.0f/mass;
    }
}

static inline void body_set_inertia(RigidBody *b,float inertia){
    if (inertia < 0) {
        fprintf(stderr, "body_set_inertia: negative inertia %f\n", inertia);
        abort();
    }
    else if(inertia == 0){
        b->inertia = 0;
        b->invInertia = 0;
    }else{
        b->inertia = inertia;
        b->invInertia = 1.0f/inertia;
    }
}

static inline void body_integrate(RigidBody *b,float dt){
    //a = F * invMass → 更新速度 v = v。+ a * dt
    b->velocity = vec2_add(b->velocity,vec2_scale(b->force,b->invMass*dt));
    //角：α = τ * invInertia → 更新角速度
    b->angularVelocity += b->torque * b->invInertia * dt;
    //更新
    b->position = vec2_add(b->position,vec2_scale(b->velocity,dt));
    b->angle += b->angularVelocity * dt;
}

#endif
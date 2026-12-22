#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include "physics/body.h"
#include "physics/collision.h"
#include "render/renderer.h"

GLFWwindow *app_init(){
    if(!glfwInit()){fprintf(stderr, "glfwInit failed\n");return NULL; }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *win = glfwCreateWindow(1024, 1024, "physics engine", NULL, NULL);
    if(!win){fprintf(stderr, "window creation failed\n");return NULL;}
    glfwMakeContextCurrent(win);
    if(!gladLoadGL(glfwGetProcAddress)){fprintf(stderr, "glad load failed\n");return NULL;}

    renderer_init();

    return win;
}

void app_exit(){
    renderer_shutdown();
    glfwTerminate();
}



int main(){
    GLFWwindow *win = app_init();
    if(!win)return 1;

    

    //帧数
    float last_time = (float)glfwGetTime();

    //地面
    RigidBody ground = {0};
    ground.position = vec2(0.0f,-1.0f);
    ground.width = 10.0f;
    ground.height = 0.5f;
    ground.type = 0;
    body_set_mass(&ground,0);
    body_set_inertia(&ground,0);

    // 创建一个刚体
    RigidBody box = {0};
    box.position = vec2(0,0);
    box.velocity = vec2(0,0);
    box.angle = 0.0f;
    box.width = 0.5f;
    box.height = 0.5f;
    box.type = 1;
    body_set_mass(&box, 1.0f);
    body_set_inertia(&box,0.1667f);// 方块 I = m(w²+h²)/12 = 1*(1+1)/12 ≈ 0.1667

    while(!glfwWindowShouldClose(win)){
        //===========time============
        float now = (float)glfwGetTime();
        float dt = now - last_time;
        last_time = now;
        if(dt >= 0.05f)dt = 0.05f;
        //===========================

        //body
        //重力：a = (0, -9.8);force = (0, -9.8 * mass)
        box.force = vec2(0.0f,-9.8f*box.mass);
        body_integrate(&box,dt);
        
        //碰撞检测
        collide_static(&box,&ground,0.9f);
        
        //=====渲染=====
        renderer_begin();
        renderer_draw_body(&box);
        renderer_draw_body(&ground);
        renderer_end();

        glfwSwapBuffers(win);
        glfwPollEvents();
    }

    app_exit();
    return 0;
}

//在src外编译
//gcc src/main.c src/render/renderer.c third_party/glad/src/gl.c -o physics_engine -Ithird_party/glad/include -lglfw -lGL -lm -Wall -Wextra -g
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include "physics/body.h"
#include "render/renderer.h"

int main(){
    if(!glfwInit()){fprintf(stderr, "glfwInit failed\n");return 1; }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *win = glfwCreateWindow(1024, 1024, "physics engine", NULL, NULL);
    if(!win){fprintf(stderr, "window creation failed\n");return 1;}
    glfwMakeContextCurrent(win);
    if(!gladLoadGL(glfwGetProcAddress)){fprintf(stderr, "glad load failed\n");return 1;}

    renderer_init();

    //帧数
    float last_time = (float)glfwGetTime();

    // 创建一个刚体
    RigidBody b = {0};
    b.position = vec2(0, 2);
    b.velocity = vec2(0,0);
    b.angle = 0.0f;
    b.width = 1.0f;
    b.height = 1.0f;
    body_set_mass(&b, 1.0f);
    body_set_inertia(&b,0.1667f);// 方块 I = m(w²+h²)/12 = 1*(1+1)/12 ≈ 0.1667

    while(!glfwWindowShouldClose(win)){
        //===========time============
        float now = (float)glfwGetTime();
        float dt = now - last_time;
        last_time = now;
        if(dt >= 0.05f)dt = 0.05f;
        //===========================

        //body
        //重力：a = (0, -9.8);force = (0, -9.8 * mass)
        b.force = vec2(0.0f,-9.8f*b.mass);
        body_integrate(&b,dt);

        //=====渲染=====
        renderer_begin();
        renderer_draw_body(&b);
        renderer_end();

        glfwSwapBuffers(win);
        glfwPollEvents();
    }

    renderer_shutdown();
    glfwTerminate();
    return 0;
}

//在src外编译
//gcc src/main.c src/render/renderer.c third_party/glad/src/gl.c -o physics_engine -Ithird_party/glad/include -lglfw -lGL -lm -Wall -Wextra -g
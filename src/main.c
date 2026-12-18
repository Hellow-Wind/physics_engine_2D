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

    GLFWwindow *win = glfwCreateWindow(800, 600, "physics engine", NULL, NULL);
    if(!win){fprintf(stderr, "window creation failed\n");return 1;}
    glfwMakeContextCurrent(win);
    if(!gladLoadGL(glfwGetProcAddress)){fprintf(stderr, "glad load failed\n");return 1;}

    renderer_init();

    // 创建一个刚体
    RigidBody b = {0};
    b.position = vec2(0.0f, 0.0f);
    b.angle = 0.3f;
    b.width = 1.0f;
    b.height = 1.0f;
    body_set_mass(&b, 1.0f);

    while(!glfwWindowShouldClose(win)){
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
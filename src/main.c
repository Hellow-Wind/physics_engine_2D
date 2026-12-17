#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <stdio.h>

// ---- 顶点着色器（GPU 处理每个顶点）----
static const char *vertex_src =
    "#version 330 core\n"
    "layout(location = 0) in vec3 aPos;\n"
    "void main() {\n"
    "    gl_Position = vec4(aPos, 1.0);\n"
    "}\n";

// ---- 片段着色器（GPU 给每个像素上色）----
static const char *fragment_src =
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main() {\n"
    "    FragColor = vec4(1.0, 0.5, 0.2, 1.0);\n"
    "}\n";

//编译shader辅助函数
static GLuint compile_shader(GLenum type,const char *src){
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, NULL);
    glCompileShader(s);
    int ok;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if(!ok){
        char log[512];
        glGetShaderInfoLog(s, 512, NULL, log);
        fprintf(stderr, "shader compile error:\n%s\n", log);
        return 0;
    }
    return s;
}

int main(){
    if(!glfwInit()){fprintf(stderr, "glfwInit failed\n");return 1; }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *win = glfwCreateWindow(800, 600, "physics engine", NULL, NULL);
    if(!win){fprintf(stderr, "window creation failed\n");return 1;}
    glfwMakeContextCurrent(win);
    if(!gladLoadGL(glfwGetProcAddress)){fprintf(stderr, "glad load failed\n");return 1;}

    //顶点数据：3个顶点，(x, y, z) NDC坐标
    float vertices[] = {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.0f,  0.5f, 0.0f
    };

    //顶点缓冲对象（VBO）和顶点数组对象（VAO）
    GLuint vbo, vao;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    //编译+链接shader程序
    GLuint vertex_shader = compile_shader(GL_VERTEX_SHADER, vertex_src);
    GLuint fragment_shader = compile_shader(GL_FRAGMENT_SHADER, fragment_src);
    GLuint shader_program = glCreateProgram();
    glAttachShader(shader_program, vertex_shader);
    glAttachShader(shader_program, fragment_shader);
    glLinkProgram(shader_program);
    int ok;
    glGetProgramiv(shader_program, GL_LINK_STATUS, &ok);
    if(!ok){
        char log[512];
        glGetProgramInfoLog(shader_program, 512, NULL, log);
        fprintf(stderr, "program link error:\n%s\n", log);
        return 1;
    }
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    while(!glfwWindowShouldClose(win)){
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader_program);
        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(win);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

//在src外编译
//gcc src/main.c third_party/glad/src/gl.c -o physics_engine -Ithird_party/glad/include -lglfw -lGL -lm -Wall -Wextra -g
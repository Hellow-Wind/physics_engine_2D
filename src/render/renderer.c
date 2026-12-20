#include "renderer.h"
#include <glad/gl.h>
#include <stdio.h>
#include <memory.h>

static GLuint shader_program;
static GLuint vao;              // 顶点数组对象
static GLuint vbo;              // 顶点缓冲对象

// ---- 顶点着色器（GPU 处理每个顶点）----
static const char *vertex_src =
    "#version 330 core\n"
    "layout(location = 0) in vec3 aPos;\n"
    //"uniform mat4 uProjection;\n"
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

/*
static GLuint proj_loc; // 投影矩阵 uniform 位置
static float proj[16];  // 投影矩阵（列主序）
*/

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

int renderer_init(){
    //编译+链接shader程序
    GLuint vertex_shader = compile_shader(GL_VERTEX_SHADER, vertex_src);
    GLuint fragment_shader = compile_shader(GL_FRAGMENT_SHADER, fragment_src);
    shader_program = glCreateProgram();
    glAttachShader(shader_program, vertex_shader);
    glAttachShader(shader_program, fragment_shader);
    glLinkProgram(shader_program);
    //proj_loc = glGetUniformLocation(proj,"uProjection");
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    // VAO + VBO（先建好，每帧 glBufferData 更新内容）
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    // 先分配 6 个顶点（2 三角形）的空间，数据待每帧更新
    glBufferData(GL_ARRAY_BUFFER, 6 * 3 * sizeof(float), NULL, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    return 0;
}

void renderer_shutdown(){
    glDeleteProgram(shader_program);
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
}

void renderer_begin(void){
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

// 把刚体的 4 个角点 → 6 个三角形顶点（2 个三角形拼方块）
static void body_to_triangles(const RigidBody *b,float *out){
    float hw = b->width * 0.5f;
    float hh = b->height * 0.5f;
    Vec2 local[4] = {
        {-hw, -hh}, // 左下
        { hw, -hh}, // 右下
        { hw,  hh}, // 右上
        {-hw,  hh}  // 左上
    };
    int order[6] = {0, 1, 2, 0, 2, 3};
    for(int i=0;i<6;++i){
        Vec2 w = vec2_add(vec2_rotate(local[order[i]],b->angle),b->position);
        out[i*3+0] = w.x;
        out[i*3+1] = w.y;
        out[i*3+2] = 0.0f;
    }
}

void renderer_draw_body(const RigidBody *b){
    float vertices[6*3];
    body_to_triangles(b,vertices);

    glUseProgram(shader_program);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void renderer_end(void){
    // 交换缓冲区由外部 GLFW 处理
}

/*
void renderer_set_view(float view_w, float view_h) {
    float sx = 2.0f / view_w;
    float sy = 2.0f / view_h;
    float m[16] = {
        sx, 0, 0, 0,
        0, sy, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1
    };
    memcpy(proj, m, sizeof(m));
    glUseProgram(shader_program);
    glUniformMatrix4fv(proj_loc, 1, GL_FALSE, proj);
}
*/
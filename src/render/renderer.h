// src/render/renderer.h
#ifndef RENDERER_H
#define RENDERER_H

#include <memory.h>
#include "../physics/body.h"

//初始化渲染器
int renderer_init();
void renderer_shutdown();

//帧：清屏、绘制、交换缓冲区
void renderer_begin(void);
void renderer_draw_body(const RigidBody *b);
void renderer_end(void);
//void renderer_set_view(float view_w, float view_h);

#endif
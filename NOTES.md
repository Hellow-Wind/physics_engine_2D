## 2026-12-14 进度
- Vec2: 完成（add/sub/scale/dot/cross/length/normalize/perp），测试通过
- Vec2Array: 完成固定 Vec2 版（create/destroy/push/扩容2倍），测试通过
- 下一个：泛型化（void* + elemSize + memcpy）
- 留了个坑：realloc 失败返回 NULL 会丢原指针（明天）

## 2026-12-15 通用动态数组
- DynArray: void* data + elemSize + count/capacity
- push 用 memcpy((char*)data + count*elemSize, elem, elemSize)
- realloc 用 tmp 接 + 失败 abort（不能吞）
- 访问要强转 (Vec2*)a->data 或 dynarray_at；push 传地址 &v（不能 &vec2(...)）
- 踩过的坑：void* 不能索引、&临时值 UB、realloc 失败丢指针

## 2026-12-15 动态数组完成
- array.h: create/destroy/push_back/at/set/remove(swap)/clear 全部测试通过
- 测试拆成独立函数（test_push/at/set/remove/clear）
- 踩坑记录：void*索引、&临时值UB、realloc丢指针、char*漏星、偏移乘elemSize、别名跨操作失效
- 明天：RigidBody（physics/body.h）

## 2026-12-16 开始写物理刚体模块
```text
线 <-> 旋转 对照：
  位置 x     <-> 角度 θ
  速度 v     <-> 角速度 ω
  加速度 a   <-> 角加速度 α
  质量 m     <-> 转动惯量 I
  力 F       <-> 力矩 τ
  F = m·a    <-> τ = I·α
  动量 p=mv  <-> 角动量 L=Iω

2D 力矩：τ = r × F   （r 是质心到施力点向量，叉乘在 Vec2 里有）
圆盘：I = m·r²/2
矩形：I = m·(w²+h²)/12

逆值约定：存 invMass=1/m、invInertia=1/I；静态物体 inv=0
```

## 2026-12-16 RigidBody 完成

- body.h: RigidBody 字段 + body_set_mass + body_set_inertia 测试通过
- setter 三档: <0 abort / ==0 静态(inv=0) / >0 算逆值
- 测试: test_body 5 行输出对，负值 abort exit 134
- 概念: const 加指针参数（接口契约），按值参数 const 没信息量
- 踩坑: Windows MinGW 缺 libasan/libubsan（sanitizer 不可用）
- 阶段一完成: vec2.h + array.h + body.h
- 下一步: OpenGL 最小流程（画三角形→画刚体），环境待定 Windows 还是 WSL


## 2026-12-17 OpenGL 环境 + 画三角形

- Ubuntu 22.04: apt install libglfw3-dev libgl1-mesa-dev
- glad2 (pip) 生成: glad --api gl:core=3.3 --out-path third_party/glad c
  → 生成 glad/gl.h（不是 glad.h）、src/gl.c（不是 glad.c），include <glad/gl.h>
- 开窗口骨架: glfwInit → WindowHint(3.3 Core) → CreateWindow →
  MakeContextCurrent → gladLoadGL → while { glClear; 画; SwapBuffers; PollEvents }
- 漏 MakeContextCurrent + gladLoadGL → glClearColor 段错误（函数指针 NULL）
- 画三角形: shader(vertex+fragment) → compile+link → VBO(glBufferData) →
  VAO(glVertexAttribPointer) → glDrawArrays(GL_TRIANGLES, 0, 3)
- VS Code 需在 c_cpp_properties.json includePath 加 third_party/glad/include + src
- 下一步: 用 OpenGL 画刚体（矩形/圆），把 Vec2 坐标喂进去

## 2026-12-18 Vec添加rotate()

```text
[ cosθ  -sinθ ] [ x ]
[ sinθ   cosθ ] [ y ]
```
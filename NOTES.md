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

## 2026-12-18 阶段一完成：OpenGL 渲染接通

- Ubuntu 环境: libglfw3-dev + libgl1-mesa-dev + glad2（pip 生成 gl.h/gl.c）
- OpenGL 骨架: glfwInit → WindowHint(3.3 Core) → CreateWindow →
  MakeContextCurrent → gladLoadGL → while{ 清屏; 画; SwapBuffers; PollEvents }
- 踩坑: 漏 MakeContextCurrent + gladLoadGL → glClearColor 段错误（函数指针 NULL）
- 踩坑: glad2 生成的是 glad/gl.h 和 src/gl.c（不是 glad.h/glad.c），include 写 <glad/gl.h>
- 画三角形: shader(vertex+fragment) → compile+link → VBO(glBufferData) →
  VAO(glVertexAttribPointer) → glDrawArrays(GL_TRIANGLES, 0, 3)
- 新增 vec2_rotate(v, angle): (x·cos - y·sin, x·sin + y·cos)，绕原点逆时针
- RigidBody 加 width/height 字段（1x1 方块）
- 建 src/render/renderer.h/.c：
  renderer_init(编译shader+建VAO/VBO) / renderer_begin(清屏) /
  renderer_draw_body(刚体→4角→6顶点→glBufferData→glDrawArrays) / renderer_shutdown
- main.c 只剩: 窗口 + 循环 + 建刚体 + 调 renderer
- 编译: gcc src/main.c src/render/renderer.c third_party/glad/src/gl.c
        -Ithird_party/glad/include -lglfw -lGL -lm
- 结果: 橙色旋转方块（angle=0.3）显示出来 → 物理 + 渲染接通
- 阶段一全齐: vec2 + array + body + renderer
- 下一步: 阶段二 —— 积分（v += a·dt, x += v·dt）让方块动起来

## 2026-12-20 阶段二第一块：积分（方块动起来了）

- body_integrate: v += F * invMass * dt; ω += τ * invInertia * dt;
  x += v * dt; θ += ω * dt（欧拉积分四行）
- 重力: force = (0, -9.8 * mass)
- dt 用 glfwGetTime() 算真实帧间隔（循环外记 last_time，循环内 dt = now - last_time，
  上限 0.05 防卡顿炸物理）
- 方块从上方掉落 → 物理引擎"活了"
- 临时处理: 掉出屏幕就重置 position（等碰撞检测再改）
- 投影矩阵 renderer_set_view 已写但暂未启用（下一步启用，世界坐标 ±10）
- 待办: 启用投影矩阵 → 世界坐标正常范围 → 加地面碰撞检测

## 2026-12-22 阶段二：AABB 碰撞检测 + 响应（方块落地了）

- 新增 src/physics/collision.h: aabb_overlap(a, b, &normal, &pen)
  - AABB 相交判断（4 个不等式）
  - px/py 重叠量 → 取小的为"最小穿透轴"
  - normal 约定：从 a 指向 b
- 碰撞响应（在 main.c 循环里、积分后）:
  - 位置修正: box.position -= normal * penetration（推出重叠）
  - 速度响应: vn = dot(velocity, normal); if (vn > 0) velocity -= normal * vn（消掉法线分量→停住）
  - 弹起版: 把 vn 换成 1.5f * vn（恢复系数 e=0.5）
- 地面 = 静态刚体（type=0, mass=0 → invMass=0，不动）
- 踩坑: aabb_overlap 里 ground 的 AABB 误用 a->position（应 b->position）→
  ground AABB 和 box 重叠 → box 被乱推消失。改 4 行修好
- 结果: box 受重力下落 → 碰地面 → 停住 
- 阶段二进度: 积分 + AABB 碰撞检测 + 简单响应 
- 待办: 投影矩阵（世界坐标±10，视觉）；多刚体（DynArray 一堆方块）；OBB 旋转碰撞（可选）
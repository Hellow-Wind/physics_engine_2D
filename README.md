# 2D 物理引擎喵

## 已实现功能喵

- 方块受重力下落喵
- 落地按恢复系数反弹喵
- 渲染时带旋转喵

## 项目结构喵
```text
src/
├── core/
│ ├── vec2.h 2D 向量库
│ └── array.h 通用动态数组（void* + elemSize）
├── physics/
│ ├── body.h RigidBody + 积分
│ └── collision.h AABB 检测 + 碰撞响应
├── render/
│ ├── renderer.h
│ └── renderer.c OpenGL 渲染
└── main.c
```

## 第三方库及编译喵

### Ubuntu

```bash
sudo apt install libglfw3-dev libgl1-mesa-dev
pip3 install glad2
glad --api gl:core=3.3 --out-path third_party/glad c

gcc src/main.c src/render/renderer.c third_party/glad/src/gl.c -o physics_engine \
    -Ithird_party/glad/include -lglfw -lGL -lm -Wall -Wextra -g
./physics_engine
```


### Windows

```cmd
gcc src/main.c src/render/renderer.c third_party/glad/src/gl.c -o physics_engine.exe ^
    -Ithird_party/glad/include -Ithird_party/glfw/include ^
    -Lthird_party/glfw/lib-mingw-w64 ^
    -lglfw3 -lopengl32 -lgdi32 -lm
copy third_party\glfw\lib-mingw-w64\glfw3.dll .
.\physics_engine.exe
```

## 引擎完善中
> 喵呜
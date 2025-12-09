# Maya液体模拟插件 - 快速入门指南

## 系统要求

- Maya 2022, 2023, 或 2024
- Windows 10/11, Linux, 或 macOS
- 至少 8GB RAM
- 支持OpenGL的显卡

## 安装步骤

### 1. 下载和安装Pixie渲染器

```bash
# 下载Pixie 2.2.6
wget https://sourceforge.net/projects/pixie/files/Pixie/2.2.6/pixie-2.2.6.tar.gz

# 解压
tar -xzf pixie-2.2.6.tar.gz
cd pixie-2.2.6

# 编译安装（Linux/macOS）
make
sudo make install

# Windows: 使用预编译版本或Visual Studio编译
```

### 2. 安装Maya插件

```bash
# 复制插件文件到Maya插件目录
cp -r src/plugin /path/to/maya/plug-ins/
cp -r third_party/pixie /path/to/maya/plug-ins/

# 复制着色器
mkdir -p ~/.pixie/shaders
cp src/pixie/shaders/*.sl ~/.pixie/shaders/

# 编译着色器
shaderd ~/.pixie/shaders/liquidMaterial.sl
```

### 3. 配置环境变量

```bash
# ~/.bashrc 或 ~/.zshrc
export PIXIE_HOME=/path/to/pixie
export PATH=$PIXIE_HOME/bin:$PATH
export LD_LIBRARY_PATH=$PIXIE_HOME/lib:$LD_LIBRARY_PATH
```

## 基础使用

### 创建液体材质

1. **打开Maya并加载插件**
   ```
   Window > Settings/Preferences > Plug-in Manager
   勾选 "liquidMaterial.mll"
   ```

2. **创建基础几何体**
   ```
   Create > Polygon Primitives > Sphere
   ```

3. **应用液体材质**
   ```
   - 选中新创建的球体
   - 打开Hypershade (Window > Rendering Editors > Hypershade)
   - 创建 "Liquid Material" (Liquid标签下)
   - 将材质拖拽到球体上
   ```

### 调整材质参数

在Attribute Editor中调整以下参数：

- **Color**: 液体颜色（默认：浅蓝色）
- **Transparency**: 透明度（0-1）
- **Refractive Index**: 折射率（水=1.33）
- **Reflectivity**: 反射强度
- **Surface Tension**: 表面张力
- **Viscosity**: 粘度

### 设置光照

1. **创建方向光**
   ```
   Create > Lights > Directional Light
   调整光照角度以获得最佳反射效果
   ```

2. **创建点光源**
   ```
   Create > Lights > Point Light
   放置在场景合适位置
   ```

### 渲染场景

#### 方法1：使用Maya渲染设置

1. **设置渲染器**
   ```
   Render Settings > Render Using > Pixie Renderer
   ```

2. **配置渲染参数**
   ```
   Common > Image Size: 1920x1080
   Quality > Pixel Samples: 64
   Quality > Shading Rate: 1.0
   ```

3. **渲染**
   ```
   Render > Render Current Frame
   ```

#### 方法2：使用命令

```python
import maya.cmds as cmds

# 渲染当前帧
cmds.renderLiquid(
    resolution=[1920, 1080],
    quality='high',
    samples=256,
    output='liquid_render.exr'
)

# 导出RIB文件
cmds.exportRIB(
    'scene.rib',
    compression='gzip',
    binary=True
)
```

## 示例场景

### 水面效果

```python
import maya.cmds as cmds

# 创建水面
cmds.polyPlane(w=10, h=10, sx=50, sy=50, name="waterSurface")
cmds.softSelect(tolerance=10, falloffCurve=[0,0,1,1,0,0,0,0,0,0,0])

# 添加波动效果
cmds.select("waterSurface.vtx[*]")
cmds.sculptTarget("waterSurface")
cmds.sculpt()

# 应用水材质
cmds.select("waterSurface")
cmds.shadingNode('liquidMaterial', asShader=True)
cmds.setAttr('liquidMaterial1.color', 0.1, 0.3, 0.5, type='double3')
cmds.setAttr('liquidMaterial1.transparency', 0.9)
cmds.setAttr('liquidMaterial1.refractiveIndex', 1.33)
cmds.hyperShade(assign='liquidMaterial1')
```

### 玻璃效果

```python
import maya.cmds as cmds

# 创建玻璃杯
cmds.polyCylinder(r=1, h=3, name="glass")
cmds.polyCylinder(r=0.9, h=3.1, name="glassInner")
cmds.polyBoolOp(name="glass", op=2, ch=1)

# 应用玻璃材质
cmds.select("glass")
cmds.shadingNode('liquidMaterial', asShader=True)
cmds.setAttr('liquidMaterial2.color', 0.9, 0.95, 1.0, type='double3')
cmds.setAttr('liquidMaterial2.transparency', 0.95)
cmds.setAttr('liquidMaterial2.refractiveIndex', 1.5)
cmds.setAttr('liquidMaterial2.reflectivity', 0.1)
cmds.hyperShade(assign='liquidMaterial2')
```

## 故障排除

### 常见问题

**问题**: 插件加载失败
- 检查Maya版本兼容性
- 确认所有依赖库已安装
- 查看Script Editor中的错误信息

**问题**: 渲染结果为黑色
- 检查光照设置
- 确认材质已正确应用
- 验证Pixie渲染器路径

**问题**: 透明度不正确
- 调整Transparency参数
- 检查渲染设置中的Alpha通道
- 确认输出格式支持透明度（如EXR）

### 调试技巧

1. **启用详细日志**
   ```python
   cmds.pluginInfo('liquidMaterial.mll', edit=True, verbose=True)
   ```

2. **检查RIB输出**
   ```python
   cmds.exportRIB('debug.rib')
   # 使用文本编辑器查看RIB文件内容
   ```

3. **测试渲染器连接**
   ```python
   import pixie
   print(pixie.getVersion())
   ```

## 性能优化

### 渲染优化

- 使用渐进式渲染进行预览
- 调整Shading Rate控制质量
- 限制光线追踪深度
- 使用裁剪窗口渲染局部区域

### 场景优化

- 减少不必要的几何体细节
- 使用代理几何体
- 优化着色器复杂度
- 合理设置像素采样数

## 下一步

- 查看[API文档](api/)了解高级功能
- 阅读[教程](tutorials/)学习特定技巧
- 探索[示例场景](../tests/resources/scenes/)获取灵感
- 参与[社区讨论](https://github.com/your-repo/discussions)
# 数据模型 - Maya液体模拟插件

## 核心实体

### 1. LiquidMaterial（液体材质）

**描述**: 代表液体材质的核心实体，管理所有液体相关的物理属性

**属性**:
- `materialId` (string): 唯一标识符
- `name` (string): 材质名称
- `color` (RGB): 液体颜色 (0.0-1.0)
- `transparency` (float): 透明度 (0.0-1.0)
- `refractiveIndex` (float): 折射率 (1.0-3.0)
- `reflectivity` (float): 反射率 (0.0-1.0)
- `surfaceTension` (float): 表面张力
- `viscosity` (float): 粘度
- `absorption` (RGB): 吸收系数
- `scattering` (RGB): 散射系数

**验证规则**:
- 所有颜色值必须在0.0-1.0范围内
- 折射率必须大于1.0
- 透明度、反射率必须在0.0-1.0范围内

### 2. LightingSystem（光照系统）

**描述**: 管理场景中的所有光源，支持Pixie渲染器的光照模型

**属性**:
- `lightId` (string): 光源唯一标识
- `type` (enum): 光源类型 (DIRECTIONAL, POINT, AREA)
- `position` (Vector3D): 光源位置
- `direction` (Vector3D): 光源方向（方向光使用）
- `intensity` (float): 光照强度
- `color` (RGB): 光源颜色
- `attenuation` (Vector3D): 衰减系数 (constant, linear, quadratic)
- `area` (float): 光源面积（区域光）

**关系**:
- 一对多关系：一个光照系统可以管理多个光源

### 3. PixieRenderer（Pixie渲染器）

**描述**: 专门处理Pixie渲染器集成的实体，管理渲染状态和参数

**属性**:
- `rendererId` (string): 渲染器实例ID
- `version` (string): Pixie版本号
- `pixelSamples` (int): 像素采样数 (默认: 64)
- `shadingRate` (float): 着色率 (默认: 1.0)
- `maxTraceDepth` (int): 最大追踪深度 (默认: 10)
- `bucketOrder` (enum): 渲染块顺序 (horizontal, vertical, spiral, etc.)
- `outputFormat` (string): 输出格式 (exr, tiff, png)
- `outputPath` (string): 输出路径

**方法**:
- `exportToRIB()`: 导出场景为RIB格式
- `render()`: 执行渲染
- `loadDLL()`: 加载Pixie DLL
- `unloadDLL()`: 卸载Pixie DLL

### 4. RenderPipeline（渲染管线）

**描述**: 处理从Maya场景到最终渲染图像的完整流程

**属性**:
- `pipelineId` (string): 管线唯一标识
- `resolution` (Vector2D): 渲染分辨率
- `aspectRatio` (float): 宽高比
- `cropWindow` (Rectangle): 裁剪窗口
- `gamma` (float): 伽马值
- `exposure` (float): 曝光度

**状态转换**:
```
IDLE → EXPORTING → RENDERING → COMPLETED/FAILED
  ↓        ↓          ↓
RESET   ←         ←
```

### 5. MayaPlugin（Maya插件）

**描述**: 与Maya应用程序交互的主要接口实体

**属性**:
- `pluginName` (string): 插件名称
- `version` (string): 插件版本
- `mayaVersion` (string): Maya版本
- `isLoaded` (bool): 加载状态
- `apiVersion` (string): API版本

**注册的组件**:
- 自定义材质节点
- 渲染命令
- 菜单项
- 工具架按钮

## 关系图

```mermaid
erDiagram
    LiquidMaterial ||--o{ MayaObject : applies_to
    LightingSystem ||--o{ Light : manages
    RenderPipeline ||--|| PixieRenderer : uses
    RenderPipeline ||--o{ LiquidMaterial : renders
    MayaPlugin ||--o{ LiquidMaterial : provides
    MayaPlugin ||--|| RenderPipeline : controls
    MayaPlugin ||--|| LightingSystem : integrates
```

## 数据流

1. **材质创建流程**:
   - 用户在Maya中选择对象
   - Maya插件创建LiquidMaterial实例
   - 材质参数通过UI设置
   - 材质应用到Maya对象

2. **渲染流程**:
   - RenderPipeline收集场景数据
   - 导出为RIB格式
   - 调用PixieRenderer渲染
   - 返回渲染结果到Maya

3. **光照更新流程**:
   - LightingSystem监听Maya场景变化
   - 更新光源参数
   - 通知RenderPipeline重新渲染

## 存储考虑

- 材质预设存储为JSON格式
- RIB文件临时存储，渲染后清理
- 渲染结果按时间戳命名
- 配置文件使用INI格式
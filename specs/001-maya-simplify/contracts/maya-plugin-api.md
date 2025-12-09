# Maya插件API合约

## 材质节点API

### LiquidMaterialNode

**类型**: MPxNode

**输入属性**:
```cpp
// 基础属性
MTypeId LiquidMaterialNode::id(0x00123456);
MString LiquidMaterialNode::typeName("liquidMaterial");

MObject LiquidMaterialNode::aColor;          // 短名称: "c", 长名称: "color"
MObject LiquidMaterialNode::aTransparency;  // 短名称: "t", 长名称: "transparency"
MObject LiquidMaterialNode::aRefractIndex;  // 短名称: "ri", 长名称: "refractiveIndex"
MObject LiquidMaterialNode::aReflectivity;  // 短名称: "rfl", 长名称: "reflectivity"

// 物理属性
MObject LiquidMaterialNode::aSurfaceTension;// 短名称: "st", 长名称: "surfaceTension"
MObject LiquidMaterialNode::aViscosity;     // 短名称: "vis", 长名称: "viscosity"
MObject LiquidMaterialNode::aAbsorption;    // 短名称: "abs", 长名称: "absorption"
MObject LiquidMaterialNode::aScattering;    // 短名称: "scat", 长名称: "scattering"
```

**输出属性**:
```cpp
MObject LiquidMaterialNode::aOutColor;      // 短名称: "oc", 长名称: "outColor"
MObject LiquidMaterialNode::aOutTransparency;// 短名称: "ot", 长名称: "outTransparency"
```

## 命令API

### RenderLiquidCommand

**功能**: 渲染液体材质场景

**命令语法**:
```
renderLiquid [flags] [objects]
```

**标志**:
- `-r/-resolution <width> <height>`: 设置渲染分辨率
- `-o/-output <filename>`: 指定输出文件
- `-s/-samples <int>`: 设置像素采样数
- `-q/-quality <low|medium|high>`: 设置渲染质量
- `-p/-progressive`: 启用渐进式渲染

**Python示例**:
```python
import maya.cmds as cmds

# 渲染选定对象
cmds.renderLiquid(objects=['pSphere1', 'pCube1'], resolution=[1920, 1080])

# 高质量渲染
cmds.renderLiquid(quality='high', samples=256, output='liquid_render.exr')
```

### ExportRIBCommand

**功能**: 导出场景为RIB格式

**命令语法**:
```
exportRIB [flags] <filename>
```

**标志**:
- `-c/-compression <gzip|none>`: 压缩选项
- `-b/-binary`: 二进制格式输出
- `-a/-ascii`: ASCII格式输出（默认）

## RIB输出格式

### 场景描述块

```rib
##RenderMan RIB-Structure 1.1
version 3.04
Option "searchpath" "shader" "@:./shaders"

# 相机设置
Clipping 0.1 1000
ScreenWindow -1 1 -1 1
FrameBegin 1
Format 1920 1080 1
Projection "perspective"
Translate 0 0 5

# 世界开始
WorldBegin

# 液体材质定义
Declare "color" "color"
Declare "transparency" "float"
Declare "refractiveIndex" "float"
Declare "reflectivity" "float"
Declare "surfaceTension" "float"
Declare "viscosity" "float"
Declare "absorption" "color"
Declare "scattering" "color"

Surface "liquidMaterial"
    "color" [0.2 0.4 0.8]
    "transparency" 0.85
    "refractiveIndex" 1.33
    "reflectivity" 0.2
    "surfaceTension" 0.0728
    "viscosity" 0.001
    "absorption" [0.1 0.3 0.5]
    "scattering" [0.2 0.2 0.2]

# 几何体
AttributeBegin
    ConcatTransform [1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1]
    Sphere 1 -1 1 360
AttributeEnd

WorldEnd
FrameEnd
```

## 着色器接口

### liquidMaterial.sl

```sl
surface liquidMaterial(
    color color = color(0.2, 0.4, 0.8);
    float transparency = 0.85;
    float refractiveIndex = 1.33;
    float reflectivity = 0.2;
    float surfaceTension = 0.0728;
    float viscosity = 0.001;
    color absorption = color(0.1, 0.3, 0.5);
    color scattering = color(0.2, 0.2, 0.2);
)
{
    // 计算表面法线
    normal Nf = faceforward(normalize(N), I);

    // 计算反射向量
    vector R = reflect(I, Nf);

    // 计算折射向量（Snell定律）
    vector T;
    float kr, kt;
    fresnel(I, Nf, refractiveIndex, kr, kt, R, T);

    // 基础颜色
    Ci = color * (1 - transparency);

    // 添加反射
    Ci += reflectivity * kr * trace(R, "bias", 0.001);

    // 添加折射
    if (kt > 0) {
        Ci += transparency * kt * trace(T, "bias", 0.001) * exp(-absorption * length(T));
    }

    // 透明度
    Oi = color(transparency);

    // 预乘
    Ci *= Oi;
}
```

## 事件回调

### 场景更新回调

```cpp
// 注册场景更新监听器
MStatus registerSceneUpdateCallback() {
    return MSceneMessage::addCallback(
        MSceneMessage::kAfterOpen,
        sceneUpdatedCallback,
        NULL,
        &gSceneUpdateCallbackId
    );
}

// 场景更新处理
void sceneUpdatedCallback(void* clientData) {
    // 检查是否有液体材质对象需要更新
    MItDependencyNodes it(MFn::kLambert);
    for (; !it.isDone(); it.next()) {
        MFnDependencyNode fn(it.item());
        if (fn.typeName() == "liquidMaterial") {
            // 标记需要重新渲染
            markForRerender(fn.object());
        }
    }
}
```

## 错误处理

### 错误代码

```cpp
enum LiquidPluginError {
    kSuccess = 0,
    kRendererNotInitialized = 1001,
    kInvalidMaterial = 1002,
    kRIBExportFailed = 1003,
    kRenderFailed = 1004,
    kInvalidResolution = 1005,
    kFileWriteError = 1006
};
```

### 错误消息

```cpp
class LiquidPluginException : public std::exception {
private:
    LiquidPluginError errorCode;
    std::string message;

public:
    LiquidPluginException(LiquidPluginError code, const std::string& msg)
        : errorCode(code), message(msg) {}

    virtual const char* what() const noexcept override {
        static std::string fullMsg =
            "[Liquid Plugin Error " + std::to_string(errorCode) + "] " + message;
        return fullMsg.c_str();
    }

    LiquidPluginError getErrorCode() const { return errorCode; }
};
```
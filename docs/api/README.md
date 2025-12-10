# API Documentation

## Table of Contents

- [C++ Classes](#c-classes)
- [Maya Plugin Commands](#maya-plugin-commands)
- [Material Nodes](#material-nodes)
- [Rendering Pipeline](#rendering-pipeline)
- [Pixie Integration](#pixie-integration)

## C++ Classes

### Core Classes

- [`LiquidMaterial`](classes/LiquidMaterial.md) - Main liquid material implementation
- [`LightingSystem`](classes/LightingSystem.md) - Light management system
- [`PixieRenderer`](classes/PixieRenderer.md) - Pixie renderer wrapper
- [`RenderPipeline`](classes/RenderPipeline.md) - Rendering pipeline manager

### Plugin Classes

- [`LiquidMaterialNode`](classes/LiquidMaterialNode.md) - Maya custom material node
- [`RenderLiquidCommand`](classes/RenderLiquidCommand.md) - Render command implementation
- [`ExportRIBCommand`](classes/ExportRIBCommand.md) - RIB export command

## Maya Plugin Commands

### renderLiquid
Renders the current scene using the liquid material system.

```cpp
renderLiquid -resolution 1920 1080 -samples 64 -output render.exr
```

**Flags:**
- `-r/-resolution <width> <height>` - Set render resolution
- `-o/-output <filename>` - Output file name
- `-s/-samples <int>` - Number of samples
- `-q/-quality <low|medium|high>` - Render quality preset

### exportRIB
Exports the current scene to RIB format for external rendering.

```cpp
exportRIB scene.rib -binary -compression gzip
```

**Flags:**
- `-b/-binary` - Output binary RIB
- `-c/-compression <none|gzip>` - Compression type

## Material Nodes

### Liquid Material Node

The liquid material node provides the following attributes:

**Input Attributes:**
- `color` (RGB) - Liquid color
- `transparency` (float) - Transparency value
- `refractiveIndex` (float) - Refractive index
- `reflectivity` (float) - Reflectivity
- `surfaceTension` (float) - Surface tension
- `viscosity` (float) - Viscosity
- `absorption` (RGB) - Absorption coefficient
- `scattering` (RGB) - Scattering coefficient

**Output Attributes:**
- `outColor` (RGB) - Output color
- `outTransparency` (RGB) - Output transparency

## Rendering Pipeline

The rendering pipeline follows these steps:

1. Scene Analysis
   - Identify liquid materials
   - Collect lighting information
   - Validate scene

2. RIB Export
   - Convert Maya scene to RIB format
   - Export materials and shaders
   - Export geometry and lights

3. Rendering
   - Execute Pixie renderer
   - Monitor progress
   - Handle errors

4. Post-Processing
   - Load rendered image
   - Apply color corrections
   - Display in Maya

## Pixie Integration

### Initialization
```cpp
// Initialize Pixie renderer
PixieRenderer::initialize();
```

### Setting Up a Scene
```cpp
// Create renderer instance
PixieRenderer renderer;

// Set options
renderer.setOption("samples", 64);
renderer.setOption("resolution", Resolution(1920, 1080));

// Begin rendering
renderer.beginScene();

// Export scene
renderer.exportScene(mayaScene);

// End scene and render
renderer.endScene();
renderer.render();
```

### Custom Shaders

Custom liquid shaders use the RenderMan Shading Language (RSL):

```sl
surface liquidMaterial(
    color color = color(0.2, 0.4, 0.8);
    float transparency = 0.85;
    float refractiveIndex = 1.33;
    ...
)
{
    // Shader implementation
}
```

## Error Handling

All API functions return `MStatus` for Maya operations and use exceptions for critical errors. Always check return values:

```cpp
MStatus status = renderer.render();
if (!status) {
    MGlobal::displayError("Rendering failed: " + status.errorString());
    return status;
}
```
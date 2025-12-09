# Pixie Renderer Research - Maya Integration Guide

## Project Status
Pixie renderer is **no longer actively developed**. The last stable version and source code are available on SourceForge.

## 1. Latest Pixie Renderer Version
- **Last stable version**: Pixie 2.2.6 (released around 2015)
- The renderer is based on the RenderMan standard
- Source code is available at: https://sourceforge.net/projects/pixie/

## 2. Maya Compatibility (2022-2024)

### Challenges with Modern Maya Versions:
- Pixie was last updated in 2015, making direct compatibility with Maya 2022-2024 challenging
- The Maya API has evolved significantly since Pixie's last update
- Compilation issues may arise due to changes in Maya SDK dependencies

### Potential Solutions:
1. **Use older Maya versions** (Maya 2016-2018) which have better Pixie support
2. **Modify Pixie source** to work with newer Maya versions (requires significant C++ development)
3. **Use RenderMan-compliant alternatives** that support modern Maya versions
4. **Bridge solutions** through file export/import workflows

## 3. Best Practices for Maya C++ Plugin Integration

### For Legacy Maya Versions (pre-2020):
```cpp
// Basic structure for Pixie Maya plugin
#include <maya/MFnPlugin.h>
#include <maya/MPxCommand.h>
#include <maya/MGlobal.h>

class PixieRenderCmd : public MPxCommand {
public:
    MStatus doIt(const MArgList& args) override;
    static void* creator();
};

// Plugin registration
MStatus initializePlugin(MObject obj) {
    MFnPlugin plugin(obj, "YourCompany", "1.0", "Any");
    return plugin.registerCommand("pixieRender", PixieRenderCmd::creator);
}
```

### Key Integration Points:
1. **Scene Export**: Convert Maya scene data to RIB format
2. **Camera Mapping**: Translate Maya camera to Pixie camera
3. **Material Conversion**: Map Maya materials to Pixie shaders
4. **Render Pass Integration**: Handle render layers and passes

## 4. Liquid Material Implementation Patterns

### Basic Liquid Shader Structure:
```cpp
// Pixie Shader for Liquids (RSL)
surface liquid(
    color scatterColor = color(0.1, 0.3, 0.5);
    color absorbColor = color(0.95, 0.98, 1.0);
    float ior = 1.33;
    float roughness = 0.05;
)
{
    // Volume scattering setup
    normal Nf = faceforward(normalize(N), I);
    vector V = -normalize(I);

    // Fresnel calculations
    float F = fresnel(I, Nf, 1/ior);

    // Surface properties
    Ci = mix(specular, Cs, F);
    Oi = 1;
}
```

### Liquid Properties:
1. **Refraction**: Implement proper IOR (Index of Refraction)
2. **Absorption**: Use Beer-Lambert law for volume absorption
3. **Scattering**: Implement Rayleigh or Mie scattering
4. **Surface Tension**: Create meniscus effects
5. **Caustics**: Use photon mapping for realistic light behavior

## 5. Performance Considerations for Liquid Rendering

### Optimization Strategies:
1. **Level of Detail (LOD)**
   - Reduce geometry complexity for distant liquids
   - Use displacement maps instead of high-poly meshes

2. **Volume Rendering Optimizations**
   - Implement ray marching with adaptive step sizes
   - Use early ray termination for opaque volumes

3. **Photon Mapping**
   - Precompute caustics for static liquid objects
   - Use irradiance caching for indirect illumination

4. **Memory Management**
   - Implement tiled rendering for large liquid volumes
   - Use sparse volume representations

### Recommended Settings for Liquids:
```xml
<!-- Pixie rendering settings for liquids -->
<Attribute name="samples" value="64"/>
<Attribute name="maxdepth" value="10"/>
<Attribute name="photonmap" value="on"/>
<Attribute name="causticphotons" value="1000000"/>
```

## Alternative Recommendations

Since Pixie is no longer maintained, consider these modern alternatives for Maya 2022-2024:

1. **Arnold** - Maya's built-in renderer
2. **RenderMan** (from Pixar) - Actively maintained
3. **V-Ray** - Commercial renderer with excellent liquid support
4. **Cycles** - Open source path tracer
5. **Redshift** - GPU-accelerated renderer

## Conclusion

While Pixie renderer was a capable RenderMan-compliant renderer, its lack of updates since 2015 makes it unsuitable for direct integration with modern Maya versions (2022-2024). For liquid rendering projects, consider using modern alternatives or invest significant development resources to update Pixie's source code for compatibility.

If you must use Pixie, consider:
- Using Maya 2016-2018 for better compatibility
- Implementing a file-based workflow (export to RIB)
- Significant C++ development for modern Maya integration
// LiquidMaterial.h
// Liquid material definition for physically-based rendering

#pragma once

#include <maya/MColor.h>
#include <maya/MString.h>
#include <maya/MStatus.h>
#include <maya/MObject.h>
#include <maya/MFnDependencyNode.h>
#include <string>
#include <array>
#include <memory>

namespace LiquidMaya {

// Material presets for common liquids
enum class LiquidPreset {
    Water,      // Water at 20°C
    Oil,        // Olive oil
    Glass,      // Glass material
    Mercury,    // Liquid mercury
    Custom      // User-defined properties
};

// Liquid material properties
struct LiquidProperties {
    // Optical properties
    MColor color{1.0f, 1.0f, 1.0f};      // Base color (RGB)
    float transparency{1.0f};             // Transparency [0, 1]
    float refractiveIndex{1.33f};         // Refractive index (IOR)
    float reflectivity{0.02f};            // Reflectivity [0, 1]

    // Scattering and absorption
    MColor absorption{0.01f, 0.01f, 0.01f};  // Absorption coefficient (RGB)
    MColor scattering{0.0f, 0.0f, 0.0f};     // Scattering coefficient (RGB)

    // Physical properties
    float surfaceTension{0.0728f};        // Surface tension (N/m)
    float viscosity{0.001f};              // Viscosity (Pa·s)
    float density{1000.0f};               // Density (kg/m³)

    // Volumetric properties
    float volumeAbsorptionDistance{10.0f}; // Mean free path for absorption
    float volumeScatteringDistance{100.0f}; // Mean free path for scattering
    float phaseFunction{0.0f};            // Phase function parameter [-1, 1]

    // Surface properties
    float roughness{0.0f};                // Surface roughness [0, 1]
    float metallic{0.0f};                 // Metallic [0, 1]

    // Special flags
    bool isSubSurface{false};             // Enable subsurface scattering
    bool isThinWalled{false};             // Thin-walled geometry optimization
    bool isVolume{true};                  // Volume rendering flag

    LiquidProperties() = default;
};

class LiquidMaterial {
public:
    // Constructor/destructor
    LiquidMaterial();
    explicit LiquidMaterial(const MString& name);
    explicit LiquidMaterial(const LiquidPreset& preset);
    explicit LiquidMaterial(const LiquidProperties& properties);
    ~LiquidMaterial() = default;

    // Copyable for testing
    LiquidMaterial(const LiquidMaterial& other);
    LiquidMaterial& operator=(const LiquidMaterial& other);
    LiquidMaterial(LiquidMaterial&&) = default;
    LiquidMaterial& operator=(LiquidMaterial&&) = default;

    // Factory methods
    static std::unique_ptr<LiquidMaterial> create();
    static std::unique_ptr<LiquidMaterial> create(const LiquidPreset& preset);
    static std::unique_ptr<LiquidMaterial> create(const LiquidProperties& properties);

    // Property accessors - Color
    MStatus setColor(const MColor& color);
    MColor getColor() const { return m_properties.color; }

    // Property accessors - Transparency
    MStatus setTransparency(float transparency);
    float getTransparency() const { return m_properties.transparency; }

    // Property accessors - Refractive index
    MStatus setRefractiveIndex(float ior);
    float getRefractiveIndex() const { return m_properties.refractiveIndex; }

    // Property accessors - Reflectivity
    MStatus setReflectivity(float reflectivity);
    float getReflectivity() const { return m_properties.reflectivity; }

    // Property accessors - Surface tension
    MStatus setSurfaceTension(float tension);
    float getSurfaceTension() const { return m_properties.surfaceTension; }

    // Property accessors - Viscosity
    MStatus setViscosity(float viscosity);
    float getViscosity() const { return m_properties.viscosity; }

    // Property accessors - Absorption
    MStatus setAbsorption(const MColor& absorption);
    MColor getAbsorption() const { return m_properties.absorption; }

    // Property accessors - Scattering
    MStatus setScattering(const MColor& scattering);
    MColor getScattering() const { return m_properties.scattering; }

    // Property accessors - Physical properties
    MStatus setDensity(float density);
    float getDensity() const { return m_properties.density; }

    MStatus setRoughness(float roughness);
    float getRoughness() const { return m_properties.roughness; }

    MStatus setMetallic(float metallic);
    float getMetallic() const { return m_properties.metallic; }

    // Volumetric properties
    MStatus setVolumeAbsorptionDistance(float distance);
    float getVolumeAbsorptionDistance() const { return m_properties.volumeAbsorptionDistance; }

    MStatus setVolumeScatteringDistance(float distance);
    float getVolumeScatteringDistance() const { return m_properties.volumeScatteringDistance; }

    MStatus setPhaseFunction(float phase);
    float getPhaseFunction() const { return m_properties.phaseFunction; }

    // Special flags
    MStatus setSubSurfaceScattering(bool enabled);
    bool hasSubSurfaceScattering() const { return m_properties.isSubSurface; }

    MStatus setThinWalled(bool enabled);
    bool isThinWalled() const { return m_properties.isThinWalled; }

    MStatus setVolumeRendering(bool enabled);
    bool hasVolumeRendering() const { return m_properties.isVolume; }

    // Preset management
    MStatus loadPreset(const LiquidPreset& preset);
    LiquidPreset getCurrentPreset() const { return m_currentPreset; }
    MString getPresetName() const;
    static MString getPresetName(const LiquidPreset& preset);
    static MStringArray getAllPresetNames();

    // Properties structure access
    const LiquidProperties& getProperties() const { return m_properties; }
    MStatus setProperties(const LiquidProperties& properties);

    // Utility methods
    bool isValid() const;
    MStatus validate();
    MStatus resetToDefaults();

    // Conversion methods
    MString toRIB() const;  // Convert to RIB format
    MStatus saveToFile(const MString& filepath) const;
    MStatus loadFromFile(const MString& filepath);

    // Comparison
    bool equals(const LiquidMaterial& other, float tolerance = 1e-6f) const;
    bool operator==(const LiquidMaterial& other) const;
    bool operator!=(const LiquidMaterial& other) const;

    // Debug
    MString toString() const;
    void print() const;

    // Test-specific methods
    const MString& getName() const { return m_name; }
    bool applyPreset(const MString& presetName);
    std::string serialize() const;
    bool deserialize(const std::string& data);

private:
    // Validation helpers
    MStatus validateColor(const MColor& color) const;
    MStatus validateRange(float value, float min, float max, const MString& name) const;

    // Preset initialization
    void initializePreset(const LiquidPreset& preset);

    // Member data
    LiquidProperties m_properties;
    LiquidPreset m_currentPreset{LiquidPreset::Custom};
    MString m_name{"LiquidMaterial"};
    bool m_isValid{true};

    // Constants
    static constexpr float MIN_TRANSPARENCY = 0.0f;
    static constexpr float MAX_TRANSPARENCY = 1.0f;
    static constexpr float MIN_REFRACTIVE_INDEX = 1.0f;
    static constexpr float MAX_REFRACTIVE_INDEX = 3.0f;
    static constexpr float MIN_REFLECTIVITY = 0.0f;
    static constexpr float MAX_REFLECTIVITY = 1.0f;
    static constexpr float MIN_ROUGHNESS = 0.0f;
    static constexpr float MAX_ROUGHNESS = 1.0f;
    static constexpr float MIN_METALLIC = 0.0f;
    static constexpr float MAX_METALLIC = 1.0f;
    static constexpr float MIN_DENSITY = 1.0f;
    static constexpr float MAX_DENSITY = 20000.0f;
    static constexpr float MIN_SURFACE_TENSION = 0.001f;
    static constexpr float MAX_SURFACE_TENSION = 10.0f;
    static constexpr float MIN_VISCOSITY = 0.00001f;
    static constexpr float MAX_VISCOSITY = 1000.0f;
    static constexpr float MIN_ABSORPTION = 0.0f;
    static constexpr float MAX_ABSORPTION = 1000.0f;
    static constexpr float MIN_SCATTERING = 0.0f;
    static constexpr float MAX_SCATTERING = 1000.0f;
};

// Utility functions
inline MString liquidPresetToString(LiquidPreset preset) {
    return LiquidMaterial::getPresetName(preset);
}

} // namespace LiquidMaya
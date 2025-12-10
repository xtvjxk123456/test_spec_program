// LiquidPresetManager.h
// Manager for liquid material presets

#pragma once

#include <maya/MString.h>
#include <maya/MStringArray.h>
#include <maya/MObject.h>
#include <maya/MFnDependencyNode.h>
#include <maya/MStatus.h>
#include <vector>
#include <map>
#include <memory>

namespace LiquidMaya {

// Forward declarations
class LiquidMaterial;

// Preset definition structure
struct LiquidPresetDefinition {
    MString name;
    MString description;

    // Material properties
    float transparency;
    float refractiveIndex;
    float reflectivity;
    float surfaceTension;
    float viscosity;
    float density;
    float roughness;
    float metallic;

    // Color properties
    float color[3];      // RGB
    float absorption[3]; // RGB
    float scattering[3]; // RGB

    // Volume properties
    float volumeAbsorptionDistance;
    float volumeScatteringDistance;
    float phaseFunction;

    // Flags
    bool isSubSurface;
    bool isThinWalled;
    bool isVolume;

    LiquidPresetDefinition();
    ~LiquidPresetDefinition() = default;
};

// Preset manager class
class LiquidPresetManager {
public:
    // Singleton access
    static LiquidPresetManager& instance();

    // Initialize preset system
    MStatus initialize();
    MStatus loadPresets();

    // Preset management
    MStatus savePreset(const MString& name, const LiquidPresetDefinition& preset);
    MStatus loadPreset(const MString& name, LiquidPresetDefinition& preset);
    MStatus applyPresetToNode(const MString& presetName, MObject& node);
    MStatus applyPresetToMaterial(const MString& presetName, LiquidMaterial& material);

    // Preset listing
    MStringArray getAllPresetNames() const;
    MStringArray getBuiltinPresetNames() const;
    MStringArray getUserPresetNames() const;

    // Preset validation
    bool isPresetAvailable(const MString& name) const;
    MStatus validatePreset(const LiquidPresetDefinition& preset) const;

    // File operations
    MStatus exportPreset(const MString& presetName, const MString& filePath);
    MStatus importPreset(const MString& filePath, const MString& presetName);
    MStatus exportAllPresets(const MString& directoryPath);

    // Preset creation from current selection
    MStatus createPresetFromSelection(const MString& presetName);
    MStatus createPresetFromMaterial(const MString& presetName, const LiquidMaterial& material);

    // Utility methods
    static MString getPresetDirectory();
    static MStatus ensurePresetDirectory();

private:
    LiquidPresetManager() = default;
    ~LiquidPresetManager() = default;
    LiquidPresetManager(const LiquidPresetManager&) = delete;
    LiquidPresetManager& operator=(const LiquidPresetManager&) = delete;

    // Internal helpers
    MStatus loadBuiltinPresets();
    MStatus loadUserPresets();
    MStatus savePresetToFile(const MString& name, const LiquidPresetDefinition& preset);
    MStatus loadPresetFromFile(const MString& filePath, LiquidPresetDefinition& preset);

    // Preset serialization
    MString serializePreset(const LiquidPresetDefinition& preset) const;
    MStatus deserializePreset(const MString& data, LiquidPresetDefinition& preset) const;

    // Member data
    std::map<MString, LiquidPresetDefinition> m_builtinPresets;
    std::map<MString, LiquidPresetDefinition> m_userPresets;
    bool m_isInitialized{false};

    // Constants
    static constexpr const char* kPresetExtension = ".liquidpreset";
    static constexpr const char* kBuiltinPresetPrefix = "__builtin__";
};

// Utility functions
MStatus createWaterPreset(LiquidPresetDefinition& preset);
MStatus createOilPreset(LiquidPresetDefinition& preset);
MStatus createGlassPreset(LiquidPresetDefinition& preset);
MStatus createMercuryPreset(LiquidPresetDefinition& preset);
MStatus createHoneyPreset(LiquidPresetDefinition& preset);
MStatus createMilkPreset(LiquidPresetDefinition& preset);

} // namespace LiquidMaya
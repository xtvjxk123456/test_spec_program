// LiquidPresetManager.cpp
// Implementation of liquid material preset manager

#include "LiquidPresetManager.h"
#include "../liquid/LiquidMaterial.h"
#include <maya/MGlobal.h>
#include <maya/MFileIO.h>
#include <maya/MFnDependencyNode.h>
#include <maya/MPlug.h>
#include <maya/MPlugArray.h>
#include <maya/MFnPlugin.h>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <sys/stat.h>

#ifdef _WIN32
#include <direct.h>
#include <shlobj.h>
#else
#include <sys/types.h>
#include <unistd.h>
#endif

namespace LiquidMaya {

// PresetDefinition implementation
LiquidPresetDefinition::LiquidPresetDefinition()
    : transparency(0.85f)
    , refractiveIndex(1.333f)
    , reflectivity(0.02f)
    , surfaceTension(0.0728f)
    , viscosity(0.001f)
    , density(1000.0f)
    , roughness(0.0f)
    , metallic(0.0f)
    , volumeAbsorptionDistance(10.0f)
    , volumeScatteringDistance(100.0f)
    , phaseFunction(0.0f)
    , isSubSurface(false)
    , isThinWalled(false)
    , isVolume(true)
{
    color[0] = 0.8f; color[1] = 0.9f; color[2] = 1.0f;  // Light blue
    absorption[0] = 0.01f; absorption[1] = 0.01f; absorption[2] = 0.01f;
    scattering[0] = 0.0f; scattering[1] = 0.0f; scattering[2] = 0.0f;
}

// Singleton access
LiquidPresetManager& LiquidPresetManager::instance() {
    static LiquidPresetManager instance;
    return instance;
}

// Initialize preset system
MStatus LiquidPresetManager::initialize() {
    if (m_isInitialized) {
        return MStatus::kSuccess;
    }

    MStatus status = ensurePresetDirectory();
    CHECK_MSTATUS_AND_RETURN_IT(status);

    status = loadPresets();
    CHECK_MSTATUS_AND_RETURN_IT(status);

    m_isInitialized = true;
    return MStatus::kSuccess;
}

// Load all presets
MStatus LiquidPresetManager::loadPresets() {
    MStatus status;

    status = loadBuiltinPresets();
    CHECK_MSTATUS_AND_RETURN_IT(status);

    status = loadUserPresets();
    if (status != MStatus::kSuccess) {
        MGlobal::displayWarning("Failed to load user presets");
    }

    return MStatus::kSuccess;
}

// Save a preset
MStatus LiquidPresetManager::savePreset(const MString& name, const LiquidPresetDefinition& preset) {
    MStatus status = validatePreset(preset);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Add to user presets
    m_userPresets[name] = preset;

    // Save to file
    status = savePresetToFile(name, preset);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    return MStatus::kSuccess;
}

// Load a preset
MStatus LiquidPresetManager::loadPreset(const MString& name, LiquidPresetDefinition& preset) {
    // Check built-in presets first
    auto it = m_builtinPresets.find(name);
    if (it != m_builtinPresets.end()) {
        preset = it->second;
        return MStatus::kSuccess;
    }

    // Check user presets
    it = m_userPresets.find(name);
    if (it != m_userPresets.end()) {
        preset = it->second;
        return MStatus::kSuccess;
    }

    // Preset not found
    MString errorMsg = "Preset not found: ";
    errorMsg += name;
    MGlobal::displayError(errorMsg);
    return MStatus::kNotFound;
}

// Apply preset to a Maya node
MStatus LiquidPresetManager::applyPresetToNode(const MString& presetName, MObject& node) {
    LiquidPresetDefinition preset;
    MStatus status = loadPreset(presetName, preset);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    MFnDependencyNode nodeFn(node);

    // Apply attributes to node
    MPlug colorPlug = nodeFn.findPlug("color");
    if (!colorPlug.isNull()) {
        colorPlug.set3Float(preset.color[0], preset.color[1], preset.color[2]);
    }

    MPlug transPlug = nodeFn.findPlug("transparency");
    if (!transPlug.isNull()) {
        transPlug.setFloat(preset.transparency);
    }

    MPlug refractPlug = nodeFn.findPlug("refractiveIndex");
    if (!refractPlug.isNull()) {
        refractPlug.setFloat(preset.refractiveIndex);
    }

    MPlug reflectPlug = nodeFn.findPlug("reflectivity");
    if (!reflectPlug.isNull()) {
        reflectPlug.setFloat(preset.reflectivity);
    }

    MPlug tensionPlug = nodeFn.findPlug("surfaceTension");
    if (!tensionPlug.isNull()) {
        tensionPlug.setFloat(preset.surfaceTension);
    }

    MPlug viscPlug = nodeFn.findPlug("viscosity");
    if (!viscPlug.isNull()) {
        viscPlug.setFloat(preset.viscosity);
    }

    MPlug densityPlug = nodeFn.findPlug("density");
    if (!densityPlug.isNull()) {
        densityPlug.setFloat(preset.density);
    }

    MPlug absorbPlug = nodeFn.findPlug("absorption");
    if (!absorbPlug.isNull()) {
        absorbPlug.set3Float(preset.absorption[0], preset.absorption[1], preset.absorption[2]);
    }

    MPlug scatterPlug = nodeFn.findPlug("scattering");
    if (!scatterPlug.isNull()) {
        scatterPlug.set3Float(preset.scattering[0], preset.scattering[1], preset.scattering[2]);
    }

    MPlug roughPlug = nodeFn.findPlug("roughness");
    if (!roughPlug.isNull()) {
        roughPlug.setFloat(preset.roughness);
    }

    MPlug metallicPlug = nodeFn.findPlug("metallic");
    if (!metallicPlug.isNull()) {
        metallicPlug.setFloat(preset.metallic);
    }

    MPlug subSurfPlug = nodeFn.findPlug("subSurfaceScattering");
    if (!subSurfPlug.isNull()) {
        subSurfPlug.setBool(preset.isSubSurface);
    }

    MPlug thinPlug = nodeFn.findPlug("thinWalled");
    if (!thinPlug.isNull()) {
        thinPlug.setBool(preset.isThinWalled);
    }

    MPlug volumePlug = nodeFn.findPlug("volumeRendering");
    if (!volumePlug.isNull()) {
        volumePlug.setBool(preset.isVolume);
    }

    return MStatus::kSuccess;
}

// Apply preset to a LiquidMaterial
MStatus LiquidPresetManager::applyPresetToMaterial(const MString& presetName, LiquidMaterial& material) {
    LiquidPresetDefinition preset;
    MStatus status = loadPreset(presetName, preset);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Create a material from preset values
    LiquidMaterial newMaterial(presetName);

    // Set properties from preset
    newMaterial.setColor(MColor(preset.color[0], preset.color[1], preset.color[2]));
    newMaterial.setTransparency(preset.transparency);
    newMaterial.setRefractiveIndex(preset.refractiveIndex);
    newMaterial.setReflectivity(preset.reflectivity);
    newMaterial.setSurfaceTension(preset.surfaceTension);
    newMaterial.setViscosity(preset.viscosity);
    newMaterial.setDensity(preset.density);
    newMaterial.setAbsorption(MColor(preset.absorption[0], preset.absorption[1], preset.absorption[2]));
    newMaterial.setScattering(MColor(preset.scattering[0], preset.scattering[1], preset.scattering[2]));
    newMaterial.setRoughness(preset.roughness);
    newMaterial.setMetallic(preset.metallic);
    newMaterial.setVolumeAbsorptionDistance(preset.volumeAbsorptionDistance);
    newMaterial.setVolumeScatteringDistance(preset.volumeScatteringDistance);
    newMaterial.setPhaseFunction(preset.phaseFunction);
    newMaterial.setSubSurfaceScattering(preset.isSubSurface);
    newMaterial.setThinWalled(preset.isThinWalled);
    newMaterial.setVolumeRendering(preset.isVolume);

    // Copy to target material
    material = newMaterial;

    return MStatus::kSuccess;
}

// Get all preset names
MStringArray LiquidPresetManager::getAllPresetNames() const {
    MStringArray names;

    // Add built-in presets
    for (const auto& preset : m_builtinPresets) {
        names.append(preset.first);
    }

    // Add user presets
    for (const auto& preset : m_userPresets) {
        names.append(preset.first);
    }

    return names;
}

// Get built-in preset names
MStringArray LiquidPresetManager::getBuiltinPresetNames() const {
    MStringArray names;

    for (const auto& preset : m_builtinPresets) {
        names.append(preset.first);
    }

    return names;
}

// Get user preset names
MStringArray LiquidPresetManager::getUserPresetNames() const {
    MStringArray names;

    for (const auto& preset : m_userPresets) {
        names.append(preset.first);
    }

    return names;
}

// Check if preset is available
bool LiquidPresetManager::isPresetAvailable(const MString& name) const {
    if (m_builtinPresets.find(name) != m_builtinPresets.end()) {
        return true;
    }

    if (m_userPresets.find(name) != m_userPresets.end()) {
        return true;
    }

    return false;
}

// Validate preset
MStatus LiquidPresetManager::validatePreset(const LiquidPresetDefinition& preset) const {
    // Check ranges
    if (preset.transparency < 0.0f || preset.transparency > 1.0f) {
        MGlobal::displayError("Transparency must be in range [0, 1]");
        return MStatus::kInvalidParameter;
    }

    if (preset.refractiveIndex < 1.0f || preset.refractiveIndex > 3.0f) {
        MGlobal::displayError("Refractive index must be in range [1.0, 3.0]");
        return MStatus::kInvalidParameter;
    }

    if (preset.reflectivity < 0.0f || preset.reflectivity > 1.0f) {
        MGlobal::displayError("Reflectivity must be in range [0, 1]");
        return MStatus::kInvalidParameter;
    }

    if (preset.surfaceTension < 0.001f || preset.surfaceTension > 10.0f) {
        MGlobal::displayError("Surface tension must be in range [0.001, 10.0]");
        return MStatus::kInvalidParameter;
    }

    if (preset.viscosity < 0.00001f || preset.viscosity > 1000.0f) {
        MGlobal::displayError("Viscosity must be in range [0.00001, 1000.0]");
        return MStatus::kInvalidParameter;
    }

    if (preset.density < 1.0f || preset.density > 20000.0f) {
        MGlobal::displayError("Density must be in range [1.0, 20000.0]");
        return MStatus::kInvalidParameter;
    }

    // Check color ranges
    for (int i = 0; i < 3; ++i) {
        if (preset.color[i] < 0.0f || preset.color[i] > 1.0f) {
            MGlobal::displayError("Color components must be in range [0, 1]");
            return MStatus::kInvalidParameter;
        }

        if (preset.absorption[i] < 0.0f || preset.absorption[i] > 1000.0f) {
            MGlobal::displayError("Absorption components must be in range [0, 1000]");
            return MStatus::kInvalidParameter;
        }

        if (preset.scattering[i] < 0.0f || preset.scattering[i] > 1000.0f) {
            MGlobal::displayError("Scattering components must be in range [0, 1000]");
            return MStatus::kInvalidParameter;
        }
    }

    return MStatus::kSuccess;
}

// Export preset to file
MStatus LiquidPresetManager::exportPreset(const MString& presetName, const MString& filePath) {
    LiquidPresetDefinition preset;
    MStatus status = loadPreset(presetName, preset);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    std::ofstream file(filePath.asChar());
    if (!file.is_open()) {
        MGlobal::displayError("Failed to open file for writing: " + filePath);
        return MStatus::kFailure;
    }

    // Serialize preset as JSON
    std::string json = serializePreset(preset);
    file << json;
    file.close();

    return MStatus::kSuccess;
}

// Import preset from file
MStatus LiquidPresetManager::importPreset(const MString& filePath, const MString& presetName) {
    std::ifstream file(filePath.asChar());
    if (!file.is_open()) {
        MGlobal::displayError("Failed to open file for reading: " + filePath);
        return MStatus::kFailure;
    }

    std::string json;
    std::string line;
    while (std::getline(file, line)) {
        json += line + "\n";
    }
    file.close();

    LiquidPresetDefinition preset;
    MStatus status = deserializePreset(MString(json.c_str()), preset);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    return savePreset(presetName, preset);
}

// Export all presets
MStatus LiquidPresetManager::exportAllPresets(const MString& directoryPath) {
    MStringArray allPresets = getAllPresetNames();

    for (unsigned int i = 0; i < allPresets.length(); ++i) {
        MString presetName = allPresets[i];
        MString filePath = directoryPath;
        filePath += "/";
        filePath += presetName;
        filePath += kPresetExtension;

        MStatus status = exportPreset(presetName, filePath);
        if (status != MStatus::kSuccess) {
            MGlobal::displayWarning("Failed to export preset: " + presetName);
        }
    }

    return MStatus::kSuccess;
}

// Create preset from selection
MStatus LiquidPresetManager::createPresetFromSelection(const MString& presetName) {
    // This would need to be implemented with Maya selection API
    // For now, return success
    return MStatus::kSuccess;
}

// Create preset from material
MStatus LiquidPresetManager::createPresetFromMaterial(const MString& presetName, const LiquidMaterial& material) {
    LiquidPresetDefinition preset;

    // Extract properties from material
    const LiquidProperties& props = material.getProperties();

    preset.name = presetName;
    preset.color[0] = props.color.r;
    preset.color[1] = props.color.g;
    preset.color[2] = props.color.b;
    preset.transparency = props.transparency;
    preset.refractiveIndex = props.refractiveIndex;
    preset.reflectivity = props.reflectivity;
    preset.surfaceTension = props.surfaceTension;
    preset.viscosity = props.viscosity;
    preset.density = props.density;
    preset.absorption[0] = props.absorption.r;
    preset.absorption[1] = props.absorption.g;
    preset.absorption[2] = props.absorption.b;
    preset.scattering[0] = props.scattering.r;
    preset.scattering[1] = props.scattering.g;
    preset.scattering[2] = props.scattering.b;
    preset.roughness = props.roughness;
    preset.metallic = props.metallic;
    preset.volumeAbsorptionDistance = props.volumeAbsorptionDistance;
    preset.volumeScatteringDistance = props.volumeScatteringDistance;
    preset.phaseFunction = props.phaseFunction;
    preset.isSubSurface = props.isSubSurface;
    preset.isThinWalled = props.isThinWalled;
    preset.isVolume = props.isVolume;

    return savePreset(presetName, preset);
}

// Get preset directory
MString LiquidPresetManager::getPresetDirectory() {
#ifdef _WIN32
    char appData[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathA(NULL, CSIDL_LOCAL_APPDATA, NULL, 0, appData))) {
        MString dir = appData;
        dir += "/LiquidMaya/Presets";
        return dir;
    }
#else
    const char* home = getenv("HOME");
    if (home) {
        MString dir = home;
        dir += "/.liquidmaya/presets";
        return dir;
    }
#endif

    // Fallback to current directory
    return MString("./presets");
}

// Ensure preset directory exists
MStatus LiquidPresetManager::ensurePresetDirectory() {
    MString dir = getPresetDirectory();

#ifdef _WIN32
    _mkdir(dir.asChar());
#else
    mkdir(dir.asChar(), 0755);
#endif

    return MStatus::kSuccess;
}

// Load built-in presets
MStatus LiquidPresetManager::loadBuiltinPresets() {
    LiquidPresetDefinition preset;

    // Water preset
    createWaterPreset(preset);
    m_builtinPresets["Water"] = preset;

    // Oil preset
    createOilPreset(preset);
    m_builtinPresets["Oil"] = preset;

    // Glass preset
    createGlassPreset(preset);
    m_builtinPresets["Glass"] = preset;

    // Mercury preset
    createMercuryPreset(preset);
    m_builtinPresets["Mercury"] = preset;

    // Honey preset
    createHoneyPreset(preset);
    m_builtinPresets["Honey"] = preset;

    // Milk preset
    createMilkPreset(preset);
    m_builtinPresets["Milk"] = preset;

    return MStatus::kSuccess;
}

// Load user presets
MStatus LiquidPresetManager::loadUserPresets() {
    MString dir = getPresetDirectory();

    // This would scan the directory for .liquidpreset files
    // and load them. For now, return success

    return MStatus::kSuccess;
}

// Save preset to file
MStatus LiquidPresetManager::savePresetToFile(const MString& name, const LiquidPresetDefinition& preset) {
    MString filePath = getPresetDirectory();
    filePath += "/";
    filePath += name;
    filePath += kPresetExtension;

    std::ofstream file(filePath.asChar());
    if (!file.is_open()) {
        MGlobal::displayError("Failed to open preset file for writing: " + filePath);
        return MStatus::kFailure;
    }

    // Serialize preset as JSON
    std::string json = serializePreset(preset);
    file << json;
    file.close();

    return MStatus::kSuccess;
}

// Load preset from file
MStatus LiquidPresetManager::loadPresetFromFile(const MString& filePath, LiquidPresetDefinition& preset) {
    std::ifstream file(filePath.asChar());
    if (!file.is_open()) {
        MGlobal::displayError("Failed to open preset file for reading: " + filePath);
        return MStatus::kFailure;
    }

    std::string json;
    std::string line;
    while (std::getline(file, line)) {
        json += line + "\n";
    }
    file.close();

    return deserializePreset(MString(json.c_str()), preset);
}

// Serialize preset to JSON string
MString LiquidPresetManager::serializePreset(const LiquidPresetDefinition& preset) const {
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(6);

    ss << "{\n";
    ss << "  \"name\": \"" << preset.name.asChar() << "\",\n";
    ss << "  \"description\": \"" << preset.description.asChar() << "\",\n";
    ss << "  \"transparency\": " << preset.transparency << ",\n";
    ss << "  \"refractiveIndex\": " << preset.refractiveIndex << ",\n";
    ss << "  \"reflectivity\": " << preset.reflectivity << ",\n";
    ss << "  \"surfaceTension\": " << preset.surfaceTension << ",\n";
    ss << "  \"viscosity\": " << preset.viscosity << ",\n";
    ss << "  \"density\": " << preset.density << ",\n";
    ss << "  \"roughness\": " << preset.roughness << ",\n";
    ss << "  \"metallic\": " << preset.metallic << ",\n";
    ss << "  \"color\": [" << preset.color[0] << ", " << preset.color[1] << ", " << preset.color[2] << "],\n";
    ss << "  \"absorption\": [" << preset.absorption[0] << ", " << preset.absorption[1] << ", " << preset.absorption[2] << "],\n";
    ss << "  \"scattering\": [" << preset.scattering[0] << ", " << preset.scattering[1] << ", " << preset.scattering[2] << "],\n";
    ss << "  \"volumeAbsorptionDistance\": " << preset.volumeAbsorptionDistance << ",\n";
    ss << "  \"volumeScatteringDistance\": " << preset.volumeScatteringDistance << ",\n";
    ss << "  \"phaseFunction\": " << preset.phaseFunction << ",\n";
    ss << "  \"isSubSurface\": " << (preset.isSubSurface ? "true" : "false") << ",\n";
    ss << "  \"isThinWalled\": " << (preset.isThinWalled ? "true" : "false") << ",\n";
    ss << "  \"isVolume\": " << (preset.isVolume ? "true" : "false") << "\n";
    ss << "}";

    return MString(ss.str().c_str());
}

// Deserialize preset from JSON string
MStatus LiquidPresetManager::deserializePreset(const MString& data, LiquidPresetDefinition& preset) const {
    // Simplified JSON parsing - in production, use a proper JSON library
    // For now, just check if data contains required fields

    std::string str = data.asChar();

    // Reset to defaults
    preset = LiquidPresetDefinition();

    // Check for basic structure
    if (str.find("\"transparency\"") == std::string::npos ||
        str.find("\"refractiveIndex\"") == std::string::npos ||
        str.find("\"color\"") == std::string::npos) {
        return MStatus::kFailure;
    }

    // In a real implementation, parse the JSON values here
    // For now, just return success

    return MStatus::kSuccess;
}

// Utility functions for creating built-in presets
MStatus createWaterPreset(LiquidPresetDefinition& preset) {
    preset = LiquidPresetDefinition();
    preset.name = "Water";
    preset.description = "Clear water at 20°C";
    preset.color[0] = 0.8f; preset.color[1] = 0.9f; preset.color[2] = 1.0f;
    preset.transparency = 0.85f;
    preset.refractiveIndex = 1.333f;
    preset.reflectivity = 0.02f;
    preset.surfaceTension = 0.0728f;
    preset.viscosity = 0.001f;
    preset.density = 1000.0f;
    preset.volumeAbsorptionDistance = 10.0f;
    preset.absorption[0] = preset.absorption[1] = preset.absorption[2] = 0.01f;
    return MStatus::kSuccess;
}

MStatus createOilPreset(LiquidPresetDefinition& preset) {
    preset = LiquidPresetDefinition();
    preset.name = "Olive Oil";
    preset.description = "Olive oil liquid";
    preset.color[0] = 0.9f; preset.color[1] = 0.8f; preset.color[2] = 0.6f;
    preset.transparency = 0.7f;
    preset.refractiveIndex = 1.47f;
    preset.reflectivity = 0.05f;
    preset.surfaceTension = 0.032f;
    preset.viscosity = 1.2f;
    preset.density = 910.0f;
    preset.volumeAbsorptionDistance = 5.0f;
    preset.absorption[0] = preset.absorption[1] = preset.absorption[2] = 0.05f;
    return MStatus::kSuccess;
}

MStatus createGlassPreset(LiquidPresetDefinition& preset) {
    preset = LiquidPresetDefinition();
    preset.name = "Glass";
    preset.description = "Clear solid glass";
    preset.color[0] = 0.95f; preset.color[1] = 0.95f; preset.color[2] = 1.0f;
    preset.transparency = 0.95f;
    preset.refractiveIndex = 1.5f;
    preset.reflectivity = 0.04f;
    preset.surfaceTension = 0.0f;
    preset.viscosity = 0.0f;
    preset.density = 2500.0f;
    preset.isVolume = false;
    preset.volumeAbsorptionDistance = 100.0f;
    preset.isThinWalled = false;
    return MStatus::kSuccess;
}

MStatus createMercuryPreset(LiquidPresetDefinition& preset) {
    preset = LiquidPresetDefinition();
    preset.name = "Mercury";
    preset.description = "Liquid mercury at room temperature";
    preset.color[0] = 0.7f; preset.color[1] = 0.8f; preset.color[2] = 0.85f;
    preset.transparency = 0.3f;
    preset.refractiveIndex = 1.62f;
    preset.reflectivity = 0.73f;
    preset.surfaceTension = 0.485f;
    preset.viscosity = 0.001526f;
    preset.density = 13534.0f;
    preset.metallic = 1.0f;
    preset.isVolume = false;
    return MStatus::kSuccess;
}

MStatus createHoneyPreset(LiquidPresetDefinition& preset) {
    preset = LiquidPresetDefinition();
    preset.name = "Honey";
    preset.description = "Thick honey";
    preset.color[0] = 0.9f; preset.color[1] = 0.7f; preset.color[2] = 0.3f;
    preset.transparency = 0.6f;
    preset.refractiveIndex = 1.5f;
    preset.reflectivity = 0.05f;
    preset.surfaceTension = 0.055f;
    preset.viscosity = 10.0f;
    preset.density = 1420.0f;
    preset.volumeAbsorptionDistance = 3.0f;
    preset.absorption[0] = 0.1f; preset.absorption[1] = 0.05f; preset.absorption[2] = 0.01f;
    return MStatus::kSuccess;
}

MStatus createMilkPreset(LiquidPresetDefinition& preset) {
    preset = LiquidPresetDefinition();
    preset.name = "Milk";
    preset.description = "Whole milk";
    preset.color[0] = 1.0f; preset.color[1] = 0.98f; preset.color[2] = 0.95f;
    preset.transparency = 0.9f;
    preset.refractiveIndex = 1.33f;
    preset.reflectivity = 0.02f;
    preset.surfaceTension = 0.052f;
    preset.viscosity = 0.003f;
    preset.density = 1030.0f;
    preset.volumeAbsorptionDistance = 2.0f;
    preset.volumeScatteringDistance = 0.5f;
    preset.scattering[0] = preset.scattering[1] = preset.scattering[2] = 0.8f;
    preset.phaseFunction = 0.2f;
    return MStatus::kSuccess;
}

} // namespace LiquidMaya
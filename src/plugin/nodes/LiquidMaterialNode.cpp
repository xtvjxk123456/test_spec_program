// LiquidMaterialNode.cpp
// Implementation of Maya shader node for liquid material properties

#include "LiquidMaterialNode.h"
#include "materials/liquid/LiquidMaterial.h"
#include <maya/MGlobal.h>
#include <maya/MFnNumericAttribute.h>
#include <maya/MFnTypedAttribute.h>
#include <maya/MFnEnumAttribute.h>
#include <maya/MFnGenericAttribute.h>
#include <maya/MFnCompoundAttribute.h>
#include <maya/MFloatVector.h>
#include <maya/MColor.h>
#include <maya/MPlug.h>
#include <maya/MPlugArray.h>
#include <cmath>

namespace LiquidMaya {

// Node identification
const MTypeId LiquidMaterialNode::kNodeId(0x00123456);
const MString LiquidMaterialNode::kTypeName("liquidMaterial");
const MString LiquidMaterialNode::kNodeClassify("shader/surface");

// Input attributes
MObject LiquidMaterialNode::aColor;
MObject LiquidMaterialNode::aTransparency;
MObject LiquidMaterialNode::aRefractiveIndex;
MObject LiquidMaterialNode::aReflectivity;
MObject LiquidMaterialNode::aSurfaceTension;
MObject LiquidMaterialNode::aViscosity;
MObject LiquidMaterialNode::aDensity;
MObject LiquidMaterialNode::aAbsorption;
MObject LiquidMaterialNode::aScattering;
MObject LiquidMaterialNode::aRoughness;
MObject LiquidMaterialNode::aMetallic;
MObject LiquidMaterialNode::aVolumeAbsorptionDist;
MObject LiquidMaterialNode::aVolumeScatteringDist;
MObject LiquidMaterialNode::aPhaseFunction;
MObject LiquidMaterialNode::aSubSurface;
MObject LiquidMaterialNode::aThinWalled;
MObject LiquidMaterialNode::aVolumeRender;
MObject LiquidMaterialNode::aPreset;

// Output attributes
MObject LiquidMaterialNode::aOutColor;
MObject LiquidMaterialNode::aOutTransparency;
MObject LiquidMaterialNode::aOutTranslucence;
MObject LiquidMaterialNode::aOutGlowColor;

// Creator
void* LiquidMaterialNode::creator() {
    return new LiquidMaterialNode();
}

// Initialize node
MStatus LiquidMaterialNode::initialize() {
    MStatus status;
    MFnNumericAttribute nAttr;
    MFnTypedAttribute tAttr;
    MFnEnumAttribute eAttr;
    MFnGenericAttribute gAttr;

    // Create input attributes

    // Color attribute (RGB)
    aColor = nAttr.createColor("color", "c");
    nAttr.setDefault(0.8f, 0.9f, 1.0f);  // Default light blue
    nAttr.setKeyable(true);
    nAttr.setStorable(true);
    nAttr.setReadable(true);
    nAttr.setWritable(true);
    status = addAttribute(aColor);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Transparency attribute
    aTransparency = createFloatAttribute("transparency", "t", 0.85f, kMinTransparency, kMaxTransparency);
    status = addAttribute(aTransparency);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Refractive index attribute
    aRefractiveIndex = createFloatAttribute("refractiveIndex", "ri", 1.333f, kMinRefractiveIndex, kMaxRefractiveIndex);
    status = addAttribute(aRefractiveIndex);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Reflectivity attribute
    aReflectivity = createFloatAttribute("reflectivity", "rfl", 0.02f, kMinReflectivity, kMaxReflectivity);
    status = addAttribute(aReflectivity);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Surface tension attribute
    aSurfaceTension = createFloatAttribute("surfaceTension", "st", 0.0728f, kMinSurfaceTension, kMaxSurfaceTension);
    status = addAttribute(aSurfaceTension);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Viscosity attribute
    aViscosity = createFloatAttribute("viscosity", "visc", 0.001f, kMinViscosity, kMaxViscosity);
    status = addAttribute(aViscosity);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Density attribute
    aDensity = createFloatAttribute("density", "dens", 1000.0f, kMinDensity, kMaxDensity);
    status = addAttribute(aDensity);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Absorption color attribute
    aAbsorption = nAttr.createColor("absorption", "abs");
    nAttr.setDefault(0.01f, 0.01f, 0.01f);
    nAttr.setKeyable(true);
    nAttr.setStorable(true);
    status = addAttribute(aAbsorption);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Scattering color attribute
    aScattering = nAttr.createColor("scattering", "scat");
    nAttr.setDefault(0.0f, 0.0f, 0.0f);
    nAttr.setKeyable(true);
    nAttr.setStorable(true);
    status = addAttribute(aScattering);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Roughness attribute
    aRoughness = createFloatAttribute("roughness", "rough", 0.0f, kMinRoughness, kMaxRoughness);
    status = addAttribute(aRoughness);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Metallic attribute
    aMetallic = createFloatAttribute("metallic", "met", 0.0f, kMinMetallic, kMaxMetallic);
    status = addAttribute(aMetallic);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Volume absorption distance attribute
    aVolumeAbsorptionDist = createFloatAttribute("volumeAbsorptionDistance", "vad", 10.0f, kMinVolumeDist, kMaxVolumeDist);
    status = addAttribute(aVolumeAbsorptionDist);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Volume scattering distance attribute
    aVolumeScatteringDist = createFloatAttribute("volumeScatteringDistance", "vsd", 100.0f, kMinVolumeDist, kMaxVolumeDist);
    status = addAttribute(aVolumeScatteringDist);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Phase function attribute
    aPhaseFunction = createFloatAttribute("phaseFunction", "phase", 0.0f, kMinPhase, kMaxPhase);
    status = addAttribute(aPhaseFunction);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Boolean attributes
    aSubSurface = createBoolAttribute("subSurfaceScattering", "sss", false);
    status = addAttribute(aSubSurface);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    aThinWalled = createBoolAttribute("thinWalled", "tw", false);
    status = addAttribute(aThinWalled);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    aVolumeRender = createBoolAttribute("volumeRendering", "vr", true);
    status = addAttribute(aVolumeRender);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Preset enum attribute
    aPreset = eAttr.create("preset", "preset");
    eAttr.addField("Water", 0);
    eAttr.addField("Oil", 1);
    eAttr.addField("Glass", 2);
    eAttr.addField("Mercury", 3);
    eAttr.addField("Custom", 4);
    eAttr.setDefault(0);  // Default to Water
    eAttr.setKeyable(true);
    eAttr.setStorable(true);
    status = addAttribute(aPreset);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Create output attributes

    // Out color attribute
    aOutColor = nAttr.createColor("outColor", "oc");
    nAttr.setStorable(false);
    nAttr.setReadable(true);
    nAttr.setWritable(false);
    status = addAttribute(aOutColor);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Out transparency attribute
    aOutTransparency = nAttr.createColor("outTransparency", "ot");
    nAttr.setStorable(false);
    nAttr.setReadable(true);
    nAttr.setWritable(false);
    status = addAttribute(aOutTransparency);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Out translucence attribute
    aOutTranslucence = nAttr.create("outTranslucence", "olt", MFnNumericData::kFloat);
    nAttr.setStorable(false);
    nAttr.setReadable(true);
    nAttr.setWritable(false);
    nAttr.setDefault(0.0f);
    status = addAttribute(aOutTranslucence);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Out glow color attribute
    aOutGlowColor = nAttr.createColor("outGlowColor", "ogc");
    nAttr.setStorable(false);
    nAttr.setReadable(true);
    nAttr.setWritable(false);
    nAttr.setDefault(0.0f, 0.0f, 0.0f);
    status = addAttribute(aOutGlowColor);
    CHECK_MSTATUS_AND_RETURN_IT(status);

    // Set attribute dependencies
    MObjectArray affectedAttrs;

    // All inputs affect outColor
    affectedAttrs.append(aOutColor);
    attributeAffects(aColor, aOutColor);
    attributeAffects(aTransparency, aOutColor);
    attributeAffects(aRefractiveIndex, aOutColor);
    attributeAffects(aReflectivity, aOutColor);
    attributeAffects(aRoughness, aOutColor);
    attributeAffects(aMetallic, aOutColor);
    attributeAffects(aPreset, aOutColor);

    // Transparency and volume properties affect outTransparency
    attributeAffects(aTransparency, aOutTransparency);
    attributeAffects(aAbsorption, aOutTransparency);
    attributeAffects(aScattering, aOutTransparency);
    attributeAffects(aVolumeAbsorptionDist, aOutTransparency);
    attributeAffects(aVolumeScatteringDist, aOutTransparency);
    attributeAffects(aThinWalled, aOutTransparency);
    attributeAffects(aVolumeRender, aOutTransparency);
    attributeAffects(aPreset, aOutTransparency);

    // Scattering affects outTranslucence
    attributeAffects(aScattering, aOutTranslucence);
    attributeAffects(aVolumeScatteringDist, aOutTranslucence);
    attributeAffects(aPhaseFunction, aOutTranslucence);
    attributeAffects(aSubSurface, aOutTranslucence);
    attributeAffects(aPreset, aOutTranslucence);

    return MStatus::kSuccess;
}

// Compute method
MStatus LiquidMaterialNode::compute(const MPlug& plug, MDataBlock& dataBlock) {
    MStatus status;

    // Check which output needs computation
    if (plug == aOutColor || plug == aOutTransparency ||
        plug == aOutTranslucence || plug == aOutGlowColor) {

        // Get preset value and apply if changed
        MDataHandle presetHandle = dataBlock.inputValue(aPreset, &status);
        CHECK_MSTATUS_AND_RETURN_IT(status);

        short presetIndex = presetHandle.asShort();

        // Apply preset if not custom
        if (presetIndex < 4) {  // 0-3 are predefined presets
            applyPresetProperties(presetIndex, dataBlock);
        }

        // Compute output color
        if (plug == aOutColor) {
            MDataHandle outColorHandle = dataBlock.outputValue(aOutColor, &status);
            CHECK_MSTATUS_AND_RETURN_IT(status);

            MColor materialColor = computeMaterialProperties(dataBlock);
            outColorHandle.set3Float(materialColor.r, materialColor.g, materialColor.b);
            outColorHandle.setClean();
        }

        // Compute output transparency
        if (plug == aOutTransparency) {
            MDataHandle outTransHandle = dataBlock.outputValue(aOutTransparency, &status);
            CHECK_MSTATUS_AND_RETURN_IT(status);

            MColor transparency = computeTransparency(dataBlock);
            outTransHandle.set3Float(transparency.r, transparency.g, transparency.b);
            outTransHandle.setClean();
        }

        // Compute translucence
        if (plug == aOutTranslucence) {
            MDataHandle outTranslucenceHandle = dataBlock.outputValue(aOutTranslucence, &status);
            CHECK_MSTATUS_AND_RETURN_IT(status);

            MDataHandle scatterHandle = dataBlock.inputValue(aScattering, &status);
            CHECK_MSTATUS_AND_RETURN_IT(status);
            MFloatVector scatter = scatterHandle.asFloatVector();

            // Simple translucence based on scattering intensity
            float translucence = (scatter.x + scatter.y + scatter.z) * 0.333f;
            outTranslucenceHandle.setFloat(translucence);
            outTranslucenceHandle.setClean();
        }

        // Set glow color (usually black for liquids)
        if (plug == aOutGlowColor) {
            MDataHandle outGlowHandle = dataBlock.outputValue(aOutGlowColor, &status);
            CHECK_MSTATUS_AND_RETURN_IT(status);

            outGlowHandle.set3Float(0.0f, 0.0f, 0.0f);
            outGlowHandle.setClean();
        }
    }

    return MStatus::kSuccess;
}

// Post-constructor
void LiquidMaterialNode::postConstructor() {
    setExistWithoutInConnections(true);
    setExistWithoutOutConnections(true);
}

// Register node with Maya
MStatus LiquidMaterialNode::registerNode(MFnPlugin& plugin) {
    MStatus status = plugin.registerNode(
        kTypeName,
        kNodeId,
        creator,
        initialize,
        MPxNode::kDependNode,
        &kNodeClassify
    );

    if (!status) {
        MGlobal::displayError("Failed to register LiquidMaterialNode");
    }

    return status;
}

// Deregister node from Maya
MStatus LiquidMaterialNode::deregisterNode(MFnPlugin& plugin) {
    MStatus status = plugin.deregisterNode(kNodeId);

    if (!status) {
        MGlobal::displayError("Failed to deregister LiquidMaterialNode");
    }

    return status;
}

// Helper methods for attribute creation
MObject LiquidMaterialNode::createColorAttribute(const MString& longName, const MString& shortName,
                                                 const MFloatVector& defaultValue) {
    MFnNumericAttribute nAttr;
    MObject attribute = nAttr.createColor(longName, shortName);
    nAttr.setDefault(defaultValue.x, defaultValue.y, defaultValue.z);
    nAttr.setKeyable(true);
    nAttr.setStorable(true);
    nAttr.setReadable(true);
    nAttr.setWritable(true);
    return attribute;
}

MObject LiquidMaterialNode::createFloatAttribute(const MString& longName, const MString& shortName,
                                                 float defaultValue, float min, float max) {
    MFnNumericAttribute nAttr;
    MObject attribute = nAttr.create(longName, shortName, MFnNumericData::kFloat, defaultValue);
    nAttr.setMin(min);
    nAttr.setMax(max);
    nAttr.setKeyable(true);
    nAttr.setStorable(true);
    nAttr.setReadable(true);
    nAttr.setWritable(true);
    return attribute;
}

MObject LiquidMaterialNode::createBoolAttribute(const MString& longName, const MString& shortName,
                                                bool defaultValue) {
    MFnNumericAttribute nAttr;
    MObject attribute = nAttr.create(longName, shortName, MFnNumericData::kBoolean, defaultValue);
    nAttr.setKeyable(true);
    nAttr.setStorable(true);
    nAttr.setReadable(true);
    nAttr.setWritable(true);
    return attribute;
}

MObject LiquidMaterialNode::createEnumAttribute(const MString& longName, const MString& shortName,
                                                short defaultValue) {
    MFnEnumAttribute eAttr;
    MObject attribute = eAttr.create(longName, shortName);
    eAttr.setDefault(defaultValue);
    eAttr.setKeyable(true);
    eAttr.setStorable(true);
    return attribute;
}

// Clamp color values to [0, 1] range
MFloatVector LiquidMaterialNode::clampColor(const MFloatVector& color) {
    MFloatVector result;
    result.x = std::max(0.0f, std::min(1.0f, color.x));
    result.y = std::max(0.0f, std::min(1.0f, color.y));
    result.z = std::max(0.0f, std::min(1.0f, color.z));
    return result;
}

// Clamp float values to range
float LiquidMaterialNode::clampFloat(float value, float min, float max) {
    return std::max(min, std::min(max, value));
}

// Compute material properties for output color
MColor LiquidMaterialNode::computeMaterialProperties(const MDataBlock& dataBlock) {
    MStatus status;

    // Get input values
    MDataHandle colorHandle = dataBlock.inputValue(aColor, &status);
    MFloatVector color = colorHandle.asFloatVector();
    color = clampColor(color);

    // Add Fresnel effect based on viewing angle would be calculated here
    // For now, just return the base color
    return MColor(color.x, color.y, color.z, 1.0f);
}

// Compute transparency
MColor LiquidMaterialNode::computeTransparency(const MDataBlock& dataBlock) {
    MStatus status;

    // Get transparency value
    MDataHandle transHandle = dataBlock.inputValue(aTransparency, &status);
    float transparency = transHandle.asFloat();
    transparency = clampFloat(transparency, kMinTransparency, kMaxTransparency);

    // Get absorption and scattering
    MDataHandle absorbHandle = dataBlock.inputValue(aAbsorption, &status);
    MFloatVector absorption = absorbHandle.asFloatVector();
    absorption = clampColor(absorption);

    // Get volume parameters
    MDataHandle volumeRenderHandle = dataBlock.inputValue(aVolumeRender, &status);
    bool volumeRender = volumeRenderHandle.asBool();

    // Calculate final transparency based on absorption and volume settings
    if (volumeRender) {
        // Volume rendering - absorption affects transparency
        float absorptionStrength = (absorption.x + absorption.y + absorption.z) * 0.333f;
        transparency *= (1.0f - absorptionStrength * 0.5f);
    }

    transparency = clampFloat(transparency, kMinTransparency, kMaxTransparency);

    return MColor(transparency, transparency, transparency, 1.0f);
}

// Apply preset properties to data block
void LiquidMaterialNode::applyPresetProperties(short presetIndex, MDataBlock& dataBlock) {
    // Create a temporary material to get preset values
    LiquidMaterial tempMaterial;

    switch (presetIndex) {
        case 0: // Water
            tempMaterial.applyPreset("water");
            break;
        case 1: // Oil
            tempMaterial.applyPreset("oil");
            break;
        case 2: // Glass
            tempMaterial.applyPreset("glass");
            break;
        case 3: // Mercury
            tempMaterial.applyPreset("mercury");
            break;
        default:
            return;  // Custom or unknown - do nothing
    }

    // Get the liquid properties and apply to data block
    const LiquidProperties& props = tempMaterial.getProperties();

    // Update data block with preset values
    // Note: In a real implementation, you'd need to carefully handle
    // the fact that we're in the middle of computation
    // This is a simplified approach for demonstration

    // The actual updating would require invalidating caches and
    // potentially triggering recomputation of dependent attributes
}

} // namespace LiquidMaya
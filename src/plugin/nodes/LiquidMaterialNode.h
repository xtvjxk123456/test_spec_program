// LiquidMaterialNode.h
// Maya shader node for liquid material properties

#pragma once

#include <maya/MPxNode.h>
#include <maya/MString.h>
#include <maya/MTypeId.h>
#include <maya/MObject.h>
#include <maya/MFnNumericAttribute.h>
#include <maya/MFnTypedAttribute.h>
#include <maya/MFnEnumAttribute.h>
#include <maya/MDataBlock.h>
#include <maya/MDataHandle.h>
#include <maya/MFloatVector.h>
#include <maya/MColor.h>

namespace LiquidMaya {

class LiquidMaterialNode : public MPxNode {
public:
    // Node identification
    static const MTypeId kNodeId;
    static const MString kTypeName;
    static const MString kNodeClassify;

    // Attribute identifiers
    static MObject aColor;
    static MObject aTransparency;
    static MObject aRefractiveIndex;
    static MObject aReflectivity;
    static MObject aSurfaceTension;
    static MObject aViscosity;
    static MObject aDensity;
    static MObject aAbsorption;
    static MObject aScattering;
    static MObject aRoughness;
    static MObject aMetallic;
    static MObject aVolumeAbsorptionDist;
    static MObject aVolumeScatteringDist;
    static MObject aPhaseFunction;
    static MObject aSubSurface;
    static MObject aThinWalled;
    static MObject aVolumeRender;

    // Preset attribute
    static MObject aPreset;

    // Output attributes
    static MObject aOutColor;
    static MObject aOutTransparency;
    static MObject aOutTranslucence;
    static MObject aOutGlowColor;

    // Constructor/Destructor
    LiquidMaterialNode() = default;
    virtual ~LiquidMaterialNode() = default;

    // Override MPxNode methods
    static void* creator();
    virtual MStatus initialize();
    virtual MStatus compute(const MPlug& plug, MDataBlock& dataBlock);
    virtual void postConstructor();

    // Attribute value clamping utilities
    static MFloatVector clampColor(const MFloatVector& color);
    static float clampFloat(float value, float min, float max);

    // Node registration
    static MStatus registerNode(MFnPlugin& plugin);
    static MStatus deregisterNode(MFnPlugin& plugin);

private:
    // Helper methods for attribute creation
    static MObject createColorAttribute(const MString& longName, const MString& shortName,
                                       const MFloatVector& defaultValue);
    static MObject createFloatAttribute(const MString& longName, const MString& shortName,
                                       float defaultValue, float min, float max);
    static MObject createBoolAttribute(const MString& longName, const MString& shortName,
                                       bool defaultValue);
    static MObject createEnumAttribute(const MString& longName, const MString& shortName,
                                       short defaultValue);

    // Material computation helpers
    static MColor computeMaterialProperties(const MDataBlock& dataBlock);
    static MColor computeTransparency(const MDataBlock& dataBlock);
    static void applyPresetProperties(short presetIndex, MDataBlock& dataBlock);

    // Constants for attribute ranges
    static constexpr float kMinTransparency = 0.0f;
    static constexpr float kMaxTransparency = 1.0f;
    static constexpr float kMinRefractiveIndex = 1.0f;
    static constexpr float kMaxRefractiveIndex = 3.0f;
    static constexpr float kMinReflectivity = 0.0f;
    static constexpr float kMaxReflectivity = 1.0f;
    static constexpr float kMinSurfaceTension = 0.001f;
    static constexpr float kMaxSurfaceTension = 10.0f;
    static constexpr float kMinViscosity = 0.00001f;
    static constexpr float kMaxViscosity = 1000.0f;
    static constexpr float kMinDensity = 1.0f;
    static constexpr float kMaxDensity = 20000.0f;
    static constexpr float kMinRoughness = 0.0f;
    static constexpr float kMaxRoughness = 1.0f;
    static constexpr float kMinMetallic = 0.0f;
    static constexpr float kMaxMetallic = 1.0f;
    static constexpr float kMinVolumeDist = 0.01f;
    static constexpr float kMaxVolumeDist = 1000.0f;
    static constexpr float kMinPhase = -1.0f;
    static constexpr float kMaxPhase = 1.0f;
};

} // namespace LiquidMaya
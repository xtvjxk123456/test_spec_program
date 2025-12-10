// RIBExporter.h
// RIB (RenderMan Interface Bytestream) export functionality

#pragma once

#include <maya/MStatus.h>
#include <maya/MString.h>
#include <maya/MObject.h>
#include <maya/MColor.h>
#include <maya/MVector.h>
#include <maya/MPoint.h>
#include <maya/MMatrix.h>
#include <vector>
#include <map>

namespace LiquidMaya {

// RIB export options
struct RIBExportOptions {
    int pixelSamples;
    float shadingRate;
    int maxTraceDepth;
    MString bucketOrder;
    MString compression;
    bool binaryFormat;
    bool includeComments;
    MString outputFormat;

    RIBExportOptions()
        : pixelSamples(64)
        , shadingRate(1.0f)
        , maxTraceDepth(10)
        , bucketOrder("horizontal")
        , compression("none")
        , binaryFormat(false)
        , includeComments(true)
        , outputFormat("exr") {}
};

// RIB exporter class
class RIBExporter {
public:
    RIBExporter();
    ~RIBExporter();

    // Initialize exporter
    MStatus initialize(const MString& filePath, const RIBExportOptions& options);

    // Export scene
    MStatus exportScene(const MObject& sceneRoot = MObject::kNullObj);

    // Export components
    MStatus exportHeader();
    MStatus exportCamera(const MObject& camera);
    MStatus exportLights();
    MStatus exportGeometry();
    MStatus exportShaders();
    MStatus exportDisplay();

    // RIB generation functions
    MStatus beginWorld();
    MStatus endWorld();
    MStatus beginFrame(int frame);
    MStatus endFrame();

    // Low-level RIB writing
    MStatus writeLine(const MString& line);
    MStatus writeComment(const MString& comment);
    MStatus writeAttribute(const MString& name, const MString& value);
    MStatus writeAttribute(const MString& name, double value);
    MStatus writeAttribute(const MString& name, const MColor& color);
    MStatus writeAttribute(const MString& name, const MVector& vector);
    MStatus writeAttribute(const MString& name, const MPoint& point);
    MStatus writeMatrix(const MMatrix& matrix);

    // Error handling
    MString getLastError() const { return m_lastError; }
    bool hasErrors() const { return m_hasErrors; }

private:
    // File operations
    FILE* m_file;
    MString m_filePath;
    RIBExportOptions m_options;
    MString m_lastError;
    bool m_hasErrors;
    bool m_isInitialized;

    // Scene data
    std::vector<MObject> m_cameras;
    std::vector<MObject> m_lights;
    std::vector<MObject> m_geometry;
    std::map<MObject, MString> m_shaders;

    // Helper methods
    MStatus openFile();
    MStatus closeFile();
    void setError(const MString& error);

    // Export helpers
    MStatus exportTransform(const MObject& transform);
    MStatus exportShape(const MObject& shape);
    MStatus exportMesh(const MObject& mesh);
    MStatus exportNurbs(const MObject& nurbs);
    MStatus exportSubdivision(const MObject& subdivision);

    // RIB formatting helpers
    MString formatColor(const MColor& color) const;
    MString formatVector(const MVector& vector) const;
    MString formatPoint(const MPoint& point) const;
    MString formatMatrix(const MMatrix& matrix) const;
    MString escapeString(const MString& str) const;

    // Utility methods
    bool isLiquidMaterial(const MObject& material) const;
    MString getMaterialName(const MObject& material) const;
    MStatus getConnectedShaders(const MObject& shape, std::vector<MObject>& shaders);
};

} // namespace LiquidMaya
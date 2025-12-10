// RIBExporter.cpp
// Implementation of RIB export functionality

#include "RIBExporter.h"
#include <maya/MGlobal.h>
#include <maya/MFileIO.h>
#include <maya/MFnDagNode.h>
#include <maya/MFnCamera.h>
#include <maya/MFnLight.h>
#include <maya/MFnMesh.h>
#include <maya/MFnNurbsSurface.h>
#include <maya/MItDag.h>
#include <maya/MItGeometry.h>
#include <maya/MItMeshPolygon.h>
#include <maya/MIntArray.h>
#include <maya/MFloatArray.h>
#include <maya/MPlugArray.h>
#include <maya/MPlug.h>
#include <maya/MSelectionList.h>
#include <maya/MItDependencyGraph.h>
#include <maya/MFnDependencyNode.h>
#include <maya/MStringArray.h>

#include <sstream>

namespace LiquidMaya {

RIBExporter::RIBExporter()
    : m_file(nullptr)
    , m_hasErrors(false)
    , m_isInitialized(false) {
}

RIBExporter::~RIBExporter() {
    if (m_isInitialized) {
        closeFile();
    }
}

MStatus RIBExporter::initialize(const MString& filePath, const RIBExportOptions& options) {
    if (m_isInitialized) {
        setError("RIBExporter already initialized");
        return MStatus::kFailure;
    }

    m_filePath = filePath;
    m_options = options;
    m_hasErrors = false;

    // Validate file path
    MString dirPath = filePath.substring(0, filePath.rindex('/'));
    if (dirPath.length() > 0 && !MFileIO::exists(dirPath)) {
        MGlobal::displayWarning("Directory does not exist: " + dirPath);
    }

    MStatus status = openFile();
    if (status) {
        m_isInitialized = true;
    }

    return status;
}

MStatus RIBExporter::openFile() {
    m_file = fopen(m_filePath.asChar(), "w");
    if (!m_file) {
        setError("Failed to open RIB file: " + m_filePath);
        return MStatus::kFailure;
    }
    return MStatus::kSuccess;
}

MStatus RIBExporter::closeFile() {
    if (m_file) {
        fclose(m_file);
        m_file = nullptr;
    }
    m_isInitialized = false;
    return MStatus::kSuccess;
}

void RIBExporter::setError(const MString& error) {
    m_lastError = error;
    m_hasErrors = true;
    MGlobal::displayError(error);
}

MStatus RIBExporter::exportScene(const MObject& sceneRoot) {
    if (!m_isInitialized) {
        setError("RIBExporter not initialized");
        return MStatus::kFailure;
    }

    MStatus status;

    // Collect scene elements
    MItDag dagIt(sceneRoot.isNull() ? MObject::kNullObj : sceneRoot);

    for (; !dagIt.isDone(); dagIt.next()) {
        MObject current = dagIt.currentItem();

        if (current.hasFn(MFn::kCamera)) {
            m_cameras.push_back(current);
        } else if (current.hasFn(MFn::kLight)) {
            m_lights.push_back(current);
        } else if (current.hasFn(MFn::kMesh) ||
                   current.hasFn(MFn::kNurbsSurface)) {
            m_geometry.push_back(current);
        }
    }

    // Export RIB structure
    status = exportHeader();
    if (!status) return status;

    // Export camera (use first camera found)
    if (!m_cameras.empty()) {
        status = exportCamera(m_cameras[0]);
        if (!status) return status;
    }

    status = beginFrame(1);
    if (!status) return status;

    // Export lights
    status = exportLights();
    if (!status) return status;

    // Export geometry
    status = exportGeometry();
    if (!status) return status;

    // Export shaders
    status = exportShaders();
    if (!status) return status;

    status = exportDisplay();
    if (!status) return status;

    status = beginWorld();
    if (!status) return status;

    // Export geometry with transforms
    for (const auto& geom : m_geometry) {
        status = exportTransform(geom);
        if (!status) return status;
        status = exportShape(geom);
        if (!status) return status;
    }

    status = endWorld();
    if (!status) return status;

    status = endFrame();
    if (!status) return status;

    return MStatus::kSuccess;
}

MStatus RIBExporter::exportHeader() {
    if (m_options.binaryFormat) {
        writeLine("##RenderMan RIB-Structure 1.1");
    } else {
        writeLine("##RenderMan RIB-Structure 1.0");
    }

    writeComment("Exported by LiquidMaya");
    writeComment("Date: " + MGlobal::executeCommandString("date -u"));

    return MStatus::kSuccess;
}

MStatus RIBExporter::exportCamera(const MObject& camera) {
    MFnCamera camFn(camera);

    writeComment("Camera Settings");

    // Camera options
    writeLine("Clipping " + MString() + camFn.nearClippingPlane() + " " + camFn.farClippingPlane());

    // Film back
    double aspectRatio = camFn.aspectRatio();
    double filmWidth = camFn.horizontalFilmAperture() * 25.4; // Convert inches to mm
    double filmHeight = filmWidth / aspectRatio;

    writeLine("ScreenWindow " + MString() + (-filmWidth/2.0) + " " + (filmWidth/2.0) +
               " " + (-filmHeight/2.0) + " " + (filmHeight/2.0));

    return MStatus::kSuccess;
}

MStatus RIBExporter::exportLights() {
    writeComment("Lights");

    for (const auto& light : m_lights) {
        MFnLight lightFn(light);
        MString lightType = lightFn.typeName();

        if (lightType == "directionalLight") {
            writeLine("LightSource \"distantlight\" 1");
            // Add light attributes here
        } else if (lightType == "pointLight") {
            writeLine("LightSource \"pointlight\" 1");
            // Add light attributes here
        } else if (lightType == "areaLight") {
            writeLine("LightSource \"arealight\" 1");
            // Add light attributes here
        }
    }

    return MStatus::kSuccess;
}

MStatus RIBExporter::exportGeometry() {
    writeComment("Geometry will be exported with transforms");
    return MStatus::kSuccess;
}

MStatus RIBExporter::exportShaders() {
    writeComment("Shaders");

    // Declare liquid material shader
    writeLine("Declare \"color\" \"color\"");
    writeLine("Declare \"transparency\" \"float\"");
    writeLine("Declare \"refractiveIndex\" \"float\"");
    writeLine("Declare \"reflectivity\" \"float\"");
    writeLine("Declare \"surfaceTension\" \"float\"");
    writeLine("Declare \"viscosity\" \"float\"");
    writeLine("Declare \"absorption\" \"color\"");
    writeLine("Declare \"scattering\" \"color\"");

    return MStatus::kSuccess;
}

MStatus RIBExporter::exportDisplay() {
    writeLine("Display \"" + MFileIO::getFileName(m_filePath) + ".\"" +
               " \"" + m_options.outputFormat + "\" \"rgba\"");

    writeLine("Format " + MString() + 1920 + " " + 1080 + " 1");
    writeLine("Projection \"perspective\"");
    writeLine("ShadingRate " + MString() + m_options.shadingRate);
    writeLine("PixelSamples " + MString() + m_options.pixelSamples + " " + m_options.pixelSamples);

    return MStatus::kSuccess;
}

MStatus RIBExporter::beginWorld() {
    writeLine("WorldBegin");
    return MStatus::kSuccess;
}

MStatus RIBExporter::endWorld() {
    writeLine("WorldEnd");
    return MStatus::kSuccess;
}

MStatus RIBExporter::beginFrame(int frame) {
    writeLine("FrameBegin " + MString() + frame);
    return MStatus::kSuccess;
}

MStatus RIBExporter::endFrame() {
    writeLine("FrameEnd");
    return MStatus::kSuccess;
}

MStatus RIBExporter::writeLine(const MString& line) {
    if (m_file) {
        fprintf(m_file, "%s\n", line.asChar());
    }
    return MStatus::kSuccess;
}

MStatus RIBExporter::writeComment(const MString& comment) {
    if (m_options.includeComments) {
        writeLine("# " + comment);
    }
    return MStatus::kSuccess;
}

MStatus RIBExporter::writeAttribute(const MString& name, const MString& value) {
    writeLine("\"" + name + "\" " + value);
    return MStatus::kSuccess;
}

MStatus RIBExporter::writeAttribute(const MString& name, double value) {
    writeLine("\"" + name + "\" " + MString() + value);
    return MStatus::kSuccess;
}

MStatus RIBExporter::writeAttribute(const MString& name, const MColor& color) {
    writeLine("\"" + name + "\" " + formatColor(color));
    return MStatus::kSuccess;
}

MStatus RIBExporter::writeAttribute(const MString& name, const MVector& vector) {
    writeLine("\"" + name + "\" " + formatVector(vector));
    return MStatus::kSuccess;
}

MStatus RIBExporter::writeAttribute(const MString& name, const MPoint& point) {
    writeLine("\"" + name + "\" " + formatPoint(point));
    return MStatus::kSuccess;
}

MStatus RIBExporter::writeMatrix(const MMatrix& matrix) {
    writeLine(formatMatrix(matrix));
    return MStatus::kSuccess;
}

MStatus RIBExporter::exportTransform(const MObject& transform) {
    MFnDagNode dagNode(transform);

    writeComment("Transform for: " + dagNode.name());

    // Get transformation matrix
    MMatrix matrix = dagNode.transformationMatrix();
    writeMatrix(matrix);

    return MStatus::kSuccess;
}

MStatus RIBExporter::exportShape(const MObject& shape) {
    if (shape.hasFn(MFn::kMesh)) {
        return exportMesh(shape);
    } else if (shape.hasFn(MFn::kNurbsSurface)) {
        return exportNurbs(shape);
    }

    return MStatus::kSuccess;
}

MStatus RIBExporter::exportMesh(const MObject& mesh) {
    MFnMesh meshFn(mesh);

    writeComment("Mesh: " + meshFn.name());
    writeLine("AttributeBegin");

    // Apply liquid material if assigned
    std::vector<MObject> shaders;
    MStatus status = getConnectedShaders(mesh, shaders);

    if (status && !shaders.empty()) {
        for (const auto& shader : shaders) {
            if (isLiquidMaterial(shader)) {
                writeLine("Surface \"liquidMaterial\"");
                break;
            }
        }
    }

    // Export vertices
    MFloatArray vertexArray;
    meshFn.getPoints(vertexArray);

    // Export polygon faces
    MIntArray polygonCounts;
    MIntArray polygonConnects;
    meshFn.getPolygonCounts(polygonCounts);
    meshFn.getPolygonVertices(polygonConnects);

    writeLine("PointsPolygons " + MString() + vertexArray.length()/3 +
               " " + polygonCounts.length());

    // Write vertices
    for (unsigned int i = 0; i < vertexArray.length(); i += 3) {
        writeLine("P " + MString() + vertexArray[i] + " " + vertexArray[i+1] + " " + vertexArray[i+2]);
    }

    writeLine("AttributeEnd");

    return MStatus::kSuccess;
}

MStatus RIBExporter::exportNurbs(const MObject& nurbs) {
    MFnNurbsSurface nurbsFn(nurbs);

    writeComment("NURBS: " + nurbsFn.name());
    writeLine("NuPatch " + MString() + nurbsFn.numCVsInU() + " " + nurbsFn.numCVsInV() +
               " " + nurbsFn.degreeU() + " " + nurbsFn.degreeV());

    // This is a simplified NURBS export
    // In a full implementation, we would need to export CVs and knot vectors

    return MStatus::kSuccess;
}

MString RIBExporter::formatColor(const MColor& color) const {
    return "[" + MString() + color.r + " " + color.g + " " + color.b + "]";
}

MString RIBExporter::formatVector(const MVector& vector) const {
    return "[" + MString() + vector.x + " " + vector.y + " " + vector.z + "]";
}

MString RIBExporter::formatPoint(const MPoint& point) const {
    return "[" + MString() + point.x + " " + point.y + " " + point.z + "]";
}

MString RIBExporter::formatMatrix(const MMatrix& matrix) const {
    MString result = "ConcatTransform [";
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            result += MString() + matrix(i, j);
            if (i < 3 || j < 3) result += " ";
        }
    }
    result += "]";
    return result;
}

bool RIBExporter::isLiquidMaterial(const MObject& material) const {
    MFnDependencyNode depNode(material);
    MString typeName = depNode.typeName();
    return (typeName == "liquidMaterial");
}

MStatus RIBExporter::getConnectedShaders(const MObject& shape, std::vector<MObject>& shaders) {
    MStatus status;
    MSelectionList selection;
    selection.add(shape);

    MItDependencyGraph dgIt(selection.item(0), MItDependencyGraph::kUpstream);

    for (; !dgIt.isDone(); dgIt.next()) {
        MObject currentItem = dgIt.currentItem();
        if (currentItem.hasFn(MFn::kShadingEngine)) {
            shaders.push_back(currentItem);
        }
    }

    return MStatus::kSuccess;
}

} // namespace LiquidMaya
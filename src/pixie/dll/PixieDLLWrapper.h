// PixieDLLWrapper.h
// Wrapper for Pixie Renderer DLL integration

#pragma once

#include <maya/MStatus.h>
#include <maya/MString.h>
#include <maya/MPoint.h>
#include <maya/MVector.h>
#include <maya/MColor.h>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace LiquidMaya {

// Forward declarations
class RenderOptions;

class PixieDLLWrapper {
public:
    // Singleton access
    static PixieDLLWrapper& instance();

    // Initialize and cleanup
    MStatus initialize();
    MStatus cleanup();

    // Check if Pixie is available
    bool isAvailable() const { return m_isLoaded; }

    // Version information
    MString getVersion() const;

    // Render functions
    MStatus renderRIB(const MString& ribFile, const MString& outputFile);
    MStatus renderScene(const MString& sceneData, const RenderOptions& options);

    // RIB export functions
    MStatus exportToRIB(const MString& ribFile, const MString& sceneDescription);
    MStatus beginRIB(const MString& ribFile);
    MStatus endRIB();

    // Shader management
    MStatus compileShader(const MString& shaderFile);
    MString getShaderError() const;

    // Process management
    MStatus startRenderer();
    MStatus stopRenderer();
    bool isRendererRunning() const;

    // Error handling
    MString getLastError() const;
    void clearError();

private:
    PixieDLLWrapper() = default;
    ~PixieDLLWrapper() = default;
    PixieDLLWrapper(const PixieDLLWrapper&) = delete;
    PixieDLLWrapper& operator=(const PixieDLLWrapper&) = delete;

    // DLL loading
    MStatus loadDLL();
    MStatus unloadDLL();

    // Function pointers for Pixie API
#ifdef _WIN32
    HMODULE m_dllHandle;
#else
    void* m_dllHandle;
#endif

    // Pixie API function pointers
    typedef int (*PixieRenderFunc)(const char*, const char*);
    typedef int (*PixieVersionFunc)();
    typedef void (*PixieSetOptionFunc)(const char*, const char*);
    typedef void (*PixieGetErrorFunc)(char*, int);

    PixieRenderFunc m_renderRIB;
    PixieVersionFunc m_getVersion;
    PixieSetOptionFunc m_setOption;
    PixieGetErrorFunc m_getError;

    // State
    bool m_isLoaded;
    std::string m_lastError;
    std::string m_dllPath;

    // Helper methods
    void setError(const std::string& error);
    MString findPixieDLL() const;
};

} // namespace LiquidMaya
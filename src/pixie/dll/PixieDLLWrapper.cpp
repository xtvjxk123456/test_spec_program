// PixieDLLWrapper.cpp
// Implementation of Pixie Renderer DLL wrapper

#include "PixieDLLWrapper.h"
#include <maya/MGlobal.h>
#include <maya/MFileIO.h>
#include <sstream>

#ifdef _WIN32
#include <filesystem>
namespace fs = std::filesystem;
#else
#include <dirent.h>
#include <sys/stat.h>
#endif

namespace LiquidMaya {

PixieDLLWrapper& PixieDLLWrapper::instance() {
    static PixieDLLWrapper wrapper;
    return wrapper;
}

MStatus PixieDLLWrapper::initialize() {
    if (m_isLoaded) {
        return MStatus::kSuccess;
    }

    clearError();

    // Find and load the DLL
    MStatus status = loadDLL();
    if (!status) {
        MGlobal::displayWarning("Pixie DLL not found. RIB export will work but rendering will be disabled.");
        return MStatus::kNotFound;
    }

    // Get function pointers
    m_renderRIB = reinterpret_cast<PixieRenderFunc>(
        #ifdef _WIN32
        GetProcAddress(m_dllHandle, "RenderRIB")
        #else
        dlsym(m_dllHandle, "RenderRIB")
        #endif
    );

    m_getVersion = reinterpret_cast<PixieVersionFunc>(
        #ifdef _WIN32
        GetProcAddress(m_dllHandle, "GetVersion")
        #else
        dlsym(m_dllHandle, "GetVersion")
        #endif
    );

    m_setOption = reinterpret_cast<PixieSetOptionFunc>(
        #ifdef _WIN32
        GetProcAddress(m_dllHandle, "SetOption")
        #else
        dlsym(m_dllHandle, "SetOption")
        #endif
    );

    m_getError = reinterpret_cast<PixieGetErrorFunc>(
        #ifdef _WIN32
        GetProcAddress(m_dllHandle, "GetError")
        #else
        dlsym(m_dllHandle, "GetError")
        #endif
    );

    // Verify required functions
    if (!m_renderRIB || !m_getVersion) {
        setError("Required Pixie functions not found in DLL");
        cleanup();
        return MStatus::kFailure;
    }

    m_isLoaded = true;
    return MStatus::kSuccess;
}

MStatus PixieDLLWrapper::cleanup() {
    if (!m_isLoaded) {
        return MStatus::kSuccess;
    }

    unloadDLL();

    // Reset function pointers
    m_renderRIB = nullptr;
    m_getVersion = nullptr;
    m_setOption = nullptr;
    m_getError = nullptr;

    m_isLoaded = false;
    return MStatus::kSuccess;
}

MStatus PixieDLLWrapper::loadDLL() {
    MString dllPath = findPixieDLL();
    if (dllPath.length() == 0) {
        setError("Pixie DLL not found");
        return MStatus::kNotFound;
    }

#ifdef _WIN32
    m_dllHandle = LoadLibrary(dllPath.asChar());
    if (!m_dllHandle) {
        DWORD error = GetLastError();
        std::ostringstream oss;
        oss << "Failed to load Pixie DLL. Error code: " << error;
        setError(oss.str());
        return MStatus::kFailure;
    }
#else
    m_dllHandle = dlopen(dllPath.asChar(), RTLD_LAZY);
    if (!m_dllHandle) {
        setError(dlerror());
        return MStatus::kFailure;
    }
#endif

    m_dllPath = dllPath.asChar();
    return MStatus::kSuccess;
}

MStatus PixieDLLWrapper::unloadDLL() {
    if (!m_dllHandle) {
        return MStatus::kSuccess;
    }

#ifdef _WIN32
    FreeLibrary(m_dllHandle);
    m_dllHandle = nullptr;
#else
    dlclose(m_dllHandle);
    m_dllHandle = nullptr;
#endif

    return MStatus::kSuccess;
}

MString PixieDLLWrapper::findPixieDLL() const {
    // Check environment variable first
    const char* pixieRoot = getenv("PIXIE_ROOT");
    if (pixieRoot) {
        MString path;
        #ifdef _WIN32
        path = MString(pixieRoot) + "\\bin\\pixie.dll";
        if (MFileIO::exists(path)) {
            return path;
        }
        path = MString(pixieRoot) + "\\bin\\pixie.exe";
        #else
        path = MString(pixieRoot) + "/lib/libpixie.so";
        if (MFileIO::exists(path)) {
            return path;
        }
        path = MString(pixieRoot) + "/bin/pixie";
        #endif
    }

    // Check third_party directory
    MString basePath = MFileIO::getCurrentWorkingDirectory() + "/third_party/pixie";

    #ifdef _WIN32
    MString path = basePath + "/bin/pixie.dll";
    if (MFileIO::exists(path)) {
        return path;
    }
    // Also check for .exe fallback
    path = basePath + "/bin/pixie.exe";
    if (MFileIO::exists(path)) {
        return path;
    }
    #else
    MString path = basePath + "/lib/libpixie.so";
    if (MFileIO::exists(path)) {
        return path;
    }
    path = basePath + "/bin/pixie";
    if (MFileIO::exists(path)) {
        return path;
    }
    #endif

    // Check system paths
    #ifdef _WIN32
    const char* systemPaths[] = {
        "C:/Program Files/Pixie/bin/pixie.dll",
        "C:/Program Files (x86)/Pixie/bin/pixie.dll",
        nullptr
    };
    #else
    const char* systemPaths[] = {
        "/usr/local/lib/libpixie.so",
        "/usr/lib/libpixie.so",
        "/opt/pixie/lib/libpixie.so",
        nullptr
    };
    #endif

    for (int i = 0; systemPaths[i]; i++) {
        if (MFileIO::exists(systemPaths[i])) {
            return MString(systemPaths[i]);
        }
    }

    return MString(); // Not found
}

MString PixieDLLWrapper::getVersion() const {
    if (!m_isLoaded || !m_getVersion) {
        return MString("0.0.0");
    }

    int version = m_getVersion();

    // Convert integer version to string (e.g., 202601 -> 2.2.6)
    std::ostringstream oss;
    int major = version / 10000;
    int minor = (version % 10000) / 100;
    int patch = version % 100;

    oss << major << "." << minor << "." << patch;
    return MString(oss.str().c_str());
}

MStatus PixieDLLWrapper::renderRIB(const MString& ribFile, const MString& outputFile) {
    if (!m_isLoaded || !m_renderRIB) {
        setError("Pixie DLL not loaded or render function not available");
        return MStatus::kFailure;
    }

    clearError();

    int result = m_renderRIB(ribFile.asChar(), outputFile.asChar());
    if (result != 0) {
        setError("RIB rendering failed");
        return MStatus::kFailure;
    }

    return MStatus::kSuccess;
}

MStatus PixieDLLWrapper::exportToRIB(const MString& ribFile, const MString& sceneDescription) {
    // This is a simplified implementation
    // In a real scenario, this would use Maya's RIB export capabilities
    // or call into Pixie's export functions

    FILE* file = fopen(ribFile.asChar(), "w");
    if (!file) {
        setError("Failed to create RIB file");
        return MStatus::kFailure;
    }

    fprintf(file, "##RenderMan RIB-Structure 1.0\n");
    fprintf(file, "%s\n", sceneDescription.asChar());

    fclose(file);
    return MStatus::kSuccess;
}

MStatus PixieDLLWrapper::beginRIB(const MString& ribFile) {
    // Implementation for starting RIB export
    // This would open the file and write the header
    return MStatus::kSuccess;
}

MStatus PixieDLLWrapper::endRIB() {
    // Implementation for finishing RIB export
    // This would close the file and write the footer
    return MStatus::kSuccess;
}

MStatus PixieDLLWrapper::compileShader(const MString& shaderFile) {
    // Check if shader compiler is available
    // This would typically call shaderdl or similar tool

    if (!m_isLoaded) {
        setError("Pixie DLL not loaded");
        return MStatus::kFailure;
    }

    // In a real implementation, this would invoke the shader compiler
    // For now, just check if file exists
    if (!MFileIO::exists(shaderFile)) {
        setError("Shader file not found: " + shaderFile);
        return MStatus::kNotFound;
    }

    return MStatus::kSuccess;
}

MString PixieDLLWrapper::getShaderError() const {
    return getLastError();
}

MStatus PixieDLLWrapper::startRenderer() {
    // Implementation for starting the renderer process
    if (!m_isLoaded) {
        return MStatus::kFailure;
    }
    return MStatus::kSuccess;
}

MStatus PixieDLLWrapper::stopRenderer() {
    // Implementation for stopping the renderer process
    if (!m_isLoaded) {
        return MStatus::kFailure;
    }
    return MStatus::kSuccess;
}

bool PixieDLLWrapper::isRendererRunning() const {
    // Implementation for checking renderer status
    return m_isLoaded;
}

MString PixieDLLWrapper::getLastError() const {
    return MString(m_lastError.c_str());
}

void PixieDLLWrapper::clearError() {
    m_lastError.clear();
}

void PixieDLLWrapper::setError(const std::string& error) {
    m_lastError = error;
    MGlobal::displayError(error.c_str());
}

} // namespace LiquidMaya
// VersionChecker.h
// Maya version detection and compatibility checking

#pragma once

#include <maya/MStatus.h>
#include <maya/MString.h>
#include <maya/MGlobal.h>
#include <vector>

namespace LiquidMaya {

// Maya version information
struct MayaVersion {
    int major;
    int minor;
    int patch;
    MString versionString;
    MString apiVersion;
    bool isCompatible;

    MayaVersion() : major(0), minor(0), patch(0), isCompatible(false) {}

    MayaVersion(int maj, int min, int pat, const MString& verStr, const MString& apiVer)
        : major(maj), minor(min), patch(pat), versionString(verStr), apiVersion(apiVer)
    {
        // Check compatibility with supported versions (2022-2024)
        isCompatible = (maj >= 2022 && maj <= 2024);
    }

    int toInt() const {
        return major * 10000 + minor * 100 + patch;
    }

    bool operator==(const MayaVersion& other) const {
        return major == other.major && minor == other.minor && patch == other.patch;
    }

    bool operator<(const MayaVersion& other) const {
        return toInt() < other.toInt();
    }
};

// Version checker class
class VersionChecker {
public:
    // Singleton access
    static VersionChecker& instance();

    // Initialize version checker
    MStatus initialize();

    // Get current Maya version
    const MayaVersion& getCurrentVersion() const { return m_currentVersion; }

    // Check compatibility
    bool isCompatible() const { return m_currentVersion.isCompatible; }
    MString getCompatibilityMessage() const;

    // Supported versions
    const std::vector<MayaVersion>& getSupportedVersions() const { return m_supportedVersions; }
    bool isVersionSupported(int major) const;

    // Feature availability checks
    bool supportsFeature(const MString& feature) const;
    bool hasPython3Support() const;
    bool hasViewport2Support() const;
    bool hasMatrixAttributeSupport() const;

    // API compatibility
    bool isAPICompatible(const MString& apiLevel) const;
    MString getMinimumAPIVersion() const;
    MString getMaximumAPIVersion() const;

    // Version comparison utilities
    static int compareVersions(const MayaVersion& v1, const MayaVersion& v2);
    static MString formatVersion(const MayaVersion& version);

private:
    VersionChecker() = default;
    ~VersionChecker() = default;
    VersionChecker(const VersionChecker&) = delete;
    VersionChecker& operator=(const VersionChecker&) = delete;

    // Internal methods
    MStatus detectMayaVersion();
    MStatus loadSupportedVersions();
    void initializeFeatureMap();

    // Data members
    MayaVersion m_currentVersion;
    std::vector<MayaVersion> m_supportedVersions;
    std::map<MString, MayaVersion> m_featureMinVersions;
    std::map<MString, bool> m_featureAvailability;
};

// Version compatibility macros
#define MAYA_VERSION_CHECK(major, minor, op) \
    (LiquidMaya::VersionChecker::instance().getCurrentVersion().major op major || \
     (LiquidMaya::VersionChecker::instance().getCurrentVersion().major == major && \
      LiquidMaya::VersionChecker::instance().getCurrentVersion().minor op minor))

#define MAYA_VERSION_AT_LEAST(major, minor) \
    MAYA_VERSION_CHECK(major, minor, >=)

#define MAYA_VERSION_EXACT(major, minor) \
    (LiquidMaya::VersionChecker::instance().getCurrentVersion().major == major && \
     LiquidMaya::VersionChecker::instance().getCurrentVersion().minor == minor)

#define REQUIRE_MAYA_VERSION(major, minor) \
    if (!MAYA_VERSION_AT_LEAST(major, minor)) { \
        MString msg = "This feature requires Maya "; \
        msg += major; \
        msg += "."; \
        msg += minor; \
        msg += " or higher. Current version: "; \
        msg += LiquidMaya::VersionChecker::formatVersion(LiquidMaya::VersionChecker::instance().getCurrentVersion()); \
        return MStatus::kNotImplemented; \
    }

} // namespace LiquidMaya
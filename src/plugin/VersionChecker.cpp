// VersionChecker.cpp
// Implementation of Maya version detection and compatibility checking

#include "VersionChecker.h"
#include <maya/MGlobal.h>
#include <maya/MStreamUtils.h>
#include <sstream>
#include <iomanip>

namespace LiquidMaya {

// Static instance
VersionChecker& VersionChecker::instance() {
    static VersionChecker instance;
    return instance;
}

// Initialize version checker
MStatus VersionChecker::initialize() {
    MStatus status = MStatus::kSuccess;

    // Detect current Maya version
    status = detectMayaVersion();
    if (status != MStatus::kSuccess) {
        MGlobal::displayError("Failed to detect Maya version");
        return status;
    }

    // Load supported versions
    status = loadSupportedVersions();
    if (status != MStatus::kSuccess) {
        MGlobal::displayWarning("Failed to load supported versions list");
    }

    // Initialize feature map
    initializeFeatureMap();

    // Log version information
    MString msg = "Maya version detected: ";
    msg += formatVersion(m_currentVersion);
    if (m_currentVersion.isCompatible) {
        msg += " (Compatible)";
    } else {
        msg += " (INCOMPATIBLE)";
    }
    MGlobal::displayInfo(msg);

    return status;
}

// Get compatibility message
MString VersionChecker::getCompatibilityMessage() const {
    MString msg;

    if (m_currentVersion.isCompatible) {
        msg = "Maya ";
        msg += m_currentVersion.major;
        msg += " is supported by Liquid Maya plugin.";
    } else {
        msg = "WARNING: Maya ";
        msg += m_currentVersion.major;
        msg += " is not officially supported. ";
        msg += "Supported versions: 2022, 2023, 2024. ";
        msg += "The plugin may not function correctly.";
    }

    return msg;
}

// Check if specific version is supported
bool VersionChecker::isVersionSupported(int major) const {
    for (const auto& version : m_supportedVersions) {
        if (version.major == major) {
            return true;
        }
    }
    return false;
}

// Check if feature is available
bool VersionChecker::supportsFeature(const MString& feature) const {
    auto it = m_featureAvailability.find(feature);
    if (it != m_featureAvailability.end()) {
        return it->second;
    }

    // Check feature minimum version
    auto minVerIt = m_featureMinVersions.find(feature);
    if (minVerIt != m_featureMinVersions.end()) {
        return compareVersions(m_currentVersion, minVerIt->second) >= 0;
    }

    return false;
}

// Check Python 3 support
bool VersionChecker::hasPython3Support() const {
    return m_currentVersion.major >= 2022;
}

// Check Viewport 2.0 support
bool VersionChecker::hasViewport2Support() const {
    return m_currentVersion.major >= 2016;
}

// Check matrix attribute support
bool VersionChecker::hasMatrixAttributeSupport() const {
    return m_currentVersion.major >= 2018;
}

// Check API compatibility
bool VersionChecker::isAPICompatible(const MString& apiLevel) const {
    // Simple check for now - can be expanded
    if (apiLevel == "2018" || apiLevel == "2019" || apiLevel == "2020" ||
        apiLevel == "2021" || apiLevel == "2022" || apiLevel == "2023" || apiLevel == "2024") {
        return m_currentVersion.major >= 2018;
    }
    return false;
}

// Get minimum API version
MString VersionChecker::getMinimumAPIVersion() const {
    return "2022";
}

// Get maximum API version
MString VersionChecker::getMaximumAPIVersion() const {
    return "2024";
}

// Compare two versions
int VersionChecker::compareVersions(const MayaVersion& v1, const MayaVersion& v2) {
    if (v1.major != v2.major) {
        return v1.major - v2.major;
    }
    if (v1.minor != v2.minor) {
        return v1.minor - v2.minor;
    }
    return v1.patch - v2.patch;
}

// Format version as string
MString VersionChecker::formatVersion(const MayaVersion& version) {
    MString result;
    result += version.major;
    result += ".";
    result += version.minor;

    if (version.patch > 0) {
        result += ".";
        result += version.patch;
    }

    return result;
}

// Detect current Maya version
MStatus VersionChecker::detectMayaVersion() {
    MStatus status;

    // Get Maya version using MGlobal
    MString versionCmd = "mayaVersion = cmds.about(version=True)\n"
                        "import sys\n"
                        "print(mayaVersion)";

    MString result;
    status = MGlobal::executePythonCommand(versionCmd, result);

    if (status != MStatus::kSuccess) {
        // Fallback: use application version
        int major = MGlobal::apiVersion() / 10000;
        int minor = (MGlobal::apiVersion() % 10000) / 100;
        int patch = MGlobal::apiVersion() % 100;

        m_currentVersion = MayaVersion(major, minor, patch,
                                     MString() + major + "." + minor,
                                     MString() + MGlobal::apiVersion());
        return MStatus::kSuccess;
    }

    // Parse version string (e.g., "2024", "2023.2", "2022.3.1")
    std::istringstream iss(result.asChar());
    std::string token;

    // Parse major version
    if (std::getline(iss, token, '.')) {
        m_currentVersion.major = std::stoi(token);
    }

    // Parse minor version
    if (std::getline(iss, token, '.')) {
        m_currentVersion.minor = std::stoi(token);
    } else {
        m_currentVersion.minor = 0;
    }

    // Parse patch version
    if (std::getline(iss, token, '.')) {
        m_currentVersion.patch = std::stoi(token);
    } else {
        m_currentVersion.patch = 0;
    }

    m_currentVersion.versionString = result;
    m_currentVersion.apiVersion = MString() + MGlobal::apiVersion();
    m_currentVersion.isCompatible = (m_currentVersion.major >= 2022 && m_currentVersion.major <= 2024);

    return MStatus::kSuccess;
}

// Load supported versions
MStatus VersionChecker::loadSupportedVersions() {
    m_supportedVersions.clear();

    // Add supported versions
    m_supportedVersions.push_back(MayaVersion(2024, 0, 0, "2024", "202400"));
    m_supportedVersions.push_back(MayaVersion(2023, 0, 0, "2023", "202300"));
    m_supportedVersions.push_back(MayaVersion(2022, 0, 0, "2022", "202200"));

    return MStatus::kSuccess;
}

// Initialize feature map
void VersionChecker::initializeFeatureMap() {
    m_featureMinVersions.clear();
    m_featureAvailability.clear();

    // Define minimum versions for features
    m_featureMinVersions["Python3"] = MayaVersion(2022, 0, 0, "2022", "202200");
    m_featureMinVersions["Viewport2"] = MayaVersion(2016, 0, 0, "2016", "201600");
    m_featureMinVersions["MatrixAttributes"] = MayaVersion(2018, 0, 0, "2018", "201800");
    m_featureMinVersions["ParallelEvaluation"] = MayaVersion(2016, 0, 0, "2016", "201600");
    m_featureMinVersions["GPUOverride"] = MayaVersion(2017, 0, 0, "2017", "201700");

    // Update current feature availability
    for (const auto& feature : m_featureMinVersions) {
        bool available = compareVersions(m_currentVersion, feature.second) >= 0;
        m_featureAvailability[feature.first] = available;
    }
}

} // namespace LiquidMaya
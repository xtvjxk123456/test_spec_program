// ResourceManager.cpp
// Implementation of resource management system

#include "ResourceManager.h"
#include <maya/MGlobal.h>
#include <algorithm>
#include <sstream>

namespace LiquidMaya {

ResourceManager& ResourceManager::instance() {
    static ResourceManager manager;
    return manager;
}

MStatus ResourceManager::registerResource(const MString& name,
                                          std::shared_ptr<IResource> resource,
                                          ResourceType type) {
    if (!resource) {
        MGlobal::displayError("Attempting to register null resource: " + name);
        return MStatus::kInvalidParameter;
    }

    std::lock_guard<std::mutex> lock(m_mutex);

    // Check if resource already exists
    if (m_resources.find(name) != m_resources.end()) {
        MGlobal::displayWarning("Resource already registered, replacing: " + name);
    }

    // Register resource
    m_resources[name] = resource;

    // Update memory usage
    updateMemoryUsage();

    return MStatus::kSuccess;
}

std::shared_ptr<IResource> ResourceManager::getResource(const MString& name) {
    std::lock_guard<std::mutex> lock(m_mutex);

    auto it = m_resources.find(name);
    if (it != m_resources.end()) {
        return it->second;
    }

    return nullptr;
}

MStatus ResourceManager::releaseResource(const MString& name) {
    std::lock_guard<std::mutex> lock(m_mutex);

    auto it = m_resources.find(name);
    if (it != m_resources.end()) {
        // Cleanup resource
        it->second->cleanup();

        // Remove from map
        m_resources.erase(it);

        // Update memory usage
        updateMemoryUsage();

        return MStatus::kSuccess;
    }

    return MStatus::kNotFound;
}

void ResourceManager::releaseAllResources() {
    std::lock_guard<std::mutex> lock(m_mutex);

    // Cleanup all resources
    for (auto& pair : m_resources) {
        pair.second->cleanup();
    }

    // Clear all maps
    m_resources.clear();
    m_memoryByType.clear();

    // Reset memory usage
    m_totalMemoryUsage = 0;

    logMemoryUsage();
}

size_t ResourceManager::getTotalMemoryUsage() const {
    return m_totalMemoryUsage.load();
}

size_t ResourceManager::getMemoryUsageByType(ResourceType type) const {
    std::lock_guard<std::mutex> lock(m_mutex);

    auto it = m_memoryByType.find(type);
    if (it != m_memoryByType.end()) {
        return it->second;
    }

    return 0;
}

int ResourceManager::getResourceCount() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return static_cast<int>(m_resources.size());
}

MStatus ResourceManager::setMemoryLimit(size_t limitBytes) {
    size_t currentUsage = getTotalMemoryUsage();
    if (currentUsage > limitBytes) {
        MGlobal::displayWarning("Current memory usage exceeds new limit. Consider cleaning up resources.");
    }

    m_memoryLimit = limitBytes;
    return MStatus::kSuccess;
}

bool ResourceManager::isNearMemoryLimit(float threshold) const {
    size_t limit = m_memoryLimit.load();
    size_t usage = m_totalMemoryUsage.load();

    return (static_cast<float>(usage) / static_cast<float>(limit)) > threshold;
}

void ResourceManager::cleanupInvalidResources() {
    std::lock_guard<std::mutex> lock(m_mutex);

    auto it = m_resources.begin();
    while (it != m_resources.end()) {
        if (!it->second->isValid()) {
            MGlobal::displayInfo("Cleaning up invalid resource: " + it->first);
            it->second->cleanup();
            it = m_resources.erase(it);
        } else {
            ++it;
        }
    }

    updateMemoryUsage();
}

void ResourceManager::cleanupUnusedResources() {
    // This is a simplified implementation
    // In practice, you'd track resource usage patterns
    cleanupInvalidResources();
}

void ResourceManager::updateMemoryUsage() {
    size_t total = 0;
    std::map<ResourceType, size_t> typeUsage;

    // Calculate memory usage for all resources
    for (const auto& pair : m_resources) {
        if (pair.second && pair.second->isValid()) {
            size_t usage = pair.second->getMemoryUsage();
            total += usage;

            ResourceType type = pair.second->getType();
            typeUsage[type] += usage;
        }
    }

    // Update atomics
    m_totalMemoryUsage = total;

    // Update type breakdown
    m_memoryByType.clear();
    for (const auto& pair : typeUsage) {
        m_memoryByType[pair.first] = pair.second;
    }

    // Log memory usage if near limit
    if (isNearMemoryLimit(0.8f)) {
        MGlobal::displayWarning("Memory usage approaching limit: " +
                                static_cast<int>(total / (1024 * 1024)) + "MB / " +
                                static_cast<int>(m_memoryLimit / (1024 * 1024)) + "MB");
    }
}

void ResourceManager::logMemoryUsage() {
    std::ostringstream oss;
    oss << "Resource Manager Memory Usage Report:\n";
    oss << "Total Usage: " << (getTotalMemoryUsage() / (1024 * 1024)) << " MB\n";
    oss << "Resource Count: " << getResourceCount() << "\n";

    // Usage by type
    for (const auto& pair : m_memoryByType) {
        const char* typeName = "Unknown";
        switch (pair.first) {
            case ResourceType::Texture: typeName = "Textures"; break;
            case ResourceType::Shader:  typeName = "Shaders"; break;
            case ResourceType::Geometry: typeName = "Geometry"; break;
            case ResourceType::Buffer:   typeName = "Buffers"; break;
            case ResourceType::File:     typeName = "Files"; break;
            case ResourceType::Custom:   typeName = "Custom"; break;
        }
        oss << typeName << ": " << (pair.second / (1024 * 1024)) << " MB\n";
    }

    MGlobal::displayInfo(oss.str().c_str());
}

} // namespace LiquidMaya
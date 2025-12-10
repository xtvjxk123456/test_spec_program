// ResourceManager.h
// Centralized resource management for safe memory handling

#pragma once

#include <maya/MStatus.h>
#include <maya/MString.h>
#include <memory>
#include <unordered_map>
#include <mutex>
#include <atomic>

namespace LiquidMaya {

// Resource types
enum class ResourceType {
    Texture,
    Shader,
    Geometry,
    Buffer,
    File,
    Custom
};

// Base resource interface
class IResource {
public:
    virtual ~IResource() = default;
    virtual MStatus initialize() = 0;
    virtual void cleanup() = 0;
    virtual size_t getMemoryUsage() const = 0;
    virtual ResourceType getType() const = 0;
    virtual MString getName() const = 0;
    virtual bool isValid() const = 0;
};

// Resource manager class
class ResourceManager {
public:
    // Singleton access
    static ResourceManager& instance();

    // Resource registration and management
    MStatus registerResource(const MString& name,
                             std::shared_ptr<IResource> resource,
                             ResourceType type);

    std::shared_ptr<IResource> getResource(const MString& name);
    MStatus releaseResource(const MString& name);
    void releaseAllResources();

    // Resource tracking
    size_t getTotalMemoryUsage() const;
    size_t getMemoryUsageByType(ResourceType type) const;
    int getResourceCount() const;

    // Memory limits and monitoring
    MStatus setMemoryLimit(size_t limitBytes);
    size_t getMemoryLimit() const { return m_memoryLimit; }
    bool isNearMemoryLimit(float threshold = 0.9f) const;

    // Cleanup utilities
    void cleanupInvalidResources();
    void cleanupUnusedResources();

    // Smart pointer factory
    template<typename T>
    std::shared_ptr<T> createResource(const MString& name);

private:
    ResourceManager() : m_memoryLimit(1024 * 1024 * 1024), m_totalMemoryUsage(0) {}
    ~ResourceManager() = default;
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;

    // Internal tracking
    void updateMemoryUsage();
    void logMemoryUsage();

    // Resource storage
    std::unordered_map<MString, std::shared_ptr<IResource>> m_resources;
    std::unordered_map<ResourceType, size_t> m_memoryByType;

    // Thread safety
    mutable std::mutex m_mutex;

    // Memory tracking
    std::atomic<size_t> m_memoryLimit;
    std::atomic<size_t> m_totalMemoryUsage;
};

// Resource holder - RAII wrapper
template<typename T>
class ResourceHandle {
public:
    ResourceHandle(const MString& name)
        : m_name(name), m_resource(nullptr) {
        m_resource = std::dynamic_pointer_cast<T>(
            ResourceManager::instance().getResource(name));
    }

    ~ResourceHandle() {
        if (m_resource && m_resource.use_count() == 1) {
            ResourceManager::instance().releaseResource(m_name);
        }
    }

    T* get() const { return m_resource.get(); }
    T* operator->() const { return m_resource.get(); }
    T& operator*() const { return *m_resource; }

    bool isValid() const { return m_resource && m_resource->isValid(); }
    void reset() { m_resource.reset(); }

private:
    MString m_name;
    std::shared_ptr<T> m_resource;
};

// Resource factory templates
template<typename T>
std::shared_ptr<T> ResourceManager::createResource(const MString& name) {
    auto resource = std::make_shared<T>();

    MStatus status = resource->initialize();
    if (!status) {
        return nullptr;
    }

    // Determine resource type
    ResourceType type = ResourceType::Custom;
    // Add type detection logic here based on T's base class

    status = registerResource(name, resource, type);
    if (!status) {
        return nullptr;
    }

    return resource;
}

// Convenience macros for resource management
#define CREATE_RESOURCE(type, name) \
    ResourceManager::instance().createResource<type>(name)

#define GET_RESOURCE(name) \
    ResourceManager::instance().getResource(name)

#define RELEASE_RESOURCE(name) \
    ResourceManager::instance().releaseResource(name)

} // namespace LiquidMaya
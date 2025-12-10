// PluginRegistry.h
// Registry system for managing plugin components

#pragma once

#include <maya/MStatus.h>
#include <maya/MString.h>
#include <maya/MObject.h>
#include <maya/MTypeId.h>
#include <vector>
#include <map>

// Forward declarations
class MPxNode;
class MPxCommand;

namespace LiquidMaya {

// Component registry entry
struct ComponentEntry {
    MString name;
    MTypeId id;
    MString classify;
    MString vendor;
    MString version;
    MString notes;

    ComponentEntry() : id(0) {}
    ComponentEntry(const MString& n, MTypeId i, const MString& c,
                   const MString& v, const MString& ver, const MString& nt)
        : name(n), id(i), classify(c), vendor(v), version(ver), notes(nt) {}
};

// Plugin registry class
class PluginRegistry {
public:
    // Singleton access
    static PluginRegistry& instance();

    // Registration functions
    MStatus registerCommand(const MString& commandName,
                           MPxCommand* (*creator)(),
                           MSyntax (*syntaxCreator)(),
                           bool isUndoable = false);

    MStatus registerNode(const MString& nodeName,
                        MTypeId typeId,
                        MPxNode* (*creator)(),
                        MStatus (*initialize)(),
                        MPxNode::Type type = MPxNode::kDependNode,
                        const MString& classify = "",
                        const MString& notes = "");

    // Unregistration functions
    MStatus deregisterCommand(const MString& commandName);
    MStatus deregisterNode(MTypeId typeId);

    // Query functions
    bool isCommandRegistered(const MString& commandName) const;
    bool isNodeRegistered(MTypeId typeId) const;

    // Get registered components
    const std::vector<ComponentEntry>& getRegisteredNodes() const;
    const std::vector<ComponentEntry>& getRegisteredCommands() const;

    // Initialize all components
    MStatus initializeAll(MObject obj);

    // Cleanup all components
    MStatus cleanupAll(MObject obj);

private:
    PluginRegistry() = default;
    ~PluginRegistry() = default;
    PluginRegistry(const PluginRegistry&) = delete;
    PluginRegistry& operator=(const PluginRegistry&) = delete;

    struct CommandInfo {
        MPxCommand* (*creator)();
        MSyntax (*syntaxCreator)();
        bool isUndoable;
    };

    struct NodeInfo {
        MPxNode* (*creator)();
        MStatus (*initialize)();
        MPxNode::Type type;
        MString classify;
        MString notes;
    };

    std::map<MString, CommandInfo> m_commands;
    std::map<MTypeId, NodeInfo> m_nodes;
    std::vector<ComponentEntry> m_nodeEntries;
    std::vector<ComponentEntry> m_commandEntries;
};

} // namespace LiquidMaya
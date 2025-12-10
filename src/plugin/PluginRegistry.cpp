// PluginRegistry.cpp
// Implementation of plugin registry system

#include "PluginRegistry.h"
#include <maya/MFnPlugin.h>
#include <maya/MGlobal.h>
#include <maya/MPxCommand.h>
#include <maya/MPxNode.h>

namespace LiquidMaya {

// Singleton instance
PluginRegistry& PluginRegistry::instance() {
    static PluginRegistry registry;
    return registry;
}

MStatus PluginRegistry::registerCommand(const MString& commandName,
                                        MPxCommand* (*creator)(),
                                        MSyntax (*syntaxCreator)(),
                                        bool isUndoable) {
    if (m_commands.find(commandName) != m_commands.end()) {
        MGlobal::displayWarning("Command already registered: " + commandName);
        return MStatus::kAlreadyExists;
    }

    CommandInfo info;
    info.creator = creator;
    info.syntaxCreator = syntaxCreator;
    info.isUndoable = isUndoable;

    m_commands[commandName] = info;

    ComponentEntry entry(commandName, MTypeId(0), "command",
                        "LiquidMaya Team", "1.0", "Maya command");
    m_commandEntries.push_back(entry);

    return MStatus::kSuccess;
}

MStatus PluginRegistry::registerNode(const MString& nodeName,
                                   MTypeId typeId,
                                   MPxNode* (*creator)(),
                                   MStatus (*initialize)(),
                                   MPxNode::Type type,
                                   const MString& classify,
                                   const MString& notes) {
    if (m_nodes.find(typeId) != m_nodes.end()) {
        MGlobal::displayWarning("Node type already registered: " + nodeName);
        return MStatus::kAlreadyExists;
    }

    NodeInfo info;
    info.creator = creator;
    info.initialize = initialize;
    info.type = type;
    info.classify = classify;
    info.notes = notes;

    m_nodes[typeId] = info;

    ComponentEntry entry(nodeName, typeId, classify,
                        "LiquidMaya Team", "1.0", notes);
    m_nodeEntries.push_back(entry);

    return MStatus::kSuccess;
}

MStatus PluginRegistry::deregisterCommand(const MString& commandName) {
    auto it = m_commands.find(commandName);
    if (it == m_commands.end()) {
        return MStatus::kNotFound;
    }

    m_commands.erase(it);

    // Remove from entries
    for (auto entryIt = m_commandEntries.begin();
         entryIt != m_commandEntries.end(); ++entryIt) {
        if (entryIt->name == commandName) {
            m_commandEntries.erase(entryIt);
            break;
        }
    }

    return MStatus::kSuccess;
}

MStatus PluginRegistry::deregisterNode(MTypeId typeId) {
    auto it = m_nodes.find(typeId);
    if (it == m_nodes.end()) {
        return MStatus::kNotFound;
    }

    m_nodes.erase(it);

    // Remove from entries
    for (auto entryIt = m_nodeEntries.begin();
         entryIt != m_nodeEntries.end(); ++entryIt) {
        if (entryIt->id == typeId) {
            m_nodeEntries.erase(entryIt);
            break;
        }
    }

    return MStatus::kSuccess;
}

bool PluginRegistry::isCommandRegistered(const MString& commandName) const {
    return m_commands.find(commandName) != m_commands.end();
}

bool PluginRegistry::isNodeRegistered(MTypeId typeId) const {
    return m_nodes.find(typeId) != m_nodes.end();
}

const std::vector<ComponentEntry>& PluginRegistry::getRegisteredNodes() const {
    return m_nodeEntries;
}

const std::vector<ComponentEntry>& PluginRegistry::getRegisteredCommands() const {
    return m_commandEntries;
}

MStatus PluginRegistry::initializeAll(MObject obj) {
    MFnPlugin plugin(obj);

    MStatus status;

    // Register all nodes
    for (const auto& nodePair : m_nodes) {
        const NodeInfo& info = nodePair.second;

        MString nodeName;
        for (const auto& entry : m_nodeEntries) {
            if (entry.id == nodePair.first) {
                nodeName = entry.name;
                break;
            }
        }

        status = plugin.registerNode(nodeName, nodePair.first,
                                   info.creator, info.initialize,
                                   info.type, info.classify);
        if (!status) {
            MGlobal::displayError("Failed to register node: " + nodeName);
            return status;
        }
    }

    // Register all commands
    for (const auto& cmdPair : m_commands) {
        const CommandInfo& info = cmdPair.second;

        status = plugin.registerCommand(cmdPair.first,
                                       info.creator,
                                       info.syntaxCreator,
                                       info.isUndoable);
        if (!status) {
            MGlobal::displayError("Failed to register command: " + cmdPair.first);
            return status;
        }
    }

    MGlobal::displayInfo("LiquidMaya plugin components initialized successfully");
    return MStatus::kSuccess;
}

MStatus PluginRegistry::cleanupAll(MObject obj) {
    MFnPlugin plugin(obj);

    MStatus status;
    MStatus finalStatus = MStatus::kSuccess;

    // Deregister all commands
    for (const auto& cmdPair : m_commands) {
        status = plugin.deregisterCommand(cmdPair.first);
        if (!status) {
            MGlobal::displayWarning("Failed to deregister command: " + cmdPair.first);
            finalStatus = status;
        }
    }

    // Deregister all nodes
    for (const auto& nodePair : m_nodes) {
        status = plugin.deregisterNode(nodePair.first);
        if (!status) {
            MGlobal::displayWarning("Failed to deregister node: " +
                                   std::to_string(nodePair.first.id()).c_str());
            finalStatus = status;
        }
    }

    // Clear all registrations
    m_commands.clear();
    m_nodes.clear();
    m_nodeEntries.clear();
    m_commandEntries.clear();

    return finalStatus;
}

} // namespace LiquidMaya
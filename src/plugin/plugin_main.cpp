// plugin_main.cpp
// Main entry point for the Maya Liquid Simulation plugin

#include <maya/MFnPlugin.h>
#include <maya/MStatus.h>
#include <maya/MString.h>
#include <maya/MGlobal.h>

#ifdef HAVE_PIXIE_RENDERER
#include "pixie/PixieRenderer.h"
#endif

#include "PluginRegistry.h"

// Forward declarations of command classes
class RenderLiquidCommand;
class ExportRIBCommand;
class LiquidMaterialNode;

// Plugin initialization function
MStatus initializePlugin(MObject obj) {
    MStatus status;

    // Get the plugin registry
    LiquidMaya::PluginRegistry& registry = LiquidMaya::PluginRegistry::instance();

    // Register commands
    status = registry.registerCommand(
        "renderLiquid",
        RenderLiquidCommand::creator,
        RenderLiquidCommand::newSyntax,
        false  // Not undoable
    );
    if (!status) {
        MGlobal::displayError("Failed to register renderLiquid command in registry");
        return status;
    }

    status = registry.registerCommand(
        "exportRIB",
        ExportRIBCommand::creator,
        ExportRIBCommand::newSyntax,
        false  // Not undoable
    );
    if (!status) {
        MGlobal::displayError("Failed to register exportRIB command in registry");
        return status;
    }

    // Register custom nodes
    status = registry.registerNode(
        "liquidMaterial",
        LiquidMaterialNode::id,
        LiquidMaterialNode::creator,
        LiquidMaterialNode::initialize,
        MPxNode::kDependNode,
        "shader/surface",
        "Liquid material for realistic liquid rendering"
    );
    if (!status) {
        MGlobal::displayError("Failed to register liquidMaterial node in registry");
        return status;
    }

#ifdef HAVE_PIXIE_RENDERER
    // Initialize Pixie renderer
    status = PixieRenderer::initialize();
    if (!status) {
        MGlobal::displayWarning("Pixie renderer initialization failed. RIB export will still work.");
    }
#endif

    // Initialize all registered components
    status = registry.initializeAll(obj);
    if (!status) {
        MGlobal::displayError("Failed to initialize plugin components");
        return status;
    }

    MGlobal::displayInfo("LiquidMaya plugin loaded successfully");
    return MS::kSuccess;
}

// Plugin cleanup function
MStatus uninitializePlugin(MObject obj) {
    MStatus status;

    // Get the plugin registry
    LiquidMaya::PluginRegistry& registry = LiquidMaya::PluginRegistry::instance();

#ifdef HAVE_PIXIE_RENDERER
    // Cleanup Pixie renderer
    PixieRenderer::cleanup();
#endif

    // Cleanup all registered components
    status = registry.cleanupAll(obj);
    if (!status) {
        MGlobal::displayWarning("Some plugin components failed to cleanup properly");
    }

    MGlobal::displayInfo("LiquidMaya plugin unloaded");
    return MS::kSuccess;
}
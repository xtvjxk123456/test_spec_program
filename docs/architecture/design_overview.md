# Design Overview

## Introduction

LiquidMaya Simplified is a Maya plugin that provides liquid material rendering capabilities using the Pixie renderer. This document describes the overall architecture and design principles.

## Architecture Diagram

```
┌─────────────────────────────────────────────────────┐
│                    Maya Application                  │
├─────────────────────────────────────────────────────┤
│                    Plugin Layer                      │
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐  │
│  │   Commands   │  │     Nodes    │  │    Utils    │  │
│  │             │  │             │  │             │  │
│  │ renderLiquid│  │LiquidMaterial│  │   Helpers   │  │
│  │ exportRIB   │  │    Node     │  │  Error Hdlr │  │
│  └─────────────┘  └─────────────┘  └─────────────┘  │
├─────────────────────────────────────────────────────┤
│                   Core Systems                        │
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐  │
│  │  Materials  │  │   Lighting   │  │  Rendering  │  │
│  │             │  │             │  │             │  │
│  │LiquidMaterial│  │LightingSystem│  │RenderPipeline│  │
│  │   Presets   │  │  Integrator  │  │ PixieWrap   │  │
│  └─────────────┘  └─────────────┘  └─────────────┘  │
├─────────────────────────────────────────────────────┤
│                Pixie Integration                    │
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐  │
│  │   RIB Export │  │   DLL Layer  │  │  Shaders    │  │
│  │             │  │             │  │             │  │
│  │ SceneExport │  │ PixieWrapper │  │liquid.sl    │  │
│  │   Converter  │  │  ProcessMgr  │  │  lights.sl  │  │
│  └─────────────┘  └─────────────┘  └─────────────┘  │
└─────────────────────────────────────────────────────┘
```

## Core Components

### 1. Maya Plugin Layer

#### Commands
- **RenderLiquidCommand**: Executes rendering with Pixie
- **ExportRIBCommand**: Exports scene to RIB format

#### Nodes
- **LiquidMaterialNode**: Custom Maya material node for liquid properties

#### Utilities
- Error handling system
- Version detection
- Resource management

### 2. Core Systems

#### Material System
- **LiquidMaterial**: Core liquid material data structure
- **Material Presets**: Predefined liquid types (water, oil, etc.)

#### Lighting System
- **LightingSystem**: Manages scene lights
- **Light Integrator**: Processes lighting for liquids

#### Rendering System
- **RenderPipeline**: Orchestrates rendering workflow
- **PixieRenderer**: Wrapper for Pixie renderer

### 3. Pixie Integration

#### RIB Export
- Converts Maya scene to RIB format
- Handles materials, geometry, and lights
- Optimizes for Pixie renderer

#### DLL Layer
- Loads and manages Pixie DLL
- Handles process communication
- Manages renderer lifecycle

#### Shaders
- RenderMan Shading Language (RSL) shaders
- Custom liquid material shader
- Light integration shaders

## Data Flow

### Material Creation Flow
```
User creates material → Maya Node → LiquidMaterial → RIB Export → Pixie Render
```

### Rendering Flow
```
Maya Scene → Scene Analysis → RIB Generation → Pixie Execution → Result Display
```

## Design Principles

### 1. Modularity
- Each system is independent and can work in isolation
- Clear interfaces between components
- Easy to test and maintain

### 2. Extensibility
- Plugin architecture for new material types
- Shader system for custom effects
- Configurable rendering options

### 3. Performance
- Efficient data structures
- Minimal memory allocations
- Parallel processing where possible

### 4. Compatibility
- Supports Maya 2022-2024
- Cross-platform compatibility (Windows/Linux/macOS)
- Backward compatibility with existing workflows

## Memory Management

### Smart Pointers
- Use `std::shared_ptr` for shared resources
- Use `std::unique_ptr` for exclusive ownership
- Avoid raw pointers where possible

### Resource Pools
- Shader compilation cache
- Geometry data cache
- Texture management

### Cleanup
- Automatic cleanup on plugin unload
- Resource leak detection
- Memory usage monitoring

## Error Handling

### Hierarchy
1. **Critical Errors**: Plugin failure, renderer crash
2. **Recoverable Errors**: Invalid parameters, missing files
3. **Warnings**: Performance issues, deprecated usage

### Strategy
- Graceful degradation
- User-friendly error messages
- Detailed logging for debugging

## Threading Model

### Main Thread
- Maya UI interactions
- Command execution

### Worker Threads
- Rendering operations
- RIB export
- File I/O operations

### Synchronization
- Thread-safe data structures
- Minimal locking
- Async operations where possible

## Testing Strategy

### Unit Tests
- Individual class testing
- Mock dependencies
- Edge case coverage

### Integration Tests
- Maya plugin loading
- End-to-end rendering
- Multi-version compatibility

### Performance Tests
- Rendering benchmarks
- Memory usage profiling
- Scalability testing

## Future Enhancements

### Planned Features
- Volume rendering support
- Animation support
- GPU acceleration (OpenGL/Vulkan)
- Custom shader editor

### Architectural Improvements
- Plugin hot-reloading
- Distributed rendering
- Cloud rendering integration
- Real-time preview integration
# Implementation Plan: Maya Liquid Simulation Simplified Replica

**Branch**: `001-maya-simplify` | **Date**: 2025-12-08 | **Spec**: [spec.md](spec.md)
**Input**: Feature specification from `/specs/001-maya-simplify/spec.md`

**Note**: This template is filled in by the `/speckit.plan` command. See `.specify/templates/commands/plan.md` for the execution workflow.

## Summary

该项目需要复刻LiquidMaya的核心功能，专注于液体材质、基础光照和渲染管线。采用C++开发Maya插件，仅支持Pixie渲染器，兼容Maya 2022-2024版本。项目采用测试驱动开发，确保代码质量和可维护性。

## Technical Context

**Language/Version**: C++17 (兼容Maya 2022-2024)
**Primary Dependencies**:
- Maya SDK (2022-2024)
- Pixie Renderer 2.2.6 (通过DLL集成)
- OpenMaya API
- RIB (RenderMan Interface Bytestream) 库

**Storage**: 本地文件系统（材质配置、临时渲染文件）
**Testing**: Google Test (单元测试)、Maya插件集成测试框架
**Target Platform**: Windows/Linux/macOS (Maya支持的平台)
**Project Type**: Single project (Maya C++插件)
**Performance Goals**:
- 渲染单个简单场景(1920x1080)在2分钟内完成
- 10个液体材质对象场景不崩溃
- 90%材质调整实时预览延迟<1秒

**Constraints**:
- 仅支持Pixie渲染器（通过DLL/进程集成）
- 必须兼容Maya 2022-2024
- 内存管理必须安全
- 不包含安装包生成功能
- 使用RIB格式作为与Pixie的通信协议

## 宪法检查

*关卡：必须在0阶段研究前通过。1阶段设计后重新检查。*

### 必须满足的质量门禁
- [x] 测试覆盖率计划是否达到80%以上？（将使用Google Test实现）
- [x] 是否包含完整的单元测试和集成测试计划？（已规划单元测试和Maya集成测试）
- [x] 代码复杂度是否在可控范围内？（C++17标准，遵循最佳实践）
- [x] 是否遵循TDD（测试驱动开发）方法？（项目宪法强制要求）
- [x] 是否有代码审查流程？（将在开发流程中实现）

### 开发流程合规性
- [x] 是否遵循功能分支开发模式？（已在001-maya-simplify分支）
- [x] 是否有持续集成和自动化测试计划？（将在CI中配置）
- [x] 文档是否完整（API文档、架构决策等）？（将生成相关文档）
- [x] 是否考虑了向后兼容性？（兼容Maya 2022-2024）

## Project Structure

### Documentation (this feature)

```text
specs/[###-feature]/
├── plan.md              # This file (/speckit.plan command output)
├── research.md          # Phase 0 output (/speckit.plan command)
├── data-model.md        # Phase 1 output (/speckit.plan command)
├── quickstart.md        # Phase 1 output (/speckit.plan command)
├── contracts/           # Phase 1 output (/speckit.plan command)
└── tasks.md             # Phase 2 output (/speckit.tasks command - NOT created by /speckit.plan)
```

### Source Code (repository root)

```text
src/
├── plugin/                 # Maya插件核心代码
│   ├── commands/          # Maya命令实现
│   ├── nodes/             # 自定义节点（材质、渲染器等）
│   └── utils/             # 工具函数
├── pixie/                 # Pixie渲染器集成
│   ├── rib/               # RIB导出功能
│   ├── dll/               # DLL接口封装
│   └── shaders/           # 着色器定义
├── materials/             # 液体材质系统
│   ├── liquid/            # 液体材质节点
│   └── presets/           # 预设材质
├── lighting/              # 光照系统
│   └── integrator/        # 光照积分器
└── rendering/             # 渲染管线
    ├── pipeline/          # 渲染流程管理
    └── display/           # 显示驱动

tests/
├── unit/                  # 单元测试
│   ├── plugin/
│   ├── pixie/
│   └── materials/
├── integration/           # 集成测试
│   ├── maya/              # Maya集成测试
│   └── pixie/             # Pixie集成测试
└── resources/             # 测试资源
    ├── scenes/            # 测试场景
    └── shaders/           # 测试着色器

third_party/               # 第三方库
└── pixie/                 # Pixie渲染器文件
    ├── include/           # 头文件
    ├── lib/               # 静态库
    └── bin/               # 可执行文件

docs/                      # 文档
├── api/                   # API文档
├── tutorials/             # 教程
└── architecture/          # 架构文档
```

**Structure Decision**: 单一项目结构，采用模块化设计，便于维护和扩展

## Complexity Tracking

> **Fill ONLY if Constitution Check has violations that must be justified**

| Violation | Why Needed | Simpler Alternative Rejected Because |
|-----------|------------|-------------------------------------|
| [e.g., 4th project] | [current need] | [why 3 projects insufficient] |
| [e.g., Repository pattern] | [specific problem] | [why direct DB access insufficient] |

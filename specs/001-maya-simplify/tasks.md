# Tasks: Maya Liquid Simulation Simplified Replica

**Input**: Design documents from `/specs/001-maya-simplify/`
**Prerequisites**: plan.md (required), spec.md (required for user stories), research.md, data-model.md, contracts/

**Tests**: Following project constitution's TDD requirements - tests must be written first for all components

**Organization**: Tasks are grouped by user story to enable independent implementation and testing of each story

## Format: `[ID] [P?] [Story] [Type] Description`

- **[P]**: Can run in parallel (different files, no dependencies)
- **[Story]**: Which user story this task belongs to (e.g., US1, US2, US3)
- **[Type]**: Task type based on quality principles:
  - **[TEST]**: Test-related task (unit, integration, contract tests)
  - **[QUALITY]**: Code quality task (refactoring, complexity reduction)
  - **[REVIEW]**: Code review task
  - **[DOC]**: Documentation task
  - **[CI]**: Continuous integration/configuration task
- Include exact file paths in descriptions

## Path Conventions

- **Single project**: `src/`, `tests/` at repository root
- **C++ Plugin**: `src/plugin/`, `src/pixie/`, `src/materials/`, `src/lighting/`, `src/rendering/`
- **Tests**: `tests/unit/`, `tests/integration/`, `tests/resources/`

<!--
  ============================================================================
  IMPORTANT: The tasks below are SAMPLE TASKS for illustration purposes only.

  The /speckit.tasks command MUST replace these with actual tasks based on:
  - User stories from spec.md (with their priorities P1, P2, P3...)
  - Feature requirements from plan.md
  - Entities from data-model.md
  - Contracts from contracts/
  - Research decisions from research.md

  Tasks MUST be organized by user story so each story can be:
  - Implemented independently
  - Tested independently
  - Delivered as an MVP increment

  DO NOT keep these sample tasks in the generated tasks.md file.
  ============================================================================
-->

## Phase 1: Setup (Shared Infrastructure)

**Purpose**: Project initialization and basic structure

- [X] T001 [CI] Create project structure per implementation plan
- [X] T002 [CI] Initialize C++17 project with Maya SDK (2022-2024) dependencies
- [X] T003 [P] [CI] Configure CMake build system for Maya plugin
- [X] T004 [P] [QUALITY] Setup code quality metrics and coverage reporting (Google Test)
- [X] T005 [CI] Configure continuous integration pipeline
- [X] T006 [DOC] Initialize documentation structure
- [X] T007 [CI] Download and setup Pixie Renderer 2.2.6 libraries

---

## Phase 2: Foundational (Blocking Prerequisites)

**Purpose**: Core infrastructure that MUST be complete before ANY user story can be implemented

**⚠️ CRITICAL**: No user story work can begin until this phase is complete

- [X] T008 [P] Setup Maya plugin framework and registration system in src/plugin/
- [X] T009 [P] Implement Pixie DLL integration wrapper in src/pixie/dll/
- [X] T010 [P] Create RIB export infrastructure in src/pixie/rib/
- [X] T011 [P] Setup error handling and logging system
- [X] T012 [P] Create Maya version detection and compatibility checking
- [X] T013 [P] Initialize resource management system for safe memory handling
- [X] T014 [CI] Create basic plugin loading/unloading tests

**Checkpoint**: Foundation ready - user story implementation can now begin in parallel

---

## Phase 3: User Story 1 - Basic Material System (Priority: P1) 🎯 MVP

**Goal**: 实现基础的液体材质系统，允许用户应用和调整液体材质

**Independent Test**: 创建一个球体，应用液体材质，验证材质属性正确显示

### Tests for User Story 1 (遵循TDD原则 - 必须先写测试) ⚠️

> **注意：根据宪法要求，必须先编写测试并确保失败后再实现功能**

- [X] T015 [P] [US1] [TEST] Unit tests for LiquidMaterial class in tests/unit/materials/test_liquid_material.cpp
- [X] T016 [P] [US1] [TEST] Unit tests for Maya material node registration in tests/unit/plugin/test_material_node.cpp
- [X] T017 [P] [US1] [TEST] Integration tests for material application workflow in tests/integration/test_material_workflow.cpp
- [X] T018 [US1] [TEST] Contract tests for material attribute validation in tests/contract/test_material_attributes.cpp

### Implementation for User Story 1

- [X] T019 [P] [US1] Create LiquidMaterial data class in src/materials/liquid/LiquidMaterial.h/cpp
- [X] T020 [P] [US1] Create Maya liquid material node (MPxNode) in src/plugin/nodes/LiquidMaterialNode.h/cpp
- [X] T021 [US1] Implement material attribute definitions (color, transparency, etc.) in src/plugin/nodes/LiquidMaterialNode.cpp
- [X] T022 [US1] Create material preset system in src/materials/presets/ (depends on T019)
- [ ] T023 [US1] [QUALITY] Add material parameter validation and bounds checking
- [ ] T024 [US1] [DOC] Document material attributes and their physical meanings
- [ ] T025 [US1] [REVIEW] Code review and quality check for material system

**Checkpoint**: At this point, User Story 1 should be fully functional and testable independently

---

## Phase 4: User Story 2 - Basic Lighting Support (Priority: P1)

**Goal**: 实现基础光照系统，使液体材质产生正确的反射和折射效果

**Independent Test**: 创建液体材质对象，添加光源，验证光照反射效果

### Tests for User Story 2

- [ ] T026 [P] [US2] [TEST] Unit tests for LightingSystem in tests/unit/lighting/test_lighting_system.cpp
- [ ] T027 [P] [US2] [TEST] Unit tests for different light types in tests/unit/lighting/test_light_types.cpp
- [ ] T028 [P] [US2] [TEST] Integration tests for lighting with liquid materials in tests/integration/test_lighting_integration.cpp

### Implementation for User Story 2

- [ ] T029 [P] [US2] Create LightingSystem manager class in src/lighting/LightingSystem.h/cpp
- [ ] T030 [P] [US2] Implement light type enumerations and structures in src/lighting/LightTypes.h
- [ ] T031 [US2] Create RIB light export functionality in src/pixie/rib/LightExporter.cpp
- [ ] T032 [US2] Implement Maya light integration in src/plugin/nodes/LightIntegration.cpp
- [ ] T033 [US2] [QUALITY] Add light parameter validation and optimization
- [ ] T034 [US2] [DOC] Document lighting system and supported light types
- [ ] T035 [US2] [REVIEW] Code review and quality check for lighting system

**Checkpoint**: At this point, User Stories 1 AND 2 should both work independently

---

## Phase 5: User Story 3 - Core Rendering Pipeline (Priority: P1)

**Goal**: 实现完整的渲染管线，输出包含液体材质的渲染图像

**Independent Test**: 创建完整场景（液体材质+光照），执行渲染并验证输出

### Tests for User Story 3

- [ ] T036 [P] [US3] [TEST] Unit tests for RenderPipeline in tests/unit/rendering/test_render_pipeline.cpp
- [ ] T037 [P] [US3] [TEST] Unit tests for PixieRenderer in tests/unit/pixie/test_pixie_renderer.cpp
- [ ] T038 [P] [US3] [TEST] Integration tests for complete render workflow in tests/integration/test_render_workflow.cpp
- [ ] T039 [P] [US3] [TEST] Performance tests for rendering benchmarks in tests/integration/test_render_performance.cpp

### Implementation for User Story 3

- [ ] T040 [P] [US3] Create RenderPipeline manager in src/rendering/pipeline/RenderPipeline.h/cpp
- [ ] T041 [P] [US3] Implement PixieRenderer wrapper in src/pixie/PixieRenderer.h/cpp
- [ ] T042 [US3] Create Maya render command (RenderLiquidCommand) in src/plugin/commands/RenderLiquidCommand.cpp
- [ ] T043 [US3] Implement RIB scene exporter in src/pixie/rib/SceneExporter.cpp (depends on T022, T031)
- [ ] T044 [US3] Create render display driver integration in src/rendering/display/DisplayDriver.cpp
- [ ] T045 [US3] [QUALITY] Add render progress reporting and error recovery
- [ ] T046 [US3] [QUALITY] Implement memory management for large scenes
- [ ] T047 [US3] [DOC] Document rendering workflow and configuration options
- [ ] T048 [US3] [REVIEW] Code review and quality check for rendering system

**Checkpoint**: All user stories should now be independently functional

---

## Phase 6: Polish & Cross-Cutting Concerns

**Purpose**: Improvements that affect multiple user stories

- [ ] T049 [P] [DOC] Update API documentation in docs/api/
- [ ] T050 [P] [QUALITY] Code cleanup and refactoring across all modules
- [ ] T051 [P] [QUALITY] Performance optimization (rendering speed, memory usage)
- [ ] T052 [P] [TEST] Additional edge case tests in tests/unit/edge_cases/
- [ ] T053 [P] [TEST] Maya compatibility tests (2022, 2023, 2024) in tests/integration/test_version_compatibility.cpp
- [ ] T054 [P] [CI] Setup automated testing on multiple Maya versions
- [ ] T055 [DOC] Create user tutorial and examples in docs/tutorials/
- [ ] T056 [P] [QUALITY] Security hardening and input validation
- [ ] T057 [P] [REVIEW] Final code review and architectural assessment
- [ ] T058 [P] [DOC] Prepare release notes and migration guide

---

## Dependencies & Execution Order

### Phase Dependencies

- **Setup (Phase 1)**: No dependencies - can start immediately
- **Foundational (Phase 2)**: Depends on Setup completion - BLOCKS all user stories
- **User Stories (Phase 3-5)**: All depend on Foundational phase completion
  - User stories can then proceed in parallel (if staffed)
  - Or sequentially in priority order (P1 → P1 → P1)
- **Polish (Final Phase)**: Depends on all desired user stories being complete

### User Story Dependencies

- **User Story 1 (P1)**: Can start after Foundational (Phase 2) - No dependencies on other stories
- **User Story 2 (P1)**: Can start after Foundational (Phase 2) - May integrate with US1 but should be independently testable
- **User Story 3 (P1)**: Can start after Foundational (Phase 2) - Depends on US1 (materials) and US2 (lighting) for complete functionality

### Within Each User Story

- Tests MUST be written and FAIL before implementation (TDD requirement)
- Models/Classes before nodes/commands
- Core implementation before integration
- Story complete before moving to next priority
- Each task must pass宪法 quality gates before merge

### Parallel Opportunities

- All Setup tasks marked [P] can run in parallel
- All Foundational tasks marked [P] can run in parallel (within Phase 2)
- Once Foundational phase completes, all user stories can start in parallel (if team capacity allows)
- All tests for a user story marked [P] can run in parallel
- Different user stories can be worked on in parallel by different team members

---

## Parallel Example: User Story 1

```bash
# Launch all tests for User Story 1 together (must run first):
Task: "Unit tests for LiquidMaterial class in tests/unit/materials/test_liquid_material.cpp"
Task: "Unit tests for Maya material node registration in tests/unit/plugin/test_material_node.cpp"
Task: "Integration tests for material application workflow in tests/integration/test_material_workflow.cpp"
Task: "Contract tests for material attribute validation in tests/contract/test_material_attributes.cpp"

# Launch all material classes together (after tests fail):
Task: "Create LiquidMaterial data class in src/materials/liquid/LiquidMaterial.h/cpp"
Task: "Create Maya liquid material node (MPxNode) in src/plugin/nodes/LiquidMaterialNode.h/cpp"
Task: "Create material preset system in src/materials/presets/"
```

---

## Implementation Strategy

### MVP First (User Story 1 Only)

1. Complete Phase 1: Setup
2. Complete Phase 2: Foundational (CRITICAL - blocks all stories)
3. Complete Phase 3: User Story 1
4. **STOP and VALIDATE**: Test User Story 1 independently
5. Deploy/demo if ready

### Incremental Delivery

1. Complete Setup + Foundational → Foundation ready
2. Add User Story 1 → Test independently → Deploy/Demo (MVP!)
3. Add User Story 2 → Test independently → Deploy/Demo
4. Add User Story 3 → Test independently → Deploy/Demo
5. Each story adds value without breaking previous stories

### Parallel Team Strategy

With multiple developers:

1. Team completes Setup + Foundational together
2. Once Foundational is done:
   - Developer A: User Story 1 (materials)
   - Developer B: User Story 2 (lighting)
   - Developer C: User Story 3 (rendering)
3. Stories complete and integrate independently

---

## Notes

- [P] tasks = different files, no dependencies
- [Story] label maps task to specific user story for traceability
- Each user story should be independently completable and testable
- Verify tests fail before implementing (TDD requirement)
- Commit after each task or logical group
- Stop at any checkpoint to validate story independently
- Avoid: vague tasks, same file conflicts, cross-story dependencies that break independence
- Must follow宪法 requirements for code quality, testing, and documentation
- All tasks must achieve 80%+ test coverage before completion
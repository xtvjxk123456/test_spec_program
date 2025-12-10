// test_liquid_material.cpp
// Unit tests for LiquidMaterial class

#include <gtest/gtest.h>
#include <maya/MColor.h>
#include <maya/MVector.h>
#include "materials/liquid/LiquidMaterial.h"

using namespace LiquidMaya;

class LiquidMaterialTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create a fresh material for each test
        material = std::make_unique<LiquidMaterial>("testMaterial");
    }

    void TearDown() override {
        material.reset();
    }

    std::unique_ptr<LiquidMaterial> material;
};

// Test material creation
TEST_F(LiquidMaterialTest, CreateMaterial) {
    EXPECT_NE(material, nullptr);
    EXPECT_EQ(material->getName(), "testMaterial");
    EXPECT_TRUE(material->isValid());
}

// Test basic properties
TEST_F(LiquidMaterialTest, BasicProperties) {
    // Test color
    MColor color(0.5, 0.6, 0.7);
    material->setColor(color);
    EXPECT_EQ(material->getColor(), color);

    // Test transparency
    float transparency = 0.8f;
    material->setTransparency(transparency);
    EXPECT_FLOAT_EQ(material->getTransparency(), transparency);

    // Test refractive index
    float refractiveIndex = 1.33f;
    material->setRefractiveIndex(refractiveIndex);
    EXPECT_FLOAT_EQ(material->getRefractiveIndex(), refractiveIndex);
}

// Test boundary validation
TEST_F(LiquidMaterialTest, BoundaryValidation) {
    // Test color boundaries (0-1)
    MColor color;

    // Valid colors
    color = MColor(0.0, 0.0, 0.0);
    EXPECT_TRUE(material->setColor(color));

    color = MColor(1.0, 1.0, 1.0);
    EXPECT_TRUE(material->setColor(color));

    // Invalid colors should be clamped
    color = MColor(-0.5, 1.5, 0.5);
    EXPECT_TRUE(material->setColor(color));
    EXPECT_GE(material->getColor().r, 0.0f);
    EXPECT_LE(material->getColor().r, 1.0f);

    // Test transparency boundaries
    EXPECT_FALSE(material->setTransparency(-0.1f));
    EXPECT_FALSE(material->setTransparency(1.1f));

    // Test refractive index (must be > 1.0)
    EXPECT_FALSE(material->setRefractiveIndex(0.9f));
    EXPECT_TRUE(material->setRefractiveIndex(1.0f));
    EXPECT_TRUE(material->setRefractiveIndex(3.0f));
}

// Test physical properties
TEST_F(LiquidMaterialTest, PhysicalProperties) {
    // Test surface tension (water ~0.0728 N/m)
    float surfaceTension = 0.0728f;
    material->setSurfaceTension(surfaceTension);
    EXPECT_FLOAT_EQ(material->getSurfaceTension(), surfaceTension);

    // Test viscosity
    float viscosity = 0.001f;
    material->setViscosity(viscosity);
    EXPECT_FLOAT_EQ(material->getViscosity(), viscosity);

    // Test absorption
    MColor absorption(0.1, 0.3, 0.5);
    material->setAbsorption(absorption);
    EXPECT_EQ(material->getAbsorption(), absorption);

    // Test scattering
    MColor scattering(0.2, 0.2, 0.2);
    material->setScattering(scattering);
    EXPECT_EQ(material->getScattering(), scattering);
}

// Test material presets
TEST_F(LiquidMaterialTest, MaterialPresets) {
    // Water preset
    EXPECT_TRUE(material->applyPreset("water"));
    EXPECT_FLOAT_EQ(material->getRefractiveIndex(), 1.333f);
    EXPECT_FLOAT_EQ(material->getTransparency(), 0.85f);

    // Oil preset
    EXPECT_TRUE(material->applyPreset("oil"));
    EXPECT_FLOAT_EQ(material->getRefractiveIndex(), 1.47f);
    EXPECT_FLOAT_EQ(material->getTransparency(), 0.7f);

    // Glass preset
    EXPECT_TRUE(material->applyPreset("glass"));
    EXPECT_FLOAT_EQ(material->getRefractiveIndex(), 1.5f);
    EXPECT_FLOAT_EQ(material->getTransparency(), 0.95f);

    // Mercury preset
    EXPECT_TRUE(material->applyPreset("mercury"));
    EXPECT_FLOAT_EQ(material->getRefractiveIndex(), 1.62f);
    EXPECT_FLOAT_EQ(material->getTransparency(), 0.3f);
}

// Test invalid preset
TEST_F(LiquidMaterialTest, InvalidPreset) {
    EXPECT_FALSE(material->applyPreset("nonexistent"));
}

// Test material serialization
TEST_F(LiquidMaterialTest, Serialization) {
    // Set some properties
    MColor color(0.5, 0.6, 0.7);
    material->setColor(color);
    material->setTransparency(0.8f);
    material->setRefractiveIndex(1.33f);

    // Serialize
    std::string serialized = material->serialize();
    EXPECT_FALSE(serialized.empty());

    // Create new material and deserialize
    auto newMaterial = std::make_unique<LiquidMaterial>("newMaterial");
    EXPECT_TRUE(newMaterial->deserialize(serialized));

    // Verify properties match
    EXPECT_EQ(newMaterial->getColor(), material->getColor());
    EXPECT_FLOAT_EQ(newMaterial->getTransparency(), material->getTransparency());
    EXPECT_FLOAT_EQ(newMaterial->getRefractiveIndex(), material->getRefractiveIndex());
}

// Test copy constructor
TEST_F(LiquidMaterialTest, CopyConstructor) {
    // Set properties on original
    MColor color(0.5, 0.6, 0.7);
    material->setColor(color);
    material->setTransparency(0.8f);
    material->setSurfaceTension(0.0728f);

    // Create copy
    LiquidMaterial copy(*material);

    // Verify properties match
    EXPECT_EQ(copy.getName(), material->getName());
    EXPECT_EQ(copy.getColor(), material->getColor());
    EXPECT_FLOAT_EQ(copy.getTransparency(), material->getTransparency());
    EXPECT_FLOAT_EQ(copy.getSurfaceTension(), material->getSurfaceTension());
}

// Test memory usage
TEST_F(LiquidMaterialTest, MemoryUsage) {
    // Multiple materials should not leak memory
    std::vector<std::unique_ptr<LiquidMaterial>> materials;

    for (int i = 0; i < 1000; ++i) {
        auto mat = std::make_unique<LiquidMaterial>("material_" + std::to_string(i));
        mat->setColor(MColor(i % 10 / 10.0f, (i+1) % 10 / 10.0f, (i+2) % 10 / 10.0f));
        mat->setTransparency(0.5f);
        materials.push_back(std::move(mat));
    }

    // Verify all materials are valid
    for (const auto& mat : materials) {
        EXPECT_TRUE(mat->isValid());
    }

    // Materials should clean up automatically
    SUCCEED();
}

// Test edge cases
TEST_F(LiquidMaterialTest, EdgeCases) {
    // Empty name
    auto emptyMaterial = std::make_unique<LiquidMaterial>("");
    EXPECT_TRUE(emptyMaterial->getName().length() == 0);

    // Default values
    EXPECT_TRUE(emptyMaterial->getTransparency() == 1.0f);
    EXPECT_TRUE(emptyMaterial->getRefractiveIndex() == 1.0f);
    EXPECT_TRUE(emptyMaterial->getReflectivity() == 0.0f);
}

// Performance test
TEST_F(LiquidMaterialTest, Performance) {
    auto start = std::chrono::high_resolution_clock::now();

    // Create many materials
    const int numMaterials = 10000;
    std::vector<std::unique_ptr<LiquidMaterial>> materials;
    materials.reserve(numMaterials);

    for (int i = 0; i < numMaterials; ++i) {
        auto mat = std::make_unique<LiquidMaterial>("perf_test_" + std::to_string(i));
        mat->applyPreset("water");
        mat->setColor(MColor(i % 100 / 100.0f, (i+1) % 100 / 100.0f, (i+2) % 100 / 100.0f));
        materials.push_back(std::move(mat));
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    // Should complete quickly (< 100ms)
    EXPECT_LT(duration.count(), 100);
}

// Run all tests
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
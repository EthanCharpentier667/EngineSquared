#include <gtest/gtest.h>

#include "core/Core.hpp"
#include "math/Vector3.hpp"

#include <glm/glm.hpp>

using namespace Engine::Math;

TEST(Math, Vector3Operations)
{
    Vector3 v1(1.0f, 2.0f, 3.0f);
    Vector3 v2(4.0f, 5.0f, 6.0f);

    // Test addition
    Vector3 v3 = v1 + v2;
    ASSERT_EQ(v3, Vector3(5.0f, 7.0f, 9.0f));

    // Test subtraction
    Vector3 v4 = v1 - v2;
    ASSERT_EQ(v4, Vector3(-3.0f, -3.0f, -3.0f));

    // Test multiplication by scalar
    Vector3 v5 = v1 * 2.0f;
    ASSERT_EQ(v5, Vector3(2.0f, 4.0f, 6.0f));

    // Test division by scalar
    Vector3 v6 = v1 / 2.0f;
    ASSERT_EQ(v6, Vector3(0.5f, 1.0f, 1.5f));
}

TEST(Math, Vector3Equality)
{
    Vector3 v1(1.0f, 2.0f, 3.0f);
    Vector3 v2(1.0f, 2.0f, 3.0f);
    Vector3 v3(4.0f, 5.0f, 6.0f);

    // Test equality
    ASSERT_TRUE(v1 == v2);
    ASSERT_FALSE(v1 == v3);

    // Test inequality
    ASSERT_FALSE(v1 != v2);
    ASSERT_TRUE(v1 != v3);
}

TEST(Math, Vector3Conversion)
{
    Vector3 v1(1.0f, 2.0f, 3.0f);

    // Convert to glm::vec3
    glm::vec3 glmVec = v1;
    ASSERT_EQ(glmVec, glm::vec3(1.0f, 2.0f, 3.0f));

    // Convert back to Vector3
    Vector3 v2 = glmVec;
    ASSERT_EQ(v2, v1);
}

TEST(Math, Vector3CompoundAssignment)
{
    Vector3 v1(1.0f, 2.0f, 3.0f);
    Vector3 v2(4.0f, 5.0f, 6.0f);

    // Test compound addition
    v1 += v2;
    ASSERT_EQ(v1, Vector3(5.0f, 7.0f, 9.0f));

    // Test compound subtraction
    v1 -= v2;
    ASSERT_EQ(v1, Vector3(1.0f, 2.0f, 3.0f));

    // Test compound multiplication by scalar
    v1 *= 2.0f;
    ASSERT_EQ(v1, Vector3(2.0f, 4.0f, 6.0f));

    // Test compound division by scalar
    v1 /= 2.0f;
    ASSERT_EQ(v1, Vector3(1.0f, 2.0f, 3.0f));
}
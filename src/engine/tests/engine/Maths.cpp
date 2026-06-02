#include <gtest/gtest.h>

#include "core/Core.hpp"
#include "math/Quaternion.hpp"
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

static void DrawGLMTest(glm::vec3 v) { (void) v; }

TEST(Math, Vector3GLMCompatibility)
{
    Vector3 v1(1.0f, 2.0f, 3.0f);

    DrawGLMTest(v1);
}

TEST(Math, QuaternionOperations)
{
    Quaternion q1(1.0f, 2.0f, 3.0f, 4.0f);
    Quaternion q2(5.0f, 6.0f, 7.0f, 8.0f);

    // Test multiplication
    Quaternion q3 = q1 * q2;
    ASSERT_EQ(q3, Quaternion(-60.0f, 12.0f, 30.0f, 24.0f));

    // Test division
    Quaternion q4 = q1 / q2;
    ASSERT_EQ(q4, Quaternion(0.13333334f, -0.06666667f, -0.06666667f, -0.06666667f));
}

TEST(Math, QuaternionEquality)
{
    Quaternion q1(1.0f, 2.0f, 3.0f, 4.0f);
    Quaternion q2(1.0f, 2.0f, 3.0f, 4.0f);
    Quaternion q3(5.0f, 6.0f, 7.0f, 8.0f);

    // Test equality
    ASSERT_TRUE(q1 == q2);
    ASSERT_FALSE(q1 == q3);

    // Test inequality
    ASSERT_FALSE(q1 != q2);
    ASSERT_TRUE(q1 != q3);
}

TEST(Math, QuaternionConversion)
{
    Quaternion q1(1.0f, 2.0f, 3.0f, 4.0f);

    // Convert to glm::quat
    glm::quat glmQuat = q1;
    ASSERT_EQ(glmQuat, glm::quat(4.0f, 1.0f, 2.0f, 3.0f));

    // Convert back to Quaternion
    Quaternion q2 = glmQuat;
    ASSERT_EQ(q2, q1);
}

TEST(Math, QuaternionCompoundAssignment)
{
    Quaternion q1(1.0f, 2.0f, 3.0f, 4.0f);
    Quaternion q2(5.0f, 6.0f, 7.0f, 8.0f);

    // Test compound multiplication
    q1 *= q2;
    ASSERT_EQ(q1, Quaternion(-60.0f, 12.0f, 30.0f, 24.0f));

    // Test compound division
    q1 /= q2;
    ASSERT_EQ(q1, Quaternion(0.13333334f, -0.06666667f, -0.06666667f, -0.06666667f));
}

TEST(Math, QuaternionGLMCompatibility)
{
    Quaternion q1(1.0f, 2.0f, 3.0f, 4.0f);

    ASSERT_EQ(q1, glm::quat(4.0f, 1.0f, 2.0f, 3.0f));

    auto result = glm::normalize(q1);
    ASSERT_EQ(result, glm::normalize(glm::quat(4.0f, 1.0f, 2.0f, 3.0f)));
}
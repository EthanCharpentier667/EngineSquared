#pragma once

#include <concepts>
#include <fmt/format.h>
#include <type_traits>
#include <utility>

namespace Engine::Math {
/// @struct Vector3
/// @brief A simple 3D vector struct with x, y, and z components.

template <typename T>
concept Vector3Convertible = requires(T a) {
    { a.x } -> std::convertible_to<float>;
    { a.y } -> std::convertible_to<float>;
    { a.z } -> std::convertible_to<float>;
};

struct Vector3 {
    float x, y, z;
    Vector3() : x(0), y(0), z(0) {}
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

    /// @brief Construct a Vector3 from any type that has x, y, and z members that are convertible to float.
    /// @tparam T The type of the vector to convert from. It should have x, y, and z members that are convertible to
    /// float.
    /// @param v The vector to convert from.
    /// @return The constructed Vector3.
    template <Vector3Convertible T>
    requires(!std::same_as<std::decay_t<T>, Vector3>)
    Vector3(const T &v) : x(static_cast<float>(v.x)), y(static_cast<float>(v.y)), z(static_cast<float>(v.z))
    {
    }

    /// @brief Convert a Vector3 to any type that has x, y, and z members that are convertible to float.
    /// @tparam T The type of the vector to convert to. It should have x, y, and z members that are convertible to
    /// float.
    /// @return The converted vector.
    template <Vector3Convertible T>
    requires(!std::same_as<std::decay_t<T>, Vector3>)
    operator T() const
    {
        return T{x, y, z};
    }

    /// @brief Multiply the vector by another vector or a scalar.
    /// @tparam T The type of the vector or scalar to multiply by.
    /// @param other The vector or scalar to multiply by.
    /// @return The resulting vector.
    template <Vector3Convertible T> Vector3 operator*(const T &other) const
    {
        return Vector3(x * static_cast<float>(other.x), y * static_cast<float>(other.y),
                       z * static_cast<float>(other.z));
    }

    /// @brief Multiply the vector by a scalar.
    /// @param scalar The scalar to multiply by.
    /// @return The resulting vector.
    Vector3 operator*(float scalar) const { return Vector3(x * scalar, y * scalar, z * scalar); }

    /// @brief Divide the vector by another vector or a scalar.
    /// @tparam T The type of the vector or scalar to divide by.
    /// @param other The vector or scalar to divide by.
    /// @return The resulting vector.
    template <Vector3Convertible T> Vector3 operator/(const T &other) const
    {
        return Vector3(x / static_cast<float>(other.x), y / static_cast<float>(other.y),
                       z / static_cast<float>(other.z));
    }

    /// @brief Divide the vector by a scalar.
    /// @param scalar The scalar to divide by.
    /// @return The resulting vector.
    Vector3 operator/(float scalar) const { return Vector3(x / scalar, y / scalar, z / scalar); }

    /// @brief Add another vector or a scalar to the vector.
    /// @tparam T The type of the vector or scalar to add.
    /// @param other The vector or scalar to add.
    /// @return The resulting vector.
    template <Vector3Convertible T> Vector3 operator+(const T &other) const
    {
        return Vector3(x + static_cast<float>(other.x), y + static_cast<float>(other.y),
                       z + static_cast<float>(other.z));
    }

    /// @brief Add a scalar to the vector.
    /// @param scalar The scalar to add.
    /// @return The resulting vector.
    Vector3 operator+(float scalar) const { return Vector3(x + scalar, y + scalar, z + scalar); }

    /// @brief Subtract another vector or a scalar from the vector.
    /// @tparam T The type of the vector or scalar to subtract.
    /// @param other The vector or scalar to subtract.
    /// @return The resulting vector.
    template <Vector3Convertible T> Vector3 operator-(const T &other) const
    {
        return Vector3(x - static_cast<float>(other.x), y - static_cast<float>(other.y),
                       z - static_cast<float>(other.z));
    }

    /// @brief Subtract a scalar from the vector.
    /// @param scalar The scalar to subtract.
    /// @return The resulting vector.
    Vector3 operator-(float scalar) const { return Vector3(x - scalar, y - scalar, z - scalar); }

    /// @brief Add another vector or a scalar to the vector and assign the result to the vector.
    /// @tparam T The type of the vector or scalar to add.
    /// @param other The vector or scalar to add.
    /// @return The resulting vector.
    template <Vector3Convertible T> Vector3 &operator+=(const T &other)
    {
        x += static_cast<float>(other.x);
        y += static_cast<float>(other.y);
        z += static_cast<float>(other.z);
        return *this;
    }

    /// @brief Add a scalar to the vector and assign the result to the vector.
    /// @param scalar The scalar to add.
    /// @return The resulting vector.
    Vector3 operator+=(float scalar)
    {
        x += scalar;
        y += scalar;
        z += scalar;
        return *this;
    }

    /// @brief Subtract another vector or a scalar from the vector and assign the result to the vector.
    /// @tparam T The type of the vector or scalar to subtract.
    /// @param other The vector or scalar to subtract.
    /// @return The resulting vector.
    template <Vector3Convertible T> Vector3 &operator-=(const T &other)
    {
        x -= static_cast<float>(other.x);
        y -= static_cast<float>(other.y);
        z -= static_cast<float>(other.z);
        return *this;
    }

    /// @brief Subtract a scalar from the vector and assign the result to the vector.
    /// @param scalar The scalar to subtract.
    /// @return The resulting vector.
    Vector3 operator-=(float scalar)
    {
        x -= scalar;
        y -= scalar;
        z -= scalar;
        return *this;
    }

    /// @brief Multiply the vector by another vector or a scalar and assign the result to the vector.
    /// @tparam T The type of the vector or scalar to multiply by.
    /// @param other The vector or scalar to multiply by.
    /// @return The resulting vector.
    template <Vector3Convertible T> Vector3 &operator*=(const T &other)
    {
        x *= static_cast<float>(other.x);
        y *= static_cast<float>(other.y);
        z *= static_cast<float>(other.z);
        return *this;
    }

    /// @brief Multiply the vector by a scalar and assign the result to the vector.
    /// @param scalar The scalar to multiply by.
    /// @return The resulting vector.
    Vector3 &operator*=(float scalar)
    {
        x *= scalar;
        y *= scalar;
        z *= scalar;
        return *this;
    }

    /// @brief Divide the vector by another vector or a scalar and assign the result to the vector.
    /// @tparam T The type of the vector or scalar to divide by.
    /// @param other The vector or scalar to divide by.
    /// @return The resulting vector.
    template <Vector3Convertible T> Vector3 &operator/=(const T &other)
    {
        x /= static_cast<float>(other.x);
        y /= static_cast<float>(other.y);
        z /= static_cast<float>(other.z);
        return *this;
    }

    /// @brief Divide the vector by a scalar and assign the result to the vector.
    /// @param scalar The scalar to divide by.
    /// @return The resulting vector.
    Vector3 &operator/=(float scalar)
    {
        x /= scalar;
        y /= scalar;
        z /= scalar;
        return *this;
    }

    /// @brief Check if the vector is equal to another vector or a scalar.
    /// @tparam T The type of the vector or scalar to compare to.
    /// @param other The vector or scalar to compare to.
    /// @return true if the vector is equal to the other vector or scalar, false otherwise.
    template <Vector3Convertible T> bool operator==(const T &other) const
    {
        return x == static_cast<float>(other.x) && y == static_cast<float>(other.y) && z == static_cast<float>(other.z);
    }

    /// @brief Check if the vector is equal to another vector.
    /// @param other The vector to compare to.
    /// @return true if the vector is equal to the other vector, false otherwise.
    bool operator==(const Vector3 &other) const { return x == other.x && y == other.y && z == other.z; }

    /// @brief Check if the vector is not equal to another vector or a scalar.
    /// @tparam T The type of the vector or scalar to compare to.
    /// @param other The vector or scalar to compare to.
    /// @return true if the vector is not equal to the other vector or scalar, false otherwise.
    template <Vector3Convertible T> bool operator!=(const T &other) const { return !(*this == other); }

    /// @brief Check if the vector is not equal to another vector.
    /// @param other The vector to compare to.
    /// @return true if the vector is not equal to the other vector, false otherwise.
    bool operator!=(const Vector3 &other) const { return !(*this == other); }
};
} // namespace Engine::Math
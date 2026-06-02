#pragma once

#include <concepts>
#include <fmt/format.h>
#include <type_traits>
#include <utility>

namespace Engine::Math {
/// @struct Quaternion
/// @brief A simple quaternion struct with x, y, z, and w components.

template <typename T>
concept QuaternionConvertible = requires(T a) {
    { a.x } -> std::convertible_to<float>;
    { a.y } -> std::convertible_to<float>;
    { a.z } -> std::convertible_to<float>;
    { a.w } -> std::convertible_to<float>;
};

class Quaternion {
  public:
    float x, y, z, w;
    Quaternion() : x(0), y(0), z(0), w(1) {}
    Quaternion(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

    /// @brief Construct a Quaternion from any type that has x, y, z, and w members that are convertible to float.
    /// @tparam T The type of the quaternion to convert from. It should have x, y, z, and w members that are
    /// convertible to float.
    /// @param q The quaternion to convert from.
    /// @return The constructed Quaternion.
    template <QuaternionConvertible T>
    requires(!std::same_as<std::decay_t<T>, Quaternion>)
    Quaternion(const T &q)
        : x(static_cast<float>(q.x)), y(static_cast<float>(q.y)), z(static_cast<float>(q.z)), w(static_cast<float>(q.w))
    {
    }

    /// @brief Convert a Quaternion to any type that has x, y, z, and w members that are convertible to float.
    /// @tparam T The type of the quaternion to convert to. It should have x, y, z, and w members that are
    /// convertible to float.
    /// @return The converted quaternion.
    template <QuaternionConvertible T>
    requires(!std::same_as<std::decay_t<T>, Quaternion>)
    operator T() const
    {
        return T{x, y, z, w};
    }

    /// @brief Multiply the quaternion by another quaternion.
    /// @tparam T The type of the quaternion to multiply by. It should have x, y, z, and w members that are convertible
    /// to float.
    /// @param other The quaternion to multiply by.
    /// @return The resulting quaternion.
    template <QuaternionConvertible T> Quaternion operator*(const T &other) const
    {
        return Quaternion(w * static_cast<float>(other.x) + x * static_cast<float>(other.w) +
                              y * static_cast<float>(other.z) - z * static_cast<float>(other.y),
                          w * static_cast<float>(other.y) - x * static_cast<float>(other.z) +
                              y * static_cast<float>(other.w) + z * static_cast<float>(other.x),
                          w * static_cast<float>(other.z) + x * static_cast<float>(other.y) -
                              y * static_cast<float>(other.x) + z * static_cast<float>(other.w),
                          w * static_cast<float>(other.w) - x * static_cast<float>(other.x) -
                              y * static_cast<float>(other.y) - z * static_cast<float>(other.z));
    }

    /// @brief Multiply the quaternion by a scalar.
    /// @param scalar The scalar to multiply by.
    /// @return The resulting quaternion.
    Quaternion operator*(float scalar) const { return Quaternion(x * scalar, y * scalar, z * scalar, w * scalar); }

    /// @brief Divide the quaternion by another quaternion.
    /// @tparam T The type of the quaternion to divide by. It should have x, y, z, and w members that are convertible to
    /// float.
    /// @param other The quaternion to divide by.
    /// @return The resulting quaternion.
    template <QuaternionConvertible T> Quaternion operator/(const T &other) const
    {
        float invLengthSq = 1.0f / (static_cast<float>(other.x) * static_cast<float>(other.x) +
                                    static_cast<float>(other.y) * static_cast<float>(other.y) +
                                    static_cast<float>(other.z) * static_cast<float>(other.z) +
                                    static_cast<float>(other.w) * static_cast<float>(other.w));
        return Quaternion(w * static_cast<float>(other.x) - x * static_cast<float>(other.w) -
                              y * static_cast<float>(other.z) + z * static_cast<float>(other.y),
                          w * static_cast<float>(other.y) + x * static_cast<float>(other.z) -
                              y * static_cast<float>(other.w) - z * static_cast<float>(other.x),
                          w * static_cast<float>(other.z) - x * static_cast<float>(other.y) +
                              y * static_cast<float>(other.x) - z * static_cast<float>(other.w),
                          w * static_cast<float>(other.w) + x * static_cast<float>(other.x) +
                              y * static_cast<float>(other.y) + z * static_cast<float>(other.z)) *
               invLengthSq;
    }

    /// @brief Divide the quaternion by a scalar.
    /// @param scalar The scalar to divide by.
    /// @return The resulting quaternion.
    Quaternion operator/(float scalar) const { return Quaternion(x / scalar, y / scalar, z / scalar, w / scalar); }

    /// @brief Add another quaternion to the quaternion.
    /// @tparam T The type of the quaternion to add. It should have x, y, z, and w members that are convertible to
    /// float.
    /// @param other The quaternion to add.
    /// @return The resulting quaternion.
    template <QuaternionConvertible T> Quaternion operator+(const T &other) const
    {
        return Quaternion(x + static_cast<float>(other.x), y + static_cast<float>(other.y),
                          z + static_cast<float>(other.z), w + static_cast<float>(other.w));
    }

    /// @brief Add a scalar to the quaternion.
    /// @param scalar The scalar to add.
    /// @return The resulting quaternion.
    Quaternion operator+(float scalar) const { return Quaternion(x + scalar, y + scalar, z + scalar, w + scalar); }

    /// @brief Subtract another quaternion from the quaternion.
    /// @tparam T The type of the quaternion to subtract. It should have x, y, z, and w members that are convertible to
    /// float.
    /// @param other The quaternion to subtract.
    /// @return The resulting quaternion.
    template <QuaternionConvertible T> Quaternion operator-(const T &other) const
    {
        return Quaternion(x - static_cast<float>(other.x), y - static_cast<float>(other.y),
                          z - static_cast<float>(other.z), w - static_cast<float>(other.w));
    }

    /// @brief Subtract a scalar from the quaternion.
    /// @param scalar The scalar to subtract.
    /// @return The resulting quaternion.
    Quaternion operator-(float scalar) const { return Quaternion(x - scalar, y - scalar, z - scalar, w - scalar); }

    /// @brief Add another quaternion to the quaternion and assign the result to the quaternion.
    /// @tparam T The type of the quaternion to add. It should have x, y, z, and w members that are convertible to
    /// float.
    /// @param other The quaternion to add.
    /// @return The resulting quaternion.
    template <QuaternionConvertible T> Quaternion &operator+=(const T &other)
    {
        x += static_cast<float>(other.x);
        y += static_cast<float>(other.y);
        z += static_cast<float>(other.z);
        w += static_cast<float>(other.w);
        return *this;
    }

    /// @brief Add a scalar to the quaternion and assign the result to the quaternion.
    /// @param scalar The scalar to add.
    /// @return The resulting quaternion.
    Quaternion operator+=(float scalar)
    {
        x += scalar;
        y += scalar;
        z += scalar;
        w += scalar;
        return *this;
    }

    /// @brief Subtract another quaternion from the quaternion and assign the result to the quaternion.
    /// @tparam T The type of the quaternion to subtract. It should have x, y, z, and w members that are convertible to
    /// float.
    /// @param other The quaternion to subtract.
    /// @return The resulting quaternion.
    template <QuaternionConvertible T> Quaternion &operator-=(const T &other)
    {
        x -= static_cast<float>(other.x);
        y -= static_cast<float>(other.y);
        z -= static_cast<float>(other.z);
        w -= static_cast<float>(other.w);
        return *this;
    }

    /// @brief Subtract a scalar from the quaternion and assign the result to the quaternion.
    /// @param scalar The scalar to subtract.
    /// @return The resulting quaternion.
    Quaternion operator-=(float scalar)
    {
        x -= scalar;
        y -= scalar;
        z -= scalar;
        w -= scalar;
        return *this;
    }

    /// @brief Multiply the quaternion by another quaternion and assign the result to the quaternion.
    /// @tparam T The type of the quaternion to multiply by. It should have x, y, z, and w members that are convertible
    /// to float.
    /// @param other The quaternion to multiply by.
    /// @return The resulting quaternion.
    template <QuaternionConvertible T> Quaternion &operator*=(const T &other)
    {
        float newX = w * static_cast<float>(other.x) + x * static_cast<float>(other.w) +
                     y * static_cast<float>(other.z) - z * static_cast<float>(other.y);
        float newY = w * static_cast<float>(other.y) - x * static_cast<float>(other.z) +
                     y * static_cast<float>(other.w) + z * static_cast<float>(other.x);
        float newZ = w * static_cast<float>(other.z) + x * static_cast<float>(other.y) -
                     y * static_cast<float>(other.x) + z * static_cast<float>(other.w);
        float newW = w * static_cast<float>(other.w) - x * static_cast<float>(other.x) -
                     y * static_cast<float>(other.y) - z * static_cast<float>(other.z);
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
        return *this;
    }

    /// @brief Multiply the quaternion by a scalar and assign the result to the quaternion.
    /// @param scalar The scalar to multiply by.
    /// @return The resulting quaternion.
    Quaternion operator*=(float scalar)
    {
        x *= scalar;
        y *= scalar;
        z *= scalar;
        w *= scalar;
        return *this;
    }

    /// @brief Divide the quaternion by another quaternion and assign the result to the quaternion.
    /// @tparam T The type of the quaternion to divide by. It should have x, y, z, and w members that are convertible to
    /// float.
    /// @param other The quaternion to divide by.
    /// @return The resulting quaternion.
    template <QuaternionConvertible T> Quaternion &operator/=(const T &other)
    {
        float invLengthSq = 1.0f / (static_cast<float>(other.x) * static_cast<float>(other.x) +
                                    static_cast<float>(other.y) * static_cast<float>(other.y) +
                                    static_cast<float>(other.z) * static_cast<float>(other.z) +
                                    static_cast<float>(other.w) * static_cast<float>(other.w));
        float newX = w * static_cast<float>(other.x) - x * static_cast<float>(other.w) -
                     y * static_cast<float>(other.z) + z * static_cast<float>(other.y);
        float newY = w * static_cast<float>(other.y) + x * static_cast<float>(other.z) -
                     y * static_cast<float>(other.w) - z * static_cast<float>(other.x);
        float newZ = w * static_cast<float>(other.z) - x * static_cast<float>(other.y) +
                     y * static_cast<float>(other.x) - z * static_cast<float>(other.w);
        float newW = w * static_cast<float>(other.w) + x * static_cast<float>(other.x) +
                     y * static_cast<float>(other.y) + z * static_cast<float>(other.z);
        x = newX * invLengthSq;
        y = newY * invLengthSq;
        z = newZ * invLengthSq;
        w = newW * invLengthSq;
        return *this;
    }

    /// @brief Divide the quaternion by a scalar and assign the result to the quaternion.
    /// @param scalar The scalar to divide by.
    /// @return The resulting quaternion.
    Quaternion operator/=(float scalar)
    {
        x /= scalar;
        y /= scalar;
        z /= scalar;
        w /= scalar;
        return *this;
    }

    /// @brief Check if the quaternion is equal to another quaternion.
    /// @tparam T The type of the quaternion to compare to. It should have x, y, z, and w members that are convertible
    /// to float.
    /// @param other The quaternion or scalar to compare to.
    /// @return True if the quaternion is equal to the other quaternion or scalar, false otherwise.
    template <QuaternionConvertible T> bool operator==(const T &other) const
    {
        return x == static_cast<float>(other.x) && y == static_cast<float>(other.y) &&
               z == static_cast<float>(other.z) && w == static_cast<float>(other.w);
    }

    /// @brief Check if the quaternion is not equal to another quaternion.
    /// @tparam T The type of the quaternion to compare to. It should have x, y, z, and w members that are convertible
    /// to float.
    /// @param other The quaternion or scalar to compare to.
    /// @return True if the quaternion is not equal to the other quaternion or scalar, false otherwise.
    template <QuaternionConvertible T> bool operator!=(const T &other) const { return !(*this == other); }
};
} // namespace Engine::Math
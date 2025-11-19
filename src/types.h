#pragma once
#include <cstdint>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/euler_angles.hpp>
#include <glm/gtx/transform.hpp>

using i8 = int8_t;
using i16 = int16_t;
using i32 = int32_t;
using i64 = int64_t;
using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;
using f32 = float;
using f64 = double;
using usize = size_t;
using vec2 = glm::vec2;
using vec3 = glm::vec3;
using vec4 = glm::vec4;
using mat3 = glm::mat3;
using mat4 = glm::mat4;

#define IS_DEBUG 1
#if IS_DEBUG
    /*if (sizeof(#__VA_ARGS__) > 1) \
                    std::cerr << "\nMessage: " << __VA_ARGS__; \*/
    #define dassert(cond) \
        do { \
            if (!(cond)) { \
                std::cerr << "Assertion failed: " << #cond \
                        << "\nFile: " << __FILE__ \
                        << "\nLine: " << __LINE__ << std::endl; \
                std::abort(); \
            } \
        } while (0)
#else
    #define dassert(cond) ((void)0)
#endif

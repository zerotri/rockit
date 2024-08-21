#pragma once
#include <cmath>
#include <rockit/math/vec2.h>
#define SELFREF auto&& self = *this;

template<typename T, typename FloatingPointType>
T Lerp(T a, T b, FloatingPointType t) { return a + (b - a) * t; }

template<typename T>
T Min(T a, T b) { return (a < b) ? a : b; };

template<typename T>
T Max(T a, T b) { return (a > b) ? a : b; };
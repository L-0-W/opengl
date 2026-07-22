//
// Created by low on 7/21/26.
//

#pragma once
#include <array>

class Color {
public:
    constexpr Color(float r, float g, float b, float a = 1.0) : r(r), g(g), b(b), a(a) {};

    static constexpr Color BLACK() { return {0.0f, 0.0f, 0.0f}; }
    static constexpr Color RED() { return {1.0f, 0.0f, 0.0f}; }
    static constexpr Color BLUE() { return {0.0f, 0.0f, 1.0f}; }
    static constexpr Color GREEN() { return {0.0f, 1.0f, 0.0f}; }

    [[nodiscard]] std::array<float, 4> rgba() const;
private:
    float r, g, b, a;
};



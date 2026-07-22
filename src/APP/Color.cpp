//
// Created by low on 7/21/26.
//

#include "Color.h"


std::array<float, 4> Color::rgba() const
{
    return std::array<float, 4>{r, g, b, a};
}

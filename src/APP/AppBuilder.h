//
// Created by low on 7/20/26.
//

#pragma once
#include <functional>
#include <string_view>

#include "Color.h"
#include "Commands.h"
#include "../ENGINE/Core.hpp"

class AppBuilder
{
public:
    AppBuilder() = default;
    ~AppBuilder() = default;

    AppBuilder set_window(const std::string &name, int width, int height, const Color &color);
    AppBuilder add_startup_system(std::function<void (Commands&)> func);
    AppBuilder add_system(std::function<void (Commands&)> func);

     void run();
private:
    Core core;
    World world;
    Commands commands;
};



//
// Created by low on 7/20/26.
//

#include "./AppBuilder.h"
#include <print>

#include "EventQueue.h"
#include "../ENGINE/Core.hpp"
#include "../ENGINE/Window.hpp"


AppBuilder AppBuilder::set_window(const std::string &name, const int width, const int height, const Color &color)
{
    this->core.window.set_name(name);
    this->core.window.set_dimensions(width, height);

    this->core.window.set_color(color);
    return *this;
}

void AppBuilder::run()
{

    world.insert_resource(EventQueue<EVENTS::ChangeColorEvent>{});

    while (!glfwWindowShouldClose(this->core.window.getRawWindow()))
    {
        this->core.clear();

        this->commands.apply(this->world);

        for (const auto& color_events = world.get_resource<EventQueue<EVENTS::ChangeColorEvent>>(); const auto&[new_color] : color_events.read())
        {
            this->core.window.set_color(new_color);
        }

        this->core.swap();
    }
}

AppBuilder AppBuilder::add_startup_system(std::function<void(Commands&)> func)
{
    func(this->commands);
    return *this;
}

AppBuilder AppBuilder::add_system(std::function<void(Commands &)> func)
{
    func(this->commands);
    return *this;
}

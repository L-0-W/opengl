#pragma once

#include <string>
#include <GLFW/glfw3.h>

#include "APP/Color.h"


class Window
    {
        public:
            Window();
            Window(int width, int height, std::string title, const Color color);
            ~Window() = default;

            void swapBuffers() const;
            [[nodiscard]] GLFWwindow* getRawWindow() const;

            void set_name(const std::string &name);
            void set_dimensions(int width, int height);
            void set_color(const Color &color);

            [[nodiscard]] std::string_view get_name() const noexcept;
            [[nodiscard]] Color get_color() const noexcept;
        private:
            GLFWwindow* rawWindow;

            static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
            static bool initGLFW();

            int WIDTH = 800;
            int HEIGHT = 600;

            Color COLOR = Color::BLACK();

            std::string TITLE = "opengl";
    };

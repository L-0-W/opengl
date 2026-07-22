#include "./Window.hpp"
#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <print>

void Window::framebuffer_size_callback(GLFWwindow* window, const int width, const int height)
{
    glViewport(0, 0, width, height);
}

bool Window::initGLFW()
{
    if(!glfwInit())
    {
        std::println("NÂO FOI POSSIVEL INICAR GLFW");
        return false;
    }    

    return true;
}

Window::Window()
{
    initGLFW();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    rawWindow = glfwCreateWindow(this->WIDTH, this->HEIGHT, this->TITLE.c_str(), nullptr, nullptr);

    if (rawWindow == nullptr)
    {
        std::println("Failed to create GLFW window");
        glfwTerminate();
    }
    glfwMakeContextCurrent(rawWindow);
    glfwSetFramebufferSizeCallback(rawWindow, framebuffer_size_callback);
};

Window::Window(const int width, const int height, std::string title, const Color color)
: WIDTH(width), HEIGHT(height), TITLE(std::move(title)), COLOR(color)
{
    initGLFW();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    this->rawWindow = glfwCreateWindow(this->WIDTH, this->HEIGHT, this->TITLE.c_str(), nullptr, nullptr);

    if (this->rawWindow == nullptr)
    {
        std::println("Failed to create GLFW window");
        glfwTerminate();
    }
    glfwMakeContextCurrent(this->rawWindow);
    glfwSetFramebufferSizeCallback(this->rawWindow, framebuffer_size_callback);
};

void Window::swapBuffers() const
{
    glfwSwapBuffers(this->rawWindow);
}

GLFWwindow* Window::getRawWindow() const
{
   return this->rawWindow;
}


void Window::set_name(const std::string &name)
{
    TITLE = name;

    glfwSetWindowTitle(rawWindow, TITLE.c_str());
}

void Window::set_color(const Color &color)
{
    COLOR = color;
}

void Window::set_dimensions(const int width, const int height)
{
    WIDTH = width;
    HEIGHT = height;

    glfwSetWindowSize(rawWindow, WIDTH, HEIGHT);
}

std::string_view Window::get_name() const noexcept
{
    return TITLE;
}

Color Window::get_color() const noexcept
{
        return COLOR;
}
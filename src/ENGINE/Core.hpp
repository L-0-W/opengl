#pragma  once
#include "./Keyboard.hpp"
#include "./Window.hpp"
#include "./Shader.hpp"
#include "./Camera.hpp"
#include "./Mouse.hpp"
#include <GLFW/glfw3.h>

    class Core
    {
        public:
            Core(Window window, Keyboard keyboard, Mouse mouse, Camera camera);
            Core();
            ~Core() = default;

            void draw();
            void clear();
            void swap();

            void processInput();

            float deltatime, lastframe = 0.0f;

            Window window;
            Keyboard keyboard;
            Mouse mouse;
            Camera camera;

            void configureVertex();
        private:
            static bool initGLAD();
            static void destroy();

            unsigned int VBO;
            unsigned int VAO;
            unsigned int ligthVAO;
            unsigned int EBO;
    };

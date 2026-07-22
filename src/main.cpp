#include "./ENGINE/ENGINE.hpp"
#include "ENGINE/Mesh.hpp"
#include "ENGINE/Shader.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/trigonometric.hpp"
#include <array>
#include <cmath>
#include <format>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "APP/AppBuilder.h"
#include "APP/Color.h"
#include "ENGINE/Model.hpp"


// int main()
// {
//
//     Shader shader{};
//     Shader lightShader;
//
//     auto& core  = Core::getInstace();
//
//     shader.ourShader("vertex.vert", "fragment.frag");
//     lightShader.ourShader("vertex.vert", "fragmentLight.frag");
//
//
//     auto sharedShader = std::make_shared<Shader>(shader);
//     auto sharedLightShader = std::make_shared<Shader>(lightShader);
//
//     auto cube1 = Mesh::TRIANGLE(glm::vec3(0.0f, 0.0f, -10.0f), sharedShader);
//     auto cube2 = Mesh::TRIANGLE(glm::vec3(0.0f, 10.0f, -10.0f), sharedShader);
//     auto cube3 = Mesh::TRIANGLE(glm::vec3(-10.0f, 0.0f, -10.0f), sharedShader);
//
//     auto sol = Mesh::TRIANGLE(glm::vec3(0.0f, 0.0f, 0.0f), std::make_shared<Shader>(lightShader));
//
//     double ypos, xpos;
//     int width, height;
//
//
//
//     cube1.addTexture("diffuseMap.png", "texture_diffuse");
//     cube1.addTexture("specularMap.png", "texture_specular");
//     cube1.addTexture("matrixEmission.jpg", "texture_emission");
//
//     cube2.addTexture("diffuseMap.png", "texture_diffuse");
//     cube2.addTexture("specularMap.png", "texture_specular");
//     cube2.addTexture("matrixEmission.jpg", "texture_emission");
//
//     cube3.addTexture("diffuseMap.png", "texture_diffuse");
//     cube3.addTexture("specularMap.png", "texture_specular");
//     cube3.addTexture("matrixEmission.jpg", "texture_emission");
//
//     Model backpack{"./ak/ak.obj", sharedShader};
//
//
//     glfwSetInputMode(core.window.getRawWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
//     glfwSetCursorPosCallback(core.window.getRawWindow(), core.mouse.mouse_callback);
//
//
//     std::vector<Mesh> lights{};
//
//     lights.emplace_back(Mesh::TRIANGLE(glm::vec3(1.0f, 1.0f, -2.0f), sharedLightShader));
//     lights.emplace_back(Mesh::TRIANGLE(glm::vec3(0.6f, 0.0f, 1.0f), sharedLightShader));
//     lights.emplace_back(Mesh::TRIANGLE(glm::vec3(0.0f, 0.0f, -0.5f), sharedLightShader));
//
//     sol.pos = glm::vec3(0.0f, 100.0f, 0.0f);
//
//     while(!glfwWindowShouldClose(core.window.getRawWindow()))
//     {
//         shader.use();
//         core.clear();
//         core.processInput();
//
//         glfwGetCursorPos(core.window.getRawWindow(), &xpos, &ypos);
//         glfwGetWindowSize(core.window.getRawWindow(), &width, &height);
//
//         core.camera.update();
//         glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)width / height, 0.1f, 100.0f);
//
//
//         Generic viewValue = core.camera.view;
//         Generic projectionValue = projection;
//
//
//         Generic colorValue = std::array<float, 3>{1.0, 0.5, 1.0};
//         Generic lightColorValue = std::array<float, 3>{1.0, 1.0, 1.0};
//         Generic cameraPosValue = std::array<float, 3>{core.camera.cameraPos.x, core.camera.cameraPos.y, core.camera.cameraPos.z};
//
//         Generic ambientMaterialColor = std::array<float, 3>{0.0215f, 0.1745f, 0.0215f};
//         Generic shininessMaterialColor = float{32.0f};
//
//         glm::vec3 lightColor;
//         glm::vec3 ambientLight;
//
//         lightColor.x = sin(glfwGetTime() * 2.0f);
//         lightColor.y = sin(glfwGetTime() * 0.7f);
//         lightColor.z = sin(glfwGetTime() * 1.3f);
//
//         lightColor = lightColor * glm::vec3(0.5f);
//         ambientLight = lightColor * glm::vec3(0.2f);
//
//         Generic diffuseLightColor = std::array<float, 3>{0.5f, 0.5f, 0.5f};
//         Generic ambientLightColor = std::array<float, 3>{0.1f, 0.1f, 0.1f};
//         Generic specularLightColor = std::array<float, 3>{1.0f, 1.f, 1.0f};
//
//
//         shader.use();
//
//         shader.addUniform(viewValue, "view");
//         shader.addUniform(projectionValue, "projection");
//         shader.addUniform(cameraPosValue, "viewPos");
//
//
//         shader.addUniform(ambientMaterialColor, "material.ambient");
//         shader.addUniform(shininessMaterialColor, "material.shininess");
//
//         glm::vec3 lightDirection = glm::vec3(0.0f, 0.0f, 0.0f) - sol.pos;
//         Generic lightSourceValue = std::array<float, 3>{lightDirection.x, lightDirection.y, lightDirection.z};
//
//         shader.addUniform(lightSourceValue, "dirLight.direction");
//         shader.addUniform(ambientLightColor, "dirLight.ambient");
//         shader.addUniform(diffuseLightColor, "dirLight.diffuse");
//         shader.addUniform(specularLightColor, "dirLight.specular");
//
//         Generic flashlightCutoffValue{glm::cos(glm::radians(10.5f))};
//         Generic flashlightOuterCutoffValue{glm::cos(glm::radians(12.5f))};
//         Generic flashlightPositionValue = std::array<float,3>{core.camera.cameraPos.x, core.camera.cameraPos.y, core.camera.cameraPos.z};
//         Generic flashlightDirectionValue = std::array<float,3>{core.camera.cameraFront.x, core.camera.cameraFront.y, core.camera.cameraFront.z};
//
//         Generic constantSpot{1.0f};
//         Generic linearSpot{0.007f};
//         Generic quadraticSpot{0.017f};
//
//         shader.addUniform(flashlightPositionValue, "spotLight.position");
//         shader.addUniform(flashlightDirectionValue, "spotLight.direction");
//         shader.addUniform(flashlightCutoffValue, "spotLight.cutoff");
//         shader.addUniform(flashlightOuterCutoffValue, "spotLight.outerCutOff");
//
//         shader.addUniform(ambientLightColor, "spotLight.ambient");
//         shader.addUniform(diffuseLightColor, "spotLight.diffuse");
//         shader.addUniform(specularLightColor, "spotLight.specular");
//
//         shader.addUniform(constantSpot, "spotLight.constant");
//         shader.addUniform(linearSpot, "spotLight.linear");
//         shader.addUniform(quadraticSpot, "spotLight.quadratic");
//
//         Generic constant{1.0f};
//         Generic linear{0.007f};
//         Generic quadratic{0.017f};
//
//         Generic diffuseLightColorPoint = std::array<float, 3>{1.0f, 1.0f, 1.0f};
//         Generic ambientLightColorPoint = std::array<float, 3>{0.1f, 0.1f, 0.1f};
//         Generic specularLightColorPoint = std::array<float, 3>{1.0f, 1.0f, 1.0f};
//
//         int i = 0;
//         while(i < lights.size())
//         {
//             Generic lightSourceValuePoint = std::array<float, 3>{lights[i].pos.x, lights[i].pos.y, lights[i].pos.z};
//
//             auto pos = std::format("pointLights[{}].position", i);
//             shader.addUniform(lightSourceValuePoint, pos);
//
//             auto cons = std::format("pointLights[{}].constant", i);
//             auto lin = std::format("pointLights[{}].linear", i);
//             auto qua = std::format("pointLights[{}].quadratic", i);
//
//             shader.addUniform(constant, cons);
//             shader.addUniform(linear, lin);
//             shader.addUniform(quadratic, qua);
//
//
//             auto amb = std::format("pointLights[{}].ambient", i);
//             auto diff = std::format("pointLights[{}].diffuse", i);
//             auto spec = std::format("pointLights[{}].specular", i);
//
//             shader.addUniform(ambientLightColorPoint, amb);
//             shader.addUniform(diffuseLightColorPoint, diff);
//             shader.addUniform(specularLightColorPoint, spec);
//
//
//             auto lightC = std::format("pointLights[{}].lightColor", i);
//
//             Generic lightPointColor = std::array<float, 3>{lights[i].pos.r, lights[i].pos.g, lights[i].pos.g};
//             shader.addUniform(lightPointColor, lightC);
//
//             lightShader.addUniform(lightPointColor, "lightCubeColor");
//
//             lights[i].Draw();
//
//             lightShader.sendUniform();
//             i++;
//         }
//
//         backpack.Draw();
//
//         cube1.Draw();
//         cube2.Draw();
//         cube3.Draw();
//
//         sol.Draw();
//
//
//         lightShader.use();
//         lightShader.addUniform(viewValue, "view");
//         lightShader.addUniform(projectionValue, "projection");
//
//         shader.sendUniform();
//         core.swap();
//     }
//
//
//     return 0;
// }


void start_system(Commands &cmd)
{
    cmd.send_event(EVENTS::ChangeColorEvent{Color::GREEN()});
}

void loop_system(Commands &cmd)
{
    cmd.send_event(EVENTS::ChangeColorEvent{Color{0.25, 0.15, 0.92, 1.0}});
}

int main()
{
    AppBuilder app1{};

    app1
        .set_window("Teste", 900, 900, Color::RED())
        .add_startup_system(start_system)
        .add_system(loop_system)
        .run();

    return 0;
}
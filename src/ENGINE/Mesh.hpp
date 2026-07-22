
#pragma  once
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float3.hpp"
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "Shader.hpp"


enum AXIS {
        X,
        Y,
        Z,
    };

    struct Vertex {
        glm::vec3 Position;
        glm::vec3 Normals;
        glm::vec2 TexCoords;
    };

    struct Texture {
        unsigned int id;
        std::string type;
        std::string path;
    };

    class Mesh {
        public:
            std::vector<Vertex> vertices;
            std::vector<unsigned int> indices;
            std::vector<Texture> textures;



            glm::mat4 transform;
            glm::vec3 pos;
            glm::vec3 color;


            Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, glm::vec3 pos, std::shared_ptr<Shader> program);
            Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures, std::shared_ptr<Shader> program);

            Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures);

            static Mesh TRIANGLE(glm::vec3 pos, std::shared_ptr<Shader> program);

            void addTexture(std::string texture_path, std::string type);

//            void tranlate();
            void scale(glm::vec3 scaleVec);
            void rotate(float angle, AXIS axis);
            void setShaderProgram(std::shared_ptr<Shader> program) ;
            [[nodiscard]] std::shared_ptr<Shader> getShaderProgram() const;

            void Draw();

            ~Mesh() = default;
        private:
            unsigned int VAO, VBO, EBO;
            std::shared_ptr<Shader> shaderProgram = nullptr;

            glm::vec3 axis = glm::vec3(0.0f);

            void setupMesh();
    };

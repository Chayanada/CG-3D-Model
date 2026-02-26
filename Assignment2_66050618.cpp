#undef GLFW_DLL
#include <iostream>
#include <stdio.h>
#include <string>
#include <string.h>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <vector>
#include <cmath>

#include "Libs/Shader.h"
#include "Libs/Window.h"
#include "Libs/Mesh.h"

#include "Libs/stb_image.h"

const GLint WIDTH = 800, HEIGHT = 600;

Window mainWindow;
std::vector<Mesh*> meshList;
std::vector<Shader*> shaderList;

// light mesh
Mesh* light = nullptr;

// Room meshes
Mesh *floorMesh = nullptr, *backWall = nullptr, *leftWall = nullptr;

// Object meshes
Mesh *toiletMesh = nullptr, *vanityMesh = nullptr, *bathMesh = nullptr, *mirrorMesh = nullptr, *braussetMesh = nullptr, *pedMesh = nullptr, *soapMesh = nullptr,
     *rugMesh = nullptr, *tissueMesh = nullptr, *binMesh = nullptr;

// Textures
GLuint textureFloor;
GLuint textureWall;
GLuint textureDefault;
GLuint textureWall2;
GLuint textureWhite1;
GLuint textureToilet;
GLuint texturePed;
GLuint textureRug;

static const char* lightVShader = "Shaders/lightShader.vert";
static const char* lightFShader = "Shaders/lightShader.frag";

float yaw = -127.0f , pitch = -18.0f;

//Vertex/Fragment Shaders
static const char* vShader = "Shaders/shader.vert";
static const char* fShader = "Shaders/shader.frag";

// =================== Create Room (floor + 2 walls) ===================
void createRoom()
{
    unsigned int cuboidIndices[] = {
        0, 1, 2, 0, 2, 3,       // Face 1
        4, 5, 6, 4, 6, 7,       // Face 2
        8, 9, 10, 8, 10, 11,    // Face 3
        12, 13, 14, 12, 14, 15, // Face 4
        16, 17, 18, 16, 18, 19, // Face 5
        20, 21, 22, 20, 22, 23  // Face 6
    };

    // --------- Floor ---------
    GLfloat floorVertices3D[] = {
        //   positions           normals (ชี้ขึ้น)     uv coords
        // Top face (y=0)
        -10.0f, 0.0f,-10.0f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
        10.0f, 0.0f,-10.0f,   0.0f, 1.0f, 0.0f,   5.0f, 0.0f,
        10.0f, 0.0f, 10.0f,   0.0f, 1.0f, 0.0f,   5.0f, 5.0f,
        -10.0f, 0.0f, 10.0f,   0.0f, 1.0f, 0.0f,   0.0f, 5.0f,
        // Bottom face (y=-1, normal ชี้ลง)
        -10.0f,-1.0f,-10.0f,   0.0f,-1.0f, 0.0f,   0.0f, 0.0f,
        10.0f,-1.0f,-10.0f,   0.0f,-1.0f, 0.0f,   5.0f, 0.0f,
        10.0f,-1.0f, 10.0f,   0.0f,-1.0f, 0.0f,   5.0f, 5.0f,
        -10.0f,-1.0f, 10.0f,   0.0f,-1.0f, 0.0f,   0.0f, 5.0f,
        // Front face (z=10, normal ชี้มาข้างหน้า)
        -10.0f, 0.0f, 10.0f,   0.0f, 0.0f, 1.0f,   0.0f, 5.0f,
        10.0f, 0.0f, 10.0f,   0.0f, 0.0f, 1.0f,   5.0f, 5.0f,
        10.0f,-1.0f, 10.0f,   0.0f, 0.0f, 1.0f,   5.0f, 0.0f,
        -10.0f,-1.0f, 10.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,
        // Back face (z=-10, normal ชี้ไปข้างหลัง)
        -10.0f, 0.0f,-10.0f,   0.0f, 0.0f,-1.0f,   0.0f, 5.0f,
        10.0f, 0.0f,-10.0f,   0.0f, 0.0f,-1.0f,   5.0f, 5.0f,
        10.0f,-1.0f,-10.0f,   0.0f, 0.0f,-1.0f,   5.0f, 0.0f,
        -10.0f,-1.0f,-10.0f,   0.0f, 0.0f,-1.0f,   0.0f, 0.0f,
        // Left face (x=-10, normal ชี้ไปซ้าย)
        -10.0f, 0.0f, 10.0f,  -1.0f, 0.0f, 0.0f,   0.0f, 5.0f,
        -10.0f, 0.0f,-10.0f,  -1.0f, 0.0f, 0.0f,   5.0f, 5.0f,
        -10.0f,-1.0f,-10.0f,  -1.0f, 0.0f, 0.0f,   5.0f, 0.0f,
        -10.0f,-1.0f, 10.0f,  -1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
        // Right face (x=10, normal ชี้ไปขวา)
        10.0f, 0.0f, 10.0f,   1.0f, 0.0f, 0.0f,   0.0f, 5.0f,
        10.0f, 0.0f,-10.0f,   1.0f, 0.0f, 0.0f,   5.0f, 5.0f,
        10.0f,-1.0f,-10.0f,   1.0f, 0.0f, 0.0f,   5.0f, 0.0f,
        10.0f,-1.0f, 10.0f,   1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
    };
    floorMesh = new Mesh();
    floorMesh->CreateMesh(floorVertices3D, cuboidIndices, 192, 36);

    // ---------- Back Wall ----------
    GLfloat backWallVertices3D[] = {
        //   positions             normals            uv coords
        // Inner face (z=-10, normal ชี้มาข้างหน้า)
        -10.0f,  -1.0f,-10.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,
        10.0f,  -1.0f,-10.0f,   0.0f, 0.0f, 1.0f,   20.0f, 0.0f,
        10.0f, 20.0f,-10.0f,   0.0f, 0.0f, 1.0f,   20.0f, 20.0f,
        -10.0f, 20.0f,-10.0f,   0.0f, 0.0f, 1.0f,   0.0f, 20.0f,
        // Outer face (z=-11, normal ชี้ไปข้างหลัง)
        -10.0f,  -1.0f,-11.0f,   0.0f, 0.0f,-1.0f,   0.0f, 0.0f,
        10.0f,  -1.0f,-11.0f,   0.0f, 0.0f,-1.0f,   20.0f, 0.0f,
        10.0f, 20.0f,-11.0f,   0.0f, 0.0f,-1.0f,   20.0f, 20.0f,
        -10.0f, 20.0f,-11.0f,   0.0f, 0.0f,-1.0f,   0.0f, 20.0f,
        // Top face (y=15, normal ชี้ขึ้น)
        -10.0f, 20.0f,-10.0f,   0.0f, 1.0f, 0.0f,   0.0f, 20.0f,
        10.0f, 20.0f,-10.0f,   0.0f, 1.0f, 0.0f,   20.0f, 20.0f,
        10.0f, 20.0f,-11.0f,   0.0f, 1.0f, 0.0f,   20.0f, 0.0f,
        -10.0f, 20.0f,-11.0f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
        // Bottom face (y=0, normal ชี้ลง)
        -10.0f,  -1.0f,-10.0f,   0.0f,-1.0f, 0.0f,   0.0f, 20.0f,
        10.0f,  -1.0f,-10.0f,   0.0f,-1.0f, 0.0f,   20.0f, 20.0f,
        10.0f,  -1.0f,-11.0f,   0.0f,-1.0f, 0.0f,   20.0f, 0.0f,
        -10.0f,  -1.0f,-11.0f,   0.0f,-1.0f, 0.0f,   0.0f, 0.0f,
        // Left face (x=-10, normal ชี้ไปซ้าย)
        -10.0f,  -1.0f,-10.0f,  -1.0f, 0.0f, 0.0f,   20.0f, 0.0f,
        -10.0f, 20.0f,-10.0f,  -1.0f, 0.0f, 0.0f,   20.0f, 20.0f,
        -10.0f, 20.0f,-11.0f,  -1.0f, 0.0f, 0.0f,   0.0f, 20.0f,
        -10.0f,  -1.0f,-11.0f,  -1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
        // Right face (x=10, normal ชี้ไปขวา)
        10.0f,  -1.0f,-10.0f,   1.0f, 0.0f, 0.0f,   20.0f, 0.0f,
        10.0f, 20.0f,-10.0f,   1.0f, 0.0f, 0.0f,   20.0f, 20.0f,
        10.0f, 20.0f,-11.0f,   1.0f, 0.0f, 0.0f,   0.0f, 20.0f,
        10.0f,  -1.0f,-11.0f,   1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
        };
    backWall = new Mesh();
    backWall->CreateMesh(backWallVertices3D, cuboidIndices, 192, 36);

    // --------- Left Wall ----------
    GLfloat leftWallVertices3D[] = {
        //   positions             normals            uv coords
        // Inner face (x=-10, normal ชี้ไปขวา)
        -10.0f,  -1.0f,-11.0f,   1.0f, 0.0f, 0.0f,   1.0f, 0.0f,
        -10.0f,  -1.0f, 10.0f,   1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
        -10.0f, 20.0f, 10.0f,   1.0f, 0.0f, 0.0f,   0.0f, 1.0f,
        -10.0f, 20.0f,-11.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,
        // Outer face (x=-11, normal ชี้ไปซ้าย)
        -11.0f,  -1.0f,-11.0f,  -1.0f, 0.0f, 0.0f,   1.0f, 0.0f,
        -11.0f,  -1.0f, 10.0f,  -1.0f, 0.0f, 0.0f,   0.0f, 0.0f,
        -11.0f, 20.0f, 10.0f,  -1.0f, 0.0f, 0.0f,   0.0f, 1.0f,
        -11.0f, 20.0f,-11.0f,  -1.0f, 0.0f, 0.0f,   1.0f, 1.0f,
        // Top face (y=15, normal ชี้ขึ้น)
        -10.0f, 20.0f, 10.0f,   0.0f, 1.0f, 0.0f,   0.0f, 1.0f,
        -11.0f, 20.0f, 10.0f,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f,
        -11.0f, 20.0f,-11.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
        -10.0f, 20.0f,-11.0f,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
        // Bottom face (y=0, normal ชี้ลง)
        -10.0f,  -1.0f, 10.0f,   0.0f,-1.0f, 0.0f,   0.0f, 1.0f,
        -11.0f,  -1.0f, 10.0f,   0.0f,-1.0f, 0.0f,   1.0f, 1.0f,
        -11.0f,  -1.0f,-11.0f,   0.0f,-1.0f, 0.0f,   1.0f, 0.0f,
        -10.0f,  -1.0f,-11.0f,   0.0f,-1.0f, 0.0f,   0.0f, 0.0f,
        // Front face (z=10, normal ชี้มาข้างหน้า)
        -10.0f,  -1.0f, 10.0f,   0.0f, 0.0f, 1.0f,   1.0f, 0.0f,
        -11.0f,  -1.0f, 10.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,
        -11.0f, 20.0f, 10.0f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f,
        -10.0f, 20.0f, 10.0f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,
        // Back face (z=-10, normal ชี้ไปข้างหลัง)
        -10.0f,  -1.0f,-11.0f,   0.0f, 0.0f,-1.0f,   1.0f, 0.0f,
        -11.0f,  -1.0f,-11.0f,   0.0f, 0.0f,-1.0f,   0.0f, 0.0f,
        -11.0f, 20.0f,-11.0f,   0.0f, 0.0f,-1.0f,   0.0f, 1.0f,
        -10.0f, 20.0f,-11.0f,   0.0f, 0.0f,-1.0f,   1.0f, 1.0f,
        };
    leftWall = new Mesh();
    leftWall->CreateMesh(leftWallVertices3D, cuboidIndices, 192, 36);
}


// =================== Load Bathroom Models ===================
void loadBathroomModels()
{
    auto loadObj = [](const char* path) -> Mesh* {
        Mesh* m = new Mesh();
        if (!m->CreateMeshFromOBJ(path)) {
            std::cout << "Failed to load OBJ: " << path << std::endl;
            delete m;
            return nullptr;
        }
        return m;
    };

    // models
    toiletMesh = loadObj("Models/Toilet_V2.obj");          
    vanityMesh = loadObj("Models/vanity cabinet.obj");
    bathMesh   = loadObj("Models/standard bath.obj");
    mirrorMesh = loadObj("Models/mirror1.obj");
    braussetMesh   = loadObj("Models/brausset.obj");
    pedMesh        = loadObj("Models/ped.obj");
    soapMesh       = loadObj("Models/soap.obj");
    rugMesh       = loadObj("Models/rug.obj");
    tissueMesh       = loadObj("Models/TissueBox.obj");
    binMesh       = loadObj("Models/Bin.obj");

    // Light proxy
    light = loadObj("Models/cube.obj");
}


// =================== Textures ===================
GLuint loadTexture(const char* path)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int w, h, ch;
    stbi_set_flip_vertically_on_load(0); 
    unsigned char* data = stbi_load(path, &w, &h, &ch, 0);

    if (data) {
        GLenum fmt = (ch == 4) ? GL_RGBA : (ch == 3) ? GL_RGB : GL_RED;
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, fmt, w, h, 0, fmt, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        stbi_image_free(data);
        std::cout << "Loaded texture successfully: " << path << std::endl;
    } else {
        std::cout << "Failed to load texture: " << path << std::endl;
    }

    return textureID;
}

// ------------Load All Textures ------------
void loadAllTextures()
{
    std::cout << "--- Loading All Textures ---" << std::endl;

    textureFloor = loadTexture("Textures/floor3.jpg");
    textureWall  = loadTexture("Textures/floor1.jpeg"); 
    textureWall2  = loadTexture("Textures/floor2.jpg");
    textureWhite1  = loadTexture("Textures/white2.jpg");
    textureRug  = loadTexture("Textures/rug.png");
    texturePed = loadTexture("Textures/ped.png");
}


// =================== Shaders ===================
void CreateShaders()
{
    Shader* shader1 = new Shader();
    shader1->CreateFromFiles(vShader, fShader);
    shaderList.push_back(shader1);

    Shader* shader2 = new Shader();
    shader2->CreateFromFiles(lightVShader, lightFShader);
    shaderList.push_back(shader2);
}


// =================== Mouse Look ===================
void checkMouse()
{
    double mouseX, mouseY;
    glfwGetCursorPos(mainWindow.getWindow(), &mouseX, &mouseY);

    static double lastX = mouseX;
    static double lastY = mouseY;

    float xOffset = static_cast<float>(mouseX - lastX);
    float yOffset = static_cast<float>(lastY - mouseY);

    lastX = mouseX;
    lastY = mouseY;

    const float sensitivity = 0.15f;
    xOffset *= sensitivity;
    yOffset *= sensitivity;

    yaw   += xOffset;
    pitch += yOffset;

    if (pitch > 89.0f)  pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;
}

// =================== MAIN ===================
int main()
{
    mainWindow = Window(WIDTH, HEIGHT, 3, 3);
    mainWindow.initialise();

    glEnable(GL_DEPTH_TEST);

    createRoom();
    loadBathroomModels();
    loadAllTextures();
    CreateShaders();

    glm::mat4 projection = glm::perspective(glm::radians(45.0f),
        (GLfloat)mainWindow.getBufferWidth() / (GLfloat)mainWindow.getBufferHeight(),
        0.1f, 500.0f);

    // Camera
    glm::vec3 cameraPos = glm::vec3(20.0f, 18.0f, 30.0f);
    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

    glm::vec3 cameraDirection = glm::normalize(glm::vec3(0.0f,0.0f,-1.0f));
    glm::vec3 cameraRight = glm::normalize(glm::cross(cameraDirection, up));
    glm::vec3 cameraUp = glm::normalize(glm::cross(cameraRight, cameraDirection));

    GLuint uniformModel = 0, uniformView = 0, uniformProjection = 0;

    float deltaTime = 0.0f, lastTime = 0.0f;

    // Simple white light
    glm::vec3 lightColour = glm::vec3(1.0f);
    glm::vec3 lightPos = glm::vec3(0.0f, 22.0f, 0.0f);


    // --------- Main loop ----------
    while (!mainWindow.getShouldClose())
    {
        float currentTime = static_cast<float>(glfwGetTime());
        deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        glfwPollEvents();
        checkMouse();

        // Update camera from yaw/pitch
        glm::vec3 dir;
        dir.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        dir.y = sin(glm::radians(pitch));
        dir.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        cameraDirection = glm::normalize(dir);

        // WASD
        const float speed = 20.0f;
        if (glfwGetKey(mainWindow.getWindow(), GLFW_KEY_W) == GLFW_PRESS)
            cameraPos += cameraDirection * speed * deltaTime;
        if (glfwGetKey(mainWindow.getWindow(), GLFW_KEY_S) == GLFW_PRESS)
            cameraPos -= cameraDirection * speed * deltaTime;
        if (glfwGetKey(mainWindow.getWindow(), GLFW_KEY_A) == GLFW_PRESS)
            cameraPos -= cameraRight * speed * deltaTime;
        if (glfwGetKey(mainWindow.getWindow(), GLFW_KEY_D) == GLFW_PRESS)
            cameraPos += cameraRight * speed * deltaTime;

        cameraRight = glm::normalize(glm::cross(cameraDirection, up));
        cameraUp    = glm::normalize(glm::cross(cameraRight, cameraDirection));

        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraDirection, cameraUp);

        glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // --------- Use main shader ---------
        shaderList[0]->UseShader();
        uniformModel      = shaderList[0]->GetUniformLocation("model");
        uniformView       = shaderList[0]->GetUniformLocation("view");
        uniformProjection = shaderList[0]->GetUniformLocation("projection");

        glUniformMatrix4fv(uniformView, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
        glUniform3fv(shaderList[0]->GetUniformLocation("lightColour"), 1, glm::value_ptr(lightColour));
        glUniform3fv(shaderList[0]->GetUniformLocation("lightPos"),    1, glm::value_ptr(lightPos));
        glUniform3fv(shaderList[0]->GetUniformLocation("viewPos"),     1, (GLfloat*)&cameraPos);

        glActiveTexture(GL_TEXTURE0);
        glUniform1i(shaderList[0]->GetUniformLocation("texture1"), 0);

        // ===== Render Room =====
        if (floorMesh) {
            glm::mat4 model(1.0f);
            glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
            glBindTexture(GL_TEXTURE_2D, textureFloor);
            floorMesh->RenderMesh();
        }
        
        if (backWall) {
            glm::mat4 model(1.0f);
            glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
            glBindTexture(GL_TEXTURE_2D, textureWall2);
            backWall->RenderMesh();
        }
        if (leftWall) {
            glm::mat4 model(1.0f);
            glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
            glBindTexture(GL_TEXTURE_2D, textureWall);
            leftWall->RenderMesh();
        }

        // ===== Place Models To Match Reference =====
        // Toilet (center area)
        if (toiletMesh) {
            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(7.0f, 4.0f, -7.0f));
            model = glm::rotate(model, glm::radians(-90.0f) ,glm::vec3(1.0f, 0.0f, 0.0f));
            model = glm::scale(model, glm::vec3(0.20f));
            glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
            glBindTexture(GL_TEXTURE_2D, textureWhite1);
            toiletMesh->RenderMesh();
        }

        //Vanity (left side)
        if (vanityMesh) {
            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(-5.3f, 0.0f, -7.9f));
            model = glm::rotate(model, glm::radians(-90.0f) ,glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::scale(model, glm::vec3(0.08f));
            glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
            glBindTexture(GL_TEXTURE_2D, textureWhite1);
            vanityMesh->RenderMesh();
        }

        // Bath (right side, using as shower area)
        if (bathMesh) {
            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(-3.0f, 0.0f, 6.5f));
            model = glm::scale(model, glm::vec3(0.008f));
            glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
            glBindTexture(GL_TEXTURE_2D, textureWhite1);
            bathMesh->RenderMesh();
        }

        // Mirror on back wall above vanity
        if (mirrorMesh) {
            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(-4.8f, 9.0f, -9.9f)); // flush to back wall
            model = glm::rotate(model, glm::radians(-90.0f) ,glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::scale(model, glm::vec3(0.12f, 0.07f, 0.1f));
            glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
            glBindTexture(GL_TEXTURE_2D, textureWhite1);
            mirrorMesh->RenderMesh();
        }

        // Soap dispenser on vanity
        if (soapMesh) {
            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(-9.0f, 5.9f, -8.0f));
            model = glm::rotate(model, glm::radians(-90.0f) ,glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::scale(model, glm::vec3(0.2f));
            glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
            glBindTexture(GL_TEXTURE_2D, textureWhite1);
            soapMesh->RenderMesh();
        }

        // Brausset on wall above bath/shower area
        if (braussetMesh) {
            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(-9.8f, 4.7f, 6.5f));
            model = glm::rotate(model, glm::radians(90.0f) ,glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::scale(model, glm::vec3(15.0f));
            glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
            glBindTexture(GL_TEXTURE_2D, textureWhite1);
            braussetMesh->RenderMesh();
        }

        // Pedestal sink near shower area
        if (pedMesh) {
            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(-0.5f, 4.0f, 6.0f));
            model = glm::rotate(model, glm::radians(45.0f) ,glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::scale(model, glm::vec3(0.03f));
            glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
            glBindTexture(GL_TEXTURE_2D, texturePed);
            pedMesh->RenderMesh();
        }

        // Rug on floor in front of vanity
        if (rugMesh) {
            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(7.6f, 0.2f, 0.5f));
            model = glm::rotate(model, glm::radians(-90.0f) ,glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::scale(model, glm::vec3(0.002f));
            glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
            glBindTexture(GL_TEXTURE_2D, textureRug);
            rugMesh->RenderMesh();
        }

        // Bin near toilet
        if (binMesh) {
            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(2.5f, 1.0f, -9.0f));
            model = glm::rotate(model, glm::radians(-30.0f) ,glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::scale(model, glm::vec3(0.8f));
            glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
            glBindTexture(GL_TEXTURE_2D, textureWhite1);
            binMesh->RenderMesh();
        }

        // Tissue box on vanity
        if (tissueMesh) {
            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(-1.5f, 6.0f, -9.0f));
            model = glm::rotate(model, glm::radians(0.0f) ,glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::scale(model, glm::vec3(8.0f));
            glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(model));
            glBindTexture(GL_TEXTURE_2D, textureWhite1);
            tissueMesh->RenderMesh();
        }
        

        // --------- Light cube (for reference) ---------
        shaderList[1]->UseShader();
        uniformModel      = shaderList[1]->GetUniformLocation("model");
        uniformView       = shaderList[1]->GetUniformLocation("view");
        uniformProjection = shaderList[1]->GetUniformLocation("projection");

        glm::mat4 lmodel(1.0f);
        lmodel = glm::translate(lmodel, lightPos);
        lmodel = glm::scale(lmodel, glm::vec3(0.5f));
        glUniformMatrix4fv(uniformModel, 1, GL_FALSE, glm::value_ptr(lmodel));
        glUniformMatrix4fv(uniformView, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(uniformProjection, 1, GL_FALSE, glm::value_ptr(projection));
        glUniform3fv(shaderList[1]->GetUniformLocation("lightColour"), 1, glm::value_ptr(lightColour));
        if (light) light->RenderMesh();

        glUseProgram(0);
        mainWindow.swapBuffers();
    }

    return 0;
}

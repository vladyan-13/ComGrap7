#define GLFW_DLL
#define GLEW_DLL

#include <iostream>
#include <cmath>

#include "GL/glew.h"
#include "GLFW/glfw3.h"
#include "Shader.h"
#include "Model.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Камера
glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 8.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

float cameraSpeed = 3.0f;
float yaw = -90.0f;
float pitch = 0.0f;
float lastX = 1024, lastY = 1024;
bool firstMouse = true;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

// Элемент 1
float angleTG = 0.0f;
const float ANGLE_TG_MIN = -90.0f;
const float ANGLE_TG_MAX = 20.0f;

// Элемент 2
float angleRF = 0.0f;
const float ANGLE_RF_MIN = -90.0f;
const float ANGLE_RF_MAX = 90.0f;

// Элемент 3
float angleYH = 0.0f;
const float ANGLE_YH_MIN = -45.0f;
const float ANGLE_YH_MAX = 45.0f;

float translateYH = 0.0f;
const float TRANSLATE_YH_MIN = -2.0f;
const float TRANSLATE_YH_MAX = 2.0f;

const float ROTATION_SPEED = 50.0f;
const float TRANSLATE_SPEED = 2.0f;

void processInput(GLFWwindow* window) {
    float currentSpeed = cameraSpeed * deltaTime;

    // WASD - движение камеры
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += currentSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= currentSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * currentSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * currentSpeed;
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // T/G - Элемент 1
    if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS) {
        float newAngle = angleTG + deltaTime * ROTATION_SPEED;
        if (newAngle <= ANGLE_TG_MAX) angleTG = newAngle;
    }
    if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS) {
        float newAngle = angleTG - deltaTime * ROTATION_SPEED;
        if (newAngle >= ANGLE_TG_MIN) angleTG = newAngle;
    }

    // R/F - Элемент 2
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
        float newAngle = angleRF + deltaTime * ROTATION_SPEED;
        if (newAngle <= ANGLE_RF_MAX) angleRF = newAngle;
    }
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS) {
        float newAngle = angleRF - deltaTime * ROTATION_SPEED;
        if (newAngle >= ANGLE_RF_MIN) angleRF = newAngle;
    }

    // Y/H - Элемент 3
    if (glfwGetKey(window, GLFW_KEY_Y) == GLFW_PRESS) {
        float newAngle = angleYH + deltaTime * ROTATION_SPEED;
        if (newAngle <= ANGLE_YH_MAX) angleYH = newAngle;
    }
    if (glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS) {
        float newAngle = angleYH - deltaTime * ROTATION_SPEED;
        if (newAngle >= ANGLE_YH_MIN) angleYH = newAngle;
    }
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (firstMouse) {
        lastX = (float)xpos;
        lastY = (float)ypos;
        firstMouse = false;
    }

    float xoffset = (float)xpos - lastX;
    float yoffset = lastY - (float)ypos;
    lastX = (float)xpos;
    lastY = (float)ypos;

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(front);
}

int main() {
    if (!glfwInit()) return 1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    GLFWwindow* Okno = glfwCreateWindow(1024, 1024, "Lab7", NULL, NULL);
    if (!Okno) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(Okno);

    glewExperimental = GL_TRUE;
    glewInit();

    glfwSetCursorPosCallback(Okno, mouse_callback);
    glfwSetInputMode(Okno, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glEnable(GL_DEPTH_TEST);

    Shader lightShader("triangle.vert", "triangle.frag");
    Model ourModel("OBJECT_25VAR.obj");

    glm::vec3 lightPos(2.0f, 5.0f, 4.0f);
    glm::vec3 LightColor(0.8f, 0.8f, 0.8f);

    const int MESH_COUNT = 4;
    glm::mat4 transforms[MESH_COUNT];

    glm::vec3 pivot1 = glm::vec3(-1.76f, 1.23f, 0.0f);
    glm::vec3 pivot2 = glm::vec3(-1.875f, 1.0f, 0.0f);
    glm::vec3 pivot3 = glm::vec3(-1.75f, 1.73f, 0.0f);

    while (!glfwWindowShouldClose(Okno)) {
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(Okno);

        glClearColor(0.15f, 0.15f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        lightShader.use();

        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), 1024.0f / 1024.0f, 0.1f, 100.0f);

        lightShader.setMat4("view", view);
        lightShader.setMat4("projection", projection);

        glm::vec3 L_ambient = glm::vec3(0.15f) * LightColor;
        glm::vec3 L_diffuse = glm::vec3(0.8f) * LightColor;
        glm::vec3 L_specular = glm::vec3(1.0f) * LightColor;
        lightShader.setVec3("lightPos", lightPos);
        lightShader.setVec3("lightAmbient", L_ambient);
        lightShader.setVec3("lightDiffuse", L_diffuse);
        lightShader.setVec3("lightSpecular", L_specular);

        lightShader.setVec3("materialAmbient", glm::vec3(1.0f, 0.5f, 0.31f));
        lightShader.setVec3("materialDiffuse", glm::vec3(1.0f, 0.5f, 0.31f));
        lightShader.setVec3("materialSpecular", glm::vec3(0.5f, 0.5f, 0.5f));
        lightShader.setFloat("materialShininess", 32.0f);

        lightShader.setVec3("viewPos", cameraPos);

        transforms[0] = glm::mat4(1.0f);

        // Элемент 1 (R/F) - поворот
        glm::mat4 m2 = glm::mat4(1.0f);
        m2 = glm::translate(m2, pivot2);
        m2 = glm::rotate(m2, glm::radians(angleRF), glm::vec3(0.0f, 1.0f, 0.0f));
        m2 = glm::translate(m2, -pivot2);
        transforms[2] = m2;

        // Элемент 2 (T/G) - наклон
        glm::mat4 m1 = m2;
        m1 = glm::translate(m1, pivot1);
        m1 = glm::rotate(m1, glm::radians(angleTG), glm::vec3(0.0f, 0.0f, 1.0f));
        m1 = glm::translate(m1, -pivot1);
        transforms[1] = m1;

        // Элемент 3 (Y/H) - наклон
        glm::mat4 m3 = m1;
        m3 = glm::translate(m3, pivot3);
        m3 = glm::rotate(m3, glm::radians(angleYH), glm::vec3(0.0f, 0.0f, 1.0f));
        m3 = glm::translate(m3, glm::vec3(0.0f, 0.0f, translateYH));
        m3 = glm::translate(m3, -pivot3);
        transforms[3] = m3;

        ourModel.Draw(lightShader, transforms, MESH_COUNT);

        glfwSwapBuffers(Okno);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
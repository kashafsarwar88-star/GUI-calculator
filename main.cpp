#include <GLFW/glfw3.h>
#include "calculator.h"
#include <string>
#include <vector>
#include <cstdlib>
#include <GL/freeglut.h>

std::string displayVal = "0";
double firstNum = 0.0;
char currentOp = '\0';
bool waitingForSecondNum = false;

struct Btn {
    float x, y, w, h;
    std::string label;
    float r, g, b;
};

std::vector<Btn> buttons = {
    {10, 100, 65, 60, "7", 0.3f, 0.3f, 0.3f}, {85, 100, 65, 60, "8", 0.3f, 0.3f, 0.3f}, {160, 100, 65, 60, "9", 0.3f, 0.3f, 0.3f}, {235, 100, 65, 60, "/", 0.9f, 0.5f, 0.1f},
    {10, 170, 65, 60, "4", 0.3f, 0.3f, 0.3f}, {85, 170, 65, 60, "5", 0.3f, 0.3f, 0.3f}, {160, 170, 65, 60, "6", 0.3f, 0.3f, 0.3f}, {235, 170, 65, 60, "*", 0.9f, 0.5f, 0.1f},
    {10, 240, 65, 60, "1", 0.3f, 0.3f, 0.3f}, {85, 240, 65, 60, "2", 0.3f, 0.3f, 0.3f}, {160, 240, 65, 60, "3", 0.3f, 0.3f, 0.3f}, {235, 240, 65, 60, "-", 0.9f, 0.5f, 0.1f},
    {10, 310, 65, 60, "C", 0.8f, 0.2f, 0.2f}, {85, 310, 65, 60, "0", 0.3f, 0.3f, 0.3f}, {160, 310, 65, 60, "=", 0.2f, 0.7f, 0.2f}, {235, 310, 65, 60, "+", 0.9f, 0.5f, 0.1f}
};

void drawQuad(float x, float y, float w, float h, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + w, y);
        glVertex2f(x + w, y + h);
        glVertex2f(x, y + h);
    glEnd();
}

void drawText(float x, float y, std::string text) {
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(x, y);

    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        double mx, my;
        glfwGetCursorPos(window, &mx, &my);

        for (const auto& btn : buttons) {
            if (mx >= btn.x && mx <= btn.x + btn.w && my >= btn.y && my <= btn.y + btn.h) {
                std::string label = btn.label;

                if (label >= "0" && label <= "9") {
                    if (displayVal == "0" || waitingForSecondNum) {
                        displayVal = label;
                        waitingForSecondNum = false;
                    } else {
                        displayVal += label;
                    }
                } else if (label == "C") {
                    displayVal = "0";
                    firstNum = 0.0;
                    currentOp = '\0';
                    waitingForSecondNum = false;
                } else if (label == "+" || label == "-" || label == "*" || label == "/") {
                    firstNum = std::atof(displayVal.c_str());
                    currentOp = label[0];
                    waitingForSecondNum = true;
                } else if (label == "=") {
                    if (currentOp != '\0') {
                        double secondNum = std::atof(displayVal.c_str());
                        bool hasError = false;
                        std::string errorMsg;
                        double res = Calculator::evaluate(firstNum, secondNum, currentOp, hasError, errorMsg);
                        
                        if (hasError) {
                            displayVal = errorMsg;
                        } else {
                            displayVal = std::to_string(res);
                            displayVal.erase(displayVal.find_last_not_of('0') + 1, std::string::npos);
                            if (displayVal.back() == '.') displayVal.pop_back();
                        }
                        currentOp = '\0';
                        waitingForSecondNum = true;
                    }
                }
            }
        }
    }
}

int main(int argc, char** argv) {
    glutInit(&argc , argv);
    if (!glfwInit()) return -1;

    GLFWwindow* window = glfwCreateWindow(320, 440, "OpenGL Calculator", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, 320, 440, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);

    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.12f, 0.12f, 0.18f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw Display Screen Quad
        drawQuad(10, 20, 300, 60, 0.05f, 0.05f, 0.08f);

        // Draw Calculator Buttons
        for (const auto& btn : buttons) {
            drawQuad(btn.x, btn.y, btn.w, btn.h, btn.r, btn.g, btn.b);
            drawText(btn.x + 25, btn.y + 38 , btn.label);
        }
        drawText(20 , 62 , displayVal);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
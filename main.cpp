// ConsoleApplication15.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <string>
#include <sstream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

// Состояние приложения
std::string displayText = "CHOOSE YOUR \nmath difficulty";
bool mainWindow = true;
bool math1 = false;
bool math2 = false;
bool math3 = false;
bool grade = false;
int problemsSolved = 0;
static int problem1;
static int problem2;
static int problem3;
static int problem4;
static int problem5;
int mathPosX = 330;
int mathPosY = 50;
int result = 0;

int main() {
    // Инициализация GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "Кнопки и надпись (ImGui)", NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Включение vsync

    // Инициализация GLEW
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW" << std::endl;
        return -1;
    }

    // Инициализация ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    // Настройка стиля
    ImGui::StyleColorsDark();

    // Инициализация бэкендов
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    // Главный цикл
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // Начало нового кадра ImGui
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Создание главного окна
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImVec2(800, 600));
        ImGui::Begin("Моё приложение", nullptr,
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoCollapse);

        // Центрирование содержимого
        float windowWidth = ImGui::GetWindowWidth();
        float buttonWidth = 260;
        float spacing = 20;
        float totalWidth = 3 * buttonWidth + 2 * spacing;
        float startX = (windowWidth - totalWidth) / 2;
        if (mainWindow) {
            ImGui::SetCursorPosX(0);
            ImGui::PushID(1);
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.3f, 0.8f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.7f, 0.0f, 0.7f, 1.0f));
            if (ImGui::Button("Legko", ImVec2(buttonWidth, 50))) {
                displayText = "prigotovsya umeret 1 raz";
                math1 = true;
                mainWindow = false;
            }
            // Кнопка 1

            ImGui::PopStyleColor(2);
            ImGui::PopID();

            ImGui::SameLine(0, spacing);

            // Кнопка 2
            ImGui::PushID(2);
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.2f, 0.3f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.7f, 0.0f, 0.7f, 1.0f));
            if (ImGui::Button("Sredne", ImVec2(buttonWidth, 50))) {
                displayText = "prigotovsya umeret 100 raz";
                math2 = true;
                mainWindow = false;
            }
            ImGui::PopStyleColor(2);
            ImGui::PopID();

            ImGui::SameLine(0, spacing);

            // Кнопка 3
            ImGui::PushID(3);
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.8f, 0.3f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.7f, 0.0f, 0.7f, 1.0f));
            if (ImGui::Button("TyaZhelo", ImVec2(buttonWidth, 50))) {
                displayText = "prigotovsya umeret 100000 raz";
                math3 = true;
                mainWindow = false;
            }
            ImGui::PopStyleColor(2);
            ImGui::PopID();

            // Отступ для надписи
            ImGui::SetCursorPosY(65);

            // Надпись с рамкой
            ImGui::SetCursorPosX((windowWidth - 400) / 2);
            ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.1f, 0.1f, 0.1f, 1.0f));
            ImGui::BeginChild("the text", ImVec2(400, 100), true);

            // Центрирование текста
            float textWidth = ImGui::CalcTextSize(displayText.c_str()).x;
            ImGui::SetCursorPosX((400 - textWidth) / 2);
            ImGui::SetCursorPosY(40);

            // Меняем цвет текста в зависимости от нажатой кнопки
            if (displayText == "prigotovsya umeret 1 raz") {
                ImGui::TextColored(ImVec4(0.2f, 0.2f, 0.8f, 1.0f), "%s", displayText.c_str());
            }
            else if (displayText == "prigotovsya umeret 100 raz") {
                ImGui::TextColored(ImVec4(0.8f, 0.2f, 0.2f, 1.0f), "%s", displayText.c_str());
            }
            else if (displayText == "prigotovsya umeret 100000 raz") {
                ImGui::TextColored(ImVec4(0.2f, 0.8f, 0.2f, 1.0f), "%s", displayText.c_str());
            }
            else {
                ImGui::Text("%s", displayText.c_str());
            }

            ImGui::EndChild();
            ImGui::PopStyleColor();
        }
        //ImGui::PushID(4);
        //ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        //ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
        //if (ImGui::Button("crash screen 1", ImVec2(buttonWidth, 50))) {
        //    mainWindow = false;
        //}
        //ImGui::PopStyleColor(2);
        //ImGui::PopID();
        if (grade) {
            ImGui::SetCursorPosX(350);
            ImGui::SetCursorPosY(250);
            ImGui::Text("Ur grade is:");
            ImGui::SetCursorPosX(380);
            ImGui::SetCursorPosY(270);
            ImGui::Text(std::to_string(result).c_str());   
            ImGui::SetCursorPosX(270);
            ImGui::SetCursorPosY(300);
            ImGui::PushID(11);
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.8f, 0.3f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.7f, 0.0f, 0.7f, 1.0f));
            if (ImGui::Button("TyaZhelo", ImVec2(buttonWidth, 50))) {
                result = 0;
                grade = false;
                mainWindow = true;
                problem1 = 0;
                problem2 = 0;
                problem3 = 0;
                problem4 = 0;
                problem5 = 0;
            }
            ImGui::PopStyleColor(2);
            ImGui::PopID();
        }
        if (math2) {
            ImGui::PushItemWidth(70);
            for (int i = 5; i != 10; i++) {
                if (i == 5) {
                    ImGui::PushID(i);
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::SetCursorPosY(mathPosY + (100 * (i - 5)));
                    ImGui::Text("99 / 3 + 36");
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::InputInt("zadacha1", &problem1);
                    ImGui::PopID();
                }
                if (i == 6) {
                    ImGui::PushID(i);
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::SetCursorPosY(mathPosY + (100 * (i - 5)));
                    ImGui::Text("20 * 2 + 12");
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::InputInt("zadacha2", &problem2);
                    ImGui::PopID();
                }
                if (i == 7) {
                    ImGui::PushID(i);
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::SetCursorPosY(mathPosY + (100 * (i - 5)));
                    ImGui::Text("(3 * 7) + (3 * 8) - 3");
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::InputInt("zadacha3", &problem3);
                    ImGui::PopID();
                }
                if (i == 8) {
                    ImGui::PushID(i);
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::SetCursorPosY(mathPosY + (100 * (i - 5)));
                    ImGui::Text("20 / 2 * 8 - 13 ");
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::InputInt("zadacha4", &problem4);
                    ImGui::PopID();
                }
                if (i == 9) {
                    ImGui::PushID(i);
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::SetCursorPosY(mathPosY + (100 * (i - 5)));
                    ImGui::Text("(2 * 2 + 2) / 1.5");
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::InputInt("zadacha5", &problem5);
                    ImGui::PopID();
                }
            }       
            ImGui::PushID(10);
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.8f, 0.3f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.7f, 0.0f, 0.7f, 1.0f));
            if (ImGui::Button("sdat' rabotu", ImVec2(buttonWidth, 50))) {
                if (problem1 == 69) {
                    result += 1;
                }
                if (problem2 == 52) {
                    result += 1;
                }
                if (problem3 == 42) {
                    result += 1;
                }
                if (problem4 == 67) {
                    result += 1;
                }
                if (problem5 == 4) {
                    result += 1;
                }
                grade = true;
                math2 = false;
            }
            ImGui::PopStyleColor(2);
            ImGui::PopID();
        }
        if (math3) {
            ImGui::PushItemWidth(70);
            for (int i = 11; i != 16; i++) {
                if (i == 11) {
                    ImGui::PushID(i);
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::SetCursorPosY(mathPosY + (100 * (i - 11)));
                    ImGui::Text("x * 2 = 138; x=?");//69
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::InputInt("zadacha1", &problem1);
                    ImGui::PopID();
                }
                if (i == 12) {
                    ImGui::PushID(i);
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::SetCursorPosY(mathPosY + (100 * (i - 11)));
                    ImGui::Text("26 * 4 / x = 2; x=?");//52
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::InputInt("zadacha2", &problem2);
                    ImGui::PopID();
                }
                if (i == 13) {
                    ImGui::PushID(i);
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::SetCursorPosY(mathPosY + (100 * (i - 11)));
                    ImGui::Text("63 / x = 1.5; x=?");//42
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::InputInt("zadacha3", &problem3);
                    ImGui::PopID();
                }
                if (i == 14) {
                    ImGui::PushID(i);
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::SetCursorPosY(mathPosY + (100 * (i - 11)));
                    ImGui::Text("134 / 2 * 22 = 11x * 2; x=?");//67
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::InputInt("zadacha4", &problem4);
                    ImGui::PopID();
                }
                if (i == 15) {
                    ImGui::PushID(i);
                    ImGui::SetCursorPosX(mathPosX - 330);
                    ImGui::SetCursorPosY(mathPosY + (100 * (i - 11)));
                    ImGui::Text("( 2(x - 1) / 3 ) + ( 5x - (x + 2) / 4 ) - ( 3(x + 1) / 6 ) = ( 4(x + 1) - 2 / 5 ) + ( x + 8 / 10 ) - ( 1 / 2 );x=?");//4
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::InputInt("zadacha5", &problem5);
                    ImGui::PopID();
                }
            }
            ImGui::PushID(16);
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.8f, 0.3f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.7f, 0.0f, 0.7f, 1.0f));
            if (ImGui::Button("sdat' rabotu", ImVec2(buttonWidth, 50))) {
                if (problem1 == 69) {
                    result += 1;
                }
                if (problem2 == 52) {
                    result += 1;
                }
                if (problem3 == 42) {
                    result += 1;
                }
                if (problem4 == 67) {
                    result += 1;
                }
                if (problem5 == 4) {
                    result += 1;
                }
                grade = true;
                math3 = false;
            }
            ImGui::PopStyleColor(2);
            ImGui::PopID();
        }
        if (math1) {
            ImGui::PushItemWidth(70);
            for (int i = 17; i != 22; i++) {
                if (i == 17) {
                    ImGui::PushID(i);
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::SetCursorPosY(mathPosY + (100 * (i - 17)));
                    ImGui::Text("99 - 30");
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::InputInt("zadacha1", &problem1);
                    ImGui::PopID();
                }
                if (i == 18) {
                    ImGui::PushID(i);
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::SetCursorPosY(mathPosY + (100 * (i - 17)));
                    ImGui::Text("20 + 32");
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::InputInt("zadacha2", &problem2);
                    ImGui::PopID();
                }
                if (i == 19) {
                    ImGui::PushID(i);
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::SetCursorPosY(mathPosY + (100 * (i - 17)));
                    ImGui::Text("37 + 5");
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::InputInt("zadacha3", &problem3);
                    ImGui::PopID();
                }
                if (i == 20) {
                    ImGui::PushID(i);
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::SetCursorPosY(mathPosY + (100 * (i - 17)));
                    ImGui::Text("53 + 14");
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::InputInt("zadacha4", &problem4);
                    ImGui::PopID();
                }
                if (i == 21) {
                    ImGui::PushID(i);
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::SetCursorPosY(mathPosY + (100 * (i - 17)));
                    ImGui::Text("2 + 2");
                    ImGui::SetCursorPosX(mathPosX);
                    ImGui::InputInt("zadacha5", &problem5);
                    ImGui::PopID();
                }
            }
            ImGui::PushID(22);
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.8f, 0.3f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.7f, 0.0f, 0.7f, 1.0f));
            if (ImGui::Button("sdat' rabotu", ImVec2(buttonWidth, 50))) {
                if (problem1 == 69) {
                    result += 1;
                }
                if (problem2 == 52) {
                    result += 1;
                }
                if (problem3 == 42) {
                    result += 1;
                }
                if (problem4 == 67) {
                    result += 1;
                }
                if (problem5 == 4) {
                    result += 1;
                }
                grade = true;
                math1 = false;
            }
            ImGui::PopStyleColor(2);
            ImGui::PopID();
        }


        // Информация внизу
        ImGui::SetCursorPosY(400);
        ImGui::SetCursorPosX(20);
        ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
        ImGui::Text("press button");

        ImGui::End();

        // Рендеринг
        ImGui::Render();
        glViewport(0, 0, 800, 600);
        glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    // Очистка ImGui
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();
    return 0;
}

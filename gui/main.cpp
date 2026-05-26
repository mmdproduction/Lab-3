#include<locale>
#include"GL/glew.h"

#include"GLFW/glfw3.h"
#include"glm/glm.hpp"


#include"TestView.hpp"
#include"TestModel.hpp"
#include"TestController.hpp"
#include"HanoiView.hpp"
#include"HanoiModel.hpp"
#include"HanoiController.hpp"
#include<iostream>


int main(){

    setlocale(LC_ALL, ".UTF8");
    if (!Window::windowInit()) return -1;
    
    Window window(1028, 720, "Test GUI");


    window.makeContextCurrent();
    window.setFramebufferSizeCallback();

    if(glewInit()) return -1;
    Renderer render = Renderer(window.getWidth(), window.getHeight(), "shaders/vert.glsl", "shaders/frag.glsl");
    TextRenderer textRender = TextRenderer(window.getWidth(), window.getHeight(), "shaders/text_vert.glsl", "shaders/text_frag.glsl");

    if(!textRender.loadFont("C:/Windows/Fonts/arial.ttf", 24)){
        std::cerr << "ERROR::FONT::BUILD_FAIL";
    }


    EventSystem events;

    events.setKeyCallback(window.getWindow());
    events.setCharCallback(window.getWindow());
    events.setMouseButtonCallback(window.getWindow());
    events.setCursorPosCallback(window.getWindow());
    events.setScrollCallback(window.getWindow());


    // TestModel testModel;
    // TestController testCtrl(testModel);
    // TestView testView(testModel, 0, 0, window.getWidth(), window.getHeight() - 40);

    HanoiModel hanoiModel;
    HanoiController hanoiCtrl(hanoiModel);
    HanoiView hanoiView(hanoiModel, 0, 0, window.getWidth(), window.getHeight() - 40);

    hanoiCtrl.bind(hanoiView);

    // testModel.onTestFinished = [&](const TestResultData& data) {
    // std::string text = std::string(data.passed ? "[OK]   " : "[FAIL] ") + data.name;
    // testView.addResult(text, data.passed);
    // };
    // testView.onRunAll = [&]{ testView.clearList(); testCtrl.onRunAll(); };
    // testView.onClear  = [&]{ testCtrl.onClear(testView);};


    float lastTime = glfwGetTime();
    while(!window.isWindowShouldClose()){

        events.update();
        hanoiView.onEvent(events);
        
        double now = glfwGetTime();
        float dt = now - lastTime;
        lastTime = now;

        glClear(GL_COLOR_BUFFER_BIT);

        hanoiView.draw(render, textRender);
        
        window.swapBuffers();
        hanoiCtrl.update(dt, hanoiView);
        hanoiView.update(dt);
        

        
    }

    glfwTerminate();
    return 0;
}



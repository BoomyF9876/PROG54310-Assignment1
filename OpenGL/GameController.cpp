#include "GameController.h"
#include "WindowController.h"
#include "ToolWindow.h"

void GameController::Initialize()
{
    GLFWwindow* window = WindowController::GetInstance().GetWindow();
    M_ASSERT(glewInit() == GLEW_OK, "Unable");
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glEnable(GL_DEPTH_TEST);

    const std::string settings = "../Assets/Settings/settings.json";

    camera = new Camera(
        settings,
        WindowController::GetInstance().GetResolution()
    );
}

void GameController::RunGame()
{
    shaderDiffuse = new Shader();
    shaderDiffuse->LoadShaders("Diffuse.vertexshader", "Diffuse.fragmentshader");

    meshSun = new Mesh("../Assets/Models/sun.json");
    meshSun->Create(shaderDiffuse);
    meshSun->SetCameraPosition(camera->GetPosition());

    meshEarth = new Mesh("../Assets/Models/earth.json");
    meshEarth->Create(shaderDiffuse);
    meshEarth->SetCameraPosition(camera->GetPosition());
    meshEarth->SetLightPosition(meshSun->GetPosition());

    meshMoon = new Mesh("../Assets/Models/moon.json");
    meshMoon->Create(shaderDiffuse);
    meshMoon->SetCameraPosition(camera->GetPosition());
    meshMoon->SetLightPosition(meshSun->GetPosition());

    GLFWwindow* window = WindowController::GetInstance().GetWindow();
    do {
        System::Windows::Forms::Application::DoEvents();

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        meshSun->Render(camera->GetProjection() * camera->GetView());
        meshEarth->Render(camera->GetProjection() * camera->GetView());
        meshMoon->Render(camera->GetProjection() * camera->GetView());

        glfwSwapBuffers(window);
        glfwPollEvents();

    } while (
        glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS &&
        glfwWindowShouldClose(window) == 0
    );

    delete meshSun;
    delete meshEarth;
    delete meshMoon;
    delete shaderDiffuse;
    delete camera;
}

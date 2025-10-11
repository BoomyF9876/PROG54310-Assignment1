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
    shaderColor = new Shader();
    shaderColor->LoadShaders("Color.vertexshader", "Color.fragmentshader");

    shaderDiffuse = new Shader();
    shaderDiffuse->LoadShaders("Diffuse.vertexshader", "Diffuse.fragmentshader");

    meshSun = new Mesh("../Assets/Models/sun.json");
    meshSun->Create(shaderColor);
    meshSun->SetCameraPosition(camera->GetPosition());

    OpenGL::ToolWindow::LightColorR = meshSun->GetLightColor().x;
    OpenGL::ToolWindow::LightColorG = meshSun->GetLightColor().y;
    OpenGL::ToolWindow::LightColorB = meshSun->GetLightColor().z;
    OpenGL::ToolWindow::SunRotation = meshSun->GetRotation().y;

    meshEarth = new Mesh("../Assets/Models/earth.json");
    meshEarth->Create(shaderDiffuse);
    meshEarth->SetCameraPosition(camera->GetPosition());
    meshEarth->SetLightPosition(meshSun->GetPosition());

    OpenGL::ToolWindow::EarthPositionX = meshEarth->GetPosition().x;
    OpenGL::ToolWindow::EarthPositionY = meshEarth->GetPosition().y;
    OpenGL::ToolWindow::EarthPositionZ = meshEarth->GetPosition().z;

    meshMoon = new Mesh("../Assets/Models/moon.json");
    meshMoon->Create(shaderDiffuse);
    meshMoon->SetCameraPosition(camera->GetPosition());
    meshMoon->SetLightPosition(meshSun->GetPosition());

    OpenGL::ToolWindow^ toolWindow = gcnew OpenGL::ToolWindow();
    toolWindow->Show();

    GLFWwindow* window = WindowController::GetInstance().GetWindow();
    do {
        System::Windows::Forms::Application::DoEvents();
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        meshSun->SetLightColor(glm::vec3(
            OpenGL::ToolWindow::LightColorR,
            OpenGL::ToolWindow::LightColorG,
            OpenGL::ToolWindow::LightColorB
        ));
        meshSun->SetRotation(glm::vec3(0, OpenGL::ToolWindow::SunRotation, 0));
        meshSun->Render(camera->GetProjection() * camera->GetView());

        meshEarth->SetLightColor(meshSun->GetLightColor());
        meshEarth->SetParent(meshSun->GetUnscaledWorld());
        meshEarth->SetPosition(glm::vec3(
            OpenGL::ToolWindow::EarthPositionX,
            OpenGL::ToolWindow::EarthPositionY,
            OpenGL::ToolWindow::EarthPositionZ
        ));
        meshEarth->Render(camera->GetProjection() * camera->GetView());

        meshMoon->SetLightColor(meshSun->GetLightColor());
        meshMoon->SetParent(meshEarth->GetUnscaledWorld());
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

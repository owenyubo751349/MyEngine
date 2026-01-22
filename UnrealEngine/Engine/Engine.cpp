#include "Engine.h"
#include"Application.h"
#include"Engine\source\Input\InputManager.h"
#include"Engine\source\scene\Components\CameraComponent.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <string>
#include"Engine\source\scene\Scene.h"
namespace eng
{
	void keyCallBack(GLFWwindow* window, int key, int scancode, int action, int mods)
	{
		auto& inputmanager = Engine::GetInstance().GetInputManager();
		
		if (action == GLFW_PRESS)
		{

			inputmanager.SetKeyPressed(key, true);
		}
		else if (action == GLFW_RELEASE)
		{
	
			inputmanager.SetKeyPressed(key, false);
		}
	}


	void mouseButtonCallBack(GLFWwindow* window, int button, int action, int mods)
	{
		auto& inputmanager = Engine::GetInstance().GetInputManager();

		std::cout << "Button:" << button << std::endl;
		std::cout << "Action:" << action << std::endl;
		if (action == GLFW_PRESS )
		{
			
			inputmanager.SetMouseButtonPressed(button, true);
		}
		else if (action == GLFW_RELEASE )
		{
			inputmanager.SetMouseButtonPressed(button, false);
		}
	}


	void cursorPositionCallBack(GLFWwindow* window, double xpos, double ypos)
	{
		auto& inputmanager = Engine::GetInstance().GetInputManager();

		inputmanager.SetMousePositionOld(inputmanager.GetMousePositionCurrent());
		glm::vec2 currentPos(static_cast<float>(xpos), static_cast<float>(ypos));
		inputmanager.SetMousePositionCurrent(currentPos);
	}


	void Engine::SetCurrentScene(Scene* scene)
	{
		m_currentScene.reset(scene);
	}

	Scene* Engine::GetCurrentScene()
	{
		return m_currentScene.get();
	}

	Engine& Engine::GetInstance()
	{
		static Engine instance;
		return instance;
	}
	bool Engine::Init(int width, int height)
	{
		if (!m_application)
		{
			return false;

		}
		if (!glfwInit()) {
			return false;
		}

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

		m_window = glfwCreateWindow(width, height, "Unreal Engine", nullptr, nullptr);
		if (!m_window) {
			std::cerr << "Failed to create GLFW window\n";
			glfwTerminate();
			return false;
		}
		glfwSetKeyCallback(m_window, keyCallBack);
		glfwSetMouseButtonCallback(m_window, mouseButtonCallBack);
		glfwSetCursorPosCallback(m_window, cursorPositionCallBack);
		glfwMakeContextCurrent(m_window);

		if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
			glfwDestroyWindow(m_window);
			glfwTerminate();
			return false;
		}
		


		m_graphicsAPI.Init();
		return m_application->Init();
	}

	void Engine::Run()
	{
		if (!m_application)
		{
			return;
		}
		m_lastTimePoint = std::chrono::high_resolution_clock::now();
		while (!glfwWindowShouldClose(m_window) && !m_application->NeedsToBeClosed())
		{
			glfwPollEvents();


			auto now= std::chrono::high_resolution_clock::now();
			float deltaTime = std::chrono::duration<float>(now - m_lastTimePoint).count();
			m_lastTimePoint = now;

			m_application->Update(deltaTime);

			CameraData cameraData;
			int width = 0;
			int height= 0;
			glfwGetWindowSize(m_window, &width, &height);
			float aspectRatio = static_cast<float>(width) / static_cast<float>(height);
			if (m_currentScene)
			{
				auto cameraObject = m_currentScene->GetMainCamera();
				if (cameraObject)
				{
					auto cameraComponent = cameraObject->GetComponent<CameraComponent>();
					if (cameraComponent)
					{
						cameraData.viewMatrix = cameraComponent->GetViewMatrix();
						cameraData.projectionMatrix = cameraComponent->GetProjectionMatrix(aspectRatio);
					}
				}
				
			}

			
			m_graphicsAPI.SetClearColor(0.02f, 0.05f, 0.1f, 1.0f);
			m_graphicsAPI.ClearBuffers();

			m_renderQueue.Draw(m_graphicsAPI, cameraData);
			glfwSwapBuffers(m_window);

			m_inputManager.SetMousePositionOld(m_inputManager.GetMousePositionCurrent());

		}
	}

	void Engine::Destroy()
	{
		if (m_application)
		{
			m_application->Destroy();
			m_application.reset();
			glfwTerminate();
			m_window = nullptr;




		}
	}

	void Engine::SetApplication(Application* app)
	{
		m_application.reset(app);

	}
	Application* Engine:: GetApplication()
	{
		return m_application.get();
	}
	InputManager& Engine::GetInputManager()
	{
		
		return m_inputManager;
		
	}
	GraphicsAPI& Engine::GetGraphicsAPI()
	{
		
		return m_graphicsAPI ;
	}
	RenderQueue& Engine::GetRenderQueue()
	{
		
		return m_renderQueue ;
	}
	FileSystem& Engine::GetFileSystem()
	{
		return m_fileSystem;
	}
}

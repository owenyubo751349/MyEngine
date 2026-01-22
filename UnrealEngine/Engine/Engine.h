#pragma once
#include <memory>
#include <chrono>
#include"Engine\source\render\RenderQueue.h"
#include"Engine\source\Input\InputManager.h"
#include"Engine\Graphics\GraphicsAPI.h"
#include"IO\FileSystem.h"

struct GLFWwindow;
namespace eng
{
	class Application;
	class FileSystem;
	class Scene;
	class Engine
	{
	public:
		static Engine& GetInstance();
		
	private:

		Engine() = default;
		Engine(const Engine&) = delete;
		Engine(Engine&&) = delete;
		Engine& operator=(const Engine&) = delete;
		Engine& operator=(Engine&&) = delete;

	public:

		bool Init(int width,int height);
		void Run();
		void Destroy();

		void SetApplication(Application* app);
		Application* GetApplication() ;
		 InputManager& GetInputManager();
		 GraphicsAPI& GetGraphicsAPI();
		 RenderQueue& GetRenderQueue();
		 FileSystem& GetFileSystem();


		 void SetCurrentScene(Scene* scene);
		 Scene* GetCurrentScene();

	private:

		


	private:
		std::unique_ptr<Application> m_application;
		std::unique_ptr<Scene> m_currentScene;
		std::chrono::steady_clock::time_point m_lastTimePoint;

		GLFWwindow* m_window = nullptr;

		 InputManager m_inputManager;
		 GraphicsAPI m_graphicsAPI;
		 RenderQueue m_renderQueue;
		 FileSystem m_fileSystem;





		
	};

}
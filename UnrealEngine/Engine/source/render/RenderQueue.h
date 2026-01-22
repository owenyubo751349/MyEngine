#pragma once
#include <vector>
#include<glm\mat4x4.hpp>
namespace eng
{
	class Material;
	class Mesh;
	class GraphicsAPI;
	struct RenderCommand
	{
		 Material* material=nullptr;
		 Mesh* mesh = nullptr;
		 glm::mat4 modelMatrix = glm::mat4(1.0f);
	};

	struct CameraData
	{
		glm::mat4 viewMatrix;
		glm::mat4 projectionMatrix;
	};

	class RenderQueue
	{
	public:
		void Submit(const RenderCommand& command);
		void Draw(GraphicsAPI& graphicsAPI,const CameraData& cameraData);
	private:
		std::vector<RenderCommand> m_commands;

	};

}
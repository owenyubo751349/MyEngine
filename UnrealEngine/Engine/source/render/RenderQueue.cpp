#include "RenderQueue.h"
#include"Engine\source\render\Mesh.h"
#include"Engine\source\render\Material.h"
#include"Engine\graphics\GraphicsAPI.h"
#include"Engine\graphics\ShaderProgram.h"
namespace eng
{
	void RenderQueue::Submit(const RenderCommand& command)
	{
		m_commands.push_back(command);
	}

	

	void RenderQueue::Draw(GraphicsAPI& graphicsAPI, const CameraData& cameraData)
	{
		for (auto& command : m_commands)
		{
			graphicsAPI.BindMaterial(command.material);
			command.material->GetShaderProgram()->SetUniform("uModelMatrix", command.modelMatrix);
			command.material->GetShaderProgram()->SetUniform("uView", cameraData.viewMatrix);
			command.material->GetShaderProgram()->SetUniform("uProjection", cameraData.projectionMatrix);
			graphicsAPI.BindMesh(command.mesh);

			graphicsAPI.DrawMesh(command.mesh);
		}
		m_commands.clear();
	}

}



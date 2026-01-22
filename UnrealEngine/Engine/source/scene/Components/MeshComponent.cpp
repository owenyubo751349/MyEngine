#include "MeshComponent.h"

#include"Engine\source\render\Mesh.h"
#include"Engine\source\render\Material.h"
#include<glm\gtc\matrix_transform.hpp>
#include"Engine\source\render\RenderQueue.h"
#include"Engine\source\scene\GameObject.h"
#include"Engine\Engine.h"
namespace eng
{
	void MeshComponent::Update(float deltaTime)
	{
		if (!m_material||!m_mesh)
		{
			return;
		}

		RenderCommand command;
		command.material = m_material.get();
		
		


		command.mesh = m_mesh.get();

		command.modelMatrix =GetOwner()-> GetWorldtransform();


		auto& renderQueue = Engine::GetInstance().GetRenderQueue();
		renderQueue.Submit(command);
		

	}

	MeshComponent::MeshComponent(const std::shared_ptr<Mesh>& mesh, const std::shared_ptr<Material>& material)
		:m_mesh(mesh), m_material(material)
	{

	}

}

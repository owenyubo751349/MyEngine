#pragma once
#include "Engine\source\scene\Component.h"
#include<memory>
namespace eng
{
	class Mesh;
	class Material;
	class MeshComponent :public Component
	{
		COMPONENT(MeshComponent);
	public:

		void Update(float deltaTime) override;

		MeshComponent(const std::shared_ptr<Mesh>& mesh, const std::shared_ptr<Material>& material) ;

	private:

		std::shared_ptr< Mesh> m_mesh;
		std::shared_ptr< Material> m_material;

	};
}
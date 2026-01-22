#include "CameraComponent.h"
#include"Engine\source\scene\GameObject.h"
#include<glm/gtc/matrix_transform.hpp>
namespace eng
{
	void CameraComponent::Update(float deltaTime)
	{
	}

	glm::mat4 CameraComponent::GetViewMatrix() const
	{
		glm::mat4 mat = glm::mat4(1.0f);
		mat = glm::mat4_cast(m_ower->GetRotation());
		
		mat[3] = glm::vec4(m_ower->GetPosition(),1.0f);
		if (m_ower->GetParent())
		{
			mat = m_ower->GetParent()->GetWorldtransform()*mat;
		}

		
		return glm::inverse(mat);
	}

	glm::mat4 CameraComponent::GetProjectionMatrix(float aspect) const
	{
		return glm::perspective(glm::radians(m_fov), aspect, m_nearPlane, m_farPlane);
	}

}	

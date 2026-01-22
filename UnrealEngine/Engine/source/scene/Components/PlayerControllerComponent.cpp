#include "PlayerControllerComponent.h"
#include"Engine\source\Input\InputManager.h"
#include"Engine\Engine.h"
#include"Engine\source\scene\GameObject.h"
#include<GLFW\glfw3.h>
#include<glm\gtc\matrix_transform.hpp>
#include<glm\vec4.hpp>

namespace eng
{
	void PlayerControllerComponent::Update(float deltaTime)
	{
		auto& inputManager = Engine::GetInstance().GetInputManager();
		auto rotation = m_ower->GetRotation();
		if (inputManager.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT))
		{
			const auto& oldPos = inputManager.GetMousePositionOld();
			const auto& currentPos = inputManager.GetMousePositionCurrent();

			float deltaX = currentPos.x - oldPos.x;
			float deltaY = currentPos.y - oldPos.y;

			//rot aroud y Axis
			float yAngle = -deltaX * deltaTime * m_sensitivity;
			glm::quat yRot = glm::angleAxis(yAngle, glm::vec3(0.0f, 1.0f, 0.0f));
			//rotation.y -= deltaX * deltaTime * m_sensitivity;
		
			// rot around x axis
			// 
			float xAngle = -deltaY * deltaTime * m_sensitivity;
			glm::vec3 right = rotation * glm::vec3(1.0f, 0.0f, 0.0f);
			glm::quat xRot = glm::angleAxis(xAngle, right);
			glm::quat deltaRot = yRot * xRot;
			rotation = glm::normalize(deltaRot * rotation);
			//rotation.x -= deltaY * deltaTime * m_sensitivity;


			m_ower->SetRotation(rotation);

		}



		glm::vec3 front = rotation * glm::vec3(0.0f, 0.0f, -1.0f);
		glm::vec3 right = rotation * glm::vec3(1.0f, 0.0f, 0.0f);
		glm::vec3 up = rotation * glm::vec3(0.0f, 1.0f, 0.0f);
		auto position = m_ower->GetPosition();


		if (inputManager.IsKeyPressed(GLFW_KEY_A))
		{
			position-= right*m_moveSpeed*deltaTime;


		}
		else if (inputManager.IsKeyPressed(GLFW_KEY_D))
		{

			position += right * m_moveSpeed * deltaTime;
		}
		else if (inputManager.IsKeyPressed(GLFW_KEY_Q))
		{

			position += up * m_moveSpeed * deltaTime;
		}
		else if (inputManager.IsKeyPressed(GLFW_KEY_E))
		{

			position -= up * m_moveSpeed * deltaTime;
		}
		else if (inputManager.IsKeyPressed(GLFW_KEY_W))
		{
			position += front * m_moveSpeed * deltaTime;
		}
		else if (inputManager.IsKeyPressed(GLFW_KEY_S))
		{
			position -= front * m_moveSpeed * deltaTime;
		}
		m_ower->SetPosition(position);
	}
}


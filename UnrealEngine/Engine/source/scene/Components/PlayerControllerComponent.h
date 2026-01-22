#pragma once
#include "Engine\source\scene\Component.h"

namespace eng
{
	class PlayerControllerComponent : public Component
	{
		COMPONENT(PlayerControllerComponent);
	public:
		void Update(float deltaTime) override;
	private:
		float m_sensitivity = 0.3f; // 
		float m_moveSpeed = 2.0f; // units per second


	};
}
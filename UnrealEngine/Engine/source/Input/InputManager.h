#pragma once
#include <array>
#include<glm\vec2.hpp>
namespace eng
{
	class InputManager
	{
	private:
		InputManager() = default;
		InputManager(const InputManager&) = delete;
		InputManager(InputManager&&) = delete;
		InputManager& operator=(const InputManager&) = delete;
		InputManager& operator=( InputManager&&) = delete;
		
		
	public:
		void SetKeyPressed(int key,bool pressed);
		bool IsKeyPressed(int key);


		void SetMouseButtonPressed(int button, bool pressed);
		bool IsMouseButtonPressed(int button);

		void SetMousePositionCurrent(const glm::vec2& pos);
		const glm::vec2& GetMousePositionCurrent() const { return m_mousePositionCurrent; }

		void SetMousePositionOld(const glm::vec2& pos);
		const glm::vec2& GetMousePositionOld() const { return m_mousePositionOld; }

	private:

		std::array<bool, 256> m_keyStates={false}; // Example for key states
		std::array<bool, 16> m_mouseKeys={false}; // Example for key states
		glm::vec2 m_mousePositionOld = glm::vec2(0.0f);
		glm::vec2 m_mousePositionCurrent = glm::vec2(0.0f);



		friend class Engine;
	};
}	



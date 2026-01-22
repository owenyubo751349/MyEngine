#include "InputManager.h"

namespace eng
{
	void InputManager::SetKeyPressed(int key, bool pressed)
	{
		if (key < 0 || key >= static_cast<int>(m_keyStates.size()))
		{
			return;
		}
		m_keyStates[key] = pressed;

	}

	bool InputManager::IsKeyPressed(int key)
	{
		if (key < 0 || key >= static_cast<int>(m_keyStates.size()))
		{
			return false;
		}

		return m_keyStates[key];
	}
	void InputManager::SetMouseButtonPressed(int button, bool pressed)
	{
		if (button < 0 || button >= static_cast<int>(m_mouseKeys.size()))
		{
			return;
		}
		m_mouseKeys[button] = pressed;
	}
	bool InputManager::IsMouseButtonPressed(int button)
	{
		if (button < 0 || button >= static_cast<int>(m_mouseKeys.size()))
		{
			return false;
		}

		return m_mouseKeys[button];
	}
	void InputManager::SetMousePositionOld(const glm::vec2& pos)
	{
		m_mousePositionOld = pos;
	}
	void InputManager::SetMousePositionCurrent(const glm::vec2& pos)
	{
		m_mousePositionCurrent = pos;
	}
}


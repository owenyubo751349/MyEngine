#include"GameObject.h"
#include<glm\gtc\matrix_transform.hpp>
namespace eng
{
	void GameObject::Update(float deltaTime)
	{

		for (auto& component : m_components)
		{
			component->Update(deltaTime);
		}

		for (auto it = m_children.begin(); it != m_children.end();)
		{
			if ((*it)->IsAlive())
			{
				(*it)->Update(deltaTime);
				++it;
			}
			else
			{
				it = m_children.erase(it);
			}
		}
	}
	const std::string& GameObject::GetName() const
	{
		return name;
	}
	void GameObject::SetName(const std::string& name)
	{
		this->name = name;
	}
	GameObject* GameObject::GetParent()
	{
		return m_parent;
	}
	bool GameObject::IsAlive() const
	{
		return m_isAlive;
	}
	void GameObject::MarkForDestroy()
	{
		m_isAlive = false;
	}
	glm::mat4 GameObject::GetLocalTransform() const
	{

		glm::mat4 translation = glm::translate(glm::mat4(1.0f), m_position);
		glm::mat4 rotation = glm::mat4_cast(m_rotation);
		glm::mat4 scale = glm::scale(glm::mat4(1.0f), m_scale);

		// SRT顺序：先缩放，再旋转，最后平移
		glm::mat4 modelMatrix = translation * rotation * scale;

		return modelMatrix;
	}
	glm::mat4 GameObject::GetWorldtransform() const
	{


		if (m_parent)
		{
			return m_parent->GetWorldtransform() * GetLocalTransform();
		}
		else
		{
			return GetLocalTransform();
		}
		return glm::mat4();
	}
	void GameObject::AddComponent(Component* component)
	{
		m_components.emplace_back(component);
		component->m_ower = this;
	}
}
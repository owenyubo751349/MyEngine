#include"Scene.h"
#include"Engine\source\scene\GameObject.h"
namespace eng
{
	void Scene::Clear()
	{
		m_Objects.clear();
	}
	bool Scene::SetParent(GameObject* obj, GameObject* parent)
	{
		bool result = false;
		auto currentParent = obj->GetParent();
		if (parent == nullptr)
		{
			if (currentParent != nullptr)
			{
				auto it=std::find_if(currentParent->m_children.begin(), currentParent->m_children.end(),
					[obj](const std::unique_ptr<GameObject>& child) {return child.get() == obj; });
				//TO DO........
				if (it != currentParent->m_children.end())
				{
					m_Objects.push_back(std::move(*it));
					obj->m_parent = nullptr;
					currentParent->m_children.erase(it);
					result = true;
				}
			}
			//No Parent
			//1.In secene root
			//2. juste created
			else
			{
				auto it = std::find_if(m_Objects.begin(), m_Objects.end(),
					[obj](const std::unique_ptr<GameObject>& child) {return child.get() == obj; });

				if (it == m_Objects.end())
				{
					std::unique_ptr<GameObject> temp(obj);
					m_Objects.push_back(std::move(temp));
					result = true;
				}

			}
			
		}
		//add it as  a child of parent
		else
		{

			if (currentParent != nullptr)
			{
				auto it = std::find_if(currentParent->m_children.begin(), currentParent->m_children.end(),
					[obj](const std::unique_ptr<GameObject>& child) {return child.get() == obj; });
				//TO DO........
				if (it != currentParent->m_children.end())
				{
					bool found = false;
					auto currentElement = parent;
					while (currentElement)
					{
						if(currentElement == obj)
						{
							found = true;
							break;
						}
						currentElement = currentElement->GetParent();
					}
					if (!found)
					{
						parent->m_children.push_back(std::move(*it));
						obj->m_parent = parent;
						currentParent->m_children.erase(it);
						result = true;
					}

				}
			}

			else
			{
				auto it = std::find_if(currentParent->m_children.begin(), currentParent->m_children.end(),
					[obj](const std::unique_ptr<GameObject>& child) {return child.get() == obj; });
				//just created
				if (it == m_Objects.end())
				{
					std::unique_ptr<GameObject> temp(obj);
					parent->m_children.push_back(std::move(temp));
					obj->m_parent = parent;
					result = true;
				}
				else
				{
					bool found = false;
					auto currentElement = parent;
					while (currentElement)
					{
						if (currentElement == obj)
						{
							found = true;
							break;
						}
						currentElement = currentElement->GetParent();
					}
					if (!found)
					{
						parent->m_children.push_back(std::move(*it));
						obj->m_parent = parent;
						m_Objects.erase(it);
						result = true;
					}
				}
			}

		}
		return result;
	}
	void Scene::SetMainCamera(GameObject* camera)
	{
		m_mainCamera = camera;
	}
	GameObject* Scene::GetMainCamera() const
	{
		return m_mainCamera;
	}
	void Scene::Update(float deltaTime)
	{
		for (auto it = m_Objects.begin(); it != m_Objects.end();)
		{
			if ((*it)->IsAlive())
			{
				(*it)->Update(deltaTime);
				++it;
			}
			else
			{
				it = m_Objects.erase(it);
			}
		}
	}

	GameObject* Scene::CreateObject(const std::string& name, GameObject* parent)
	{
		auto obj = new GameObject();
		obj->SetName(name);
		SetParent(obj, parent);
		return obj;
	}

}

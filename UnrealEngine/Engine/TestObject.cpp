#include"Engine\TestObject.h"
#include<iostream>
#include<GLFW\glfw3.h>
#include<glm\gtc\matrix_transform.hpp>
#include"Engine\source\render\RenderQueue.h"
TestObject::TestObject()
{

    
	
}

void TestObject::Update(float deltaTime)
{
	eng::GameObject::Update(deltaTime);
#if 0
    auto& inputManager = eng::Engine::GetInstance().GetInputManager();

	auto position = GetPosition();

    if (inputManager.IsKeyPressed(GLFW_KEY_A))
    {
        position.x -= 0.01f;


    }
    else if (inputManager.IsKeyPressed(GLFW_KEY_D))
    {

        position.x += 0.01f;
    }
    else if (inputManager.IsKeyPressed(GLFW_KEY_W))
    {
        position.y += 0.01f;
    }
    else if (inputManager.IsKeyPressed(GLFW_KEY_S))
    {
        position.y -= 0.01f;
    }
	SetPosition(position);

#endif

}

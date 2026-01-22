#include "Game.h"
#include<iostream>
#include<string>
#include"graphics\Texture.h"
#include"Engine\Engine.h"
#include"Engine\source\Common\ProcedualLibray.h"
bool Game::Init()
{
    
	m_scene = new eng::Scene();
	auto camera = m_scene->CreateObject("MainCamera");
	camera->AddComponent(new eng::CameraComponent());
	camera->SetPosition(glm::vec3(0.0f, 0.0f, 2.0f));

	camera->AddComponent(new eng::PlayerControllerComponent());

	m_scene->SetMainCamera(camera);

	
	auto material = eng::Material::Load("Assets/Materials/brick.mat");


	for (int i = 0; i < 20; i++)
	{
		for (int j = 0; j < 20; j++)
		{
			auto CubeMesh = ProcedualLibray::CreateCube();
			auto Cube = m_scene->CreateObject("Cube");
			Cube->AddComponent(new eng::MeshComponent(CubeMesh, material));
			Cube->SetPosition(glm::vec3(5.0f * i, 5.0f*j, 0.0f));
		}
		
	}


    
	auto m_mesh_out = eng::Mesh::Load("Assets/models/cyborg/cyborg.obj");

    auto objectD = m_scene->CreateObject("D");
    objectD->AddComponent(new eng::MeshComponent(m_mesh_out, material));
    objectD->SetPosition(glm::vec3(-5.0f, 0.0f, 0.0f));



	eng::Engine::GetInstance().SetCurrentScene(m_scene);
	
	return true;
}

void Game::Update(float deltaTime)
{
	
	m_scene->Update(deltaTime);

    
    

}

void Game::Destroy()
{
}

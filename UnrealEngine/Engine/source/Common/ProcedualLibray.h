#pragma once
#include<memory>
#include"Engine\source\render\Mesh.h"
class ProcedualLibray
{
	public:
		static std::shared_ptr<eng::Mesh> CreateCube();
};

#pragma once
#include <glad\glad.h>
#include"Engine\graphics\VertexLayout.h"
#include<memory>

#include<string>

namespace eng
{
	class Mesh
	{
	public:

		Mesh(const VertexLayout& layout, const std::vector<float>& vertices, const std::vector<uint32_t>& indices);
		Mesh(const VertexLayout& layout, const std::vector<float>& vertices);
		Mesh(const Mesh&) = delete;
		Mesh& operator=(const Mesh&) = delete;


		void Bind();
		void Draw();

		static std::shared_ptr<Mesh> Load(const std::string& path );
		
	private:
		VertexLayout m_vertexLayout;
		size_t m_vertexCount = 0;//存放网格的顶点数量（vertex 个数）
		size_t m_indexCount = 0;// 存放网格的索引数量（index 个数，若使用索引绘制）
		GLuint m_VAO = 0;
		GLuint m_VBO = 0;
		GLuint m_EBO = 0;



	};
}
#include "Mesh.h"
#include"Engine\graphics\GraphicsAPI.h"
#include"Engine\Engine.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
namespace eng
{
	Mesh::Mesh(const VertexLayout& layout, const std::vector<float>& vertices, const std::vector<uint32_t>& indices)
	{

		m_vertexLayout = layout;
		auto graphicsAPI=Engine::GetInstance().GetGraphicsAPI();
		m_VBO = graphicsAPI.CreateVertexBuffer(vertices);
		m_EBO = graphicsAPI.CreateIndexBuffer(indices);
		glGenVertexArrays(1, &m_VAO);

		glBindVertexArray(m_VAO);//开始记录VAO
		glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
		
		for (auto& element : m_vertexLayout.elements)
		{
			glVertexAttribPointer(element.index, element.size, element.type, GL_FALSE,
				m_vertexLayout.stride, (void*)(uintptr_t)element.offset);
			glEnableVertexAttribArray(element.index);

		}
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);

		glBindVertexArray(0);//停止记录VAO


		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

		m_vertexCount = ( vertices.size()* sizeof(float) ) / m_vertexLayout.stride  ;
		m_indexCount = indices.size();
	}
	Mesh::Mesh(const VertexLayout& layout, const std::vector<float>& vertices)
	{

		m_vertexLayout = layout;
		auto graphicsAPI = Engine::GetInstance().GetGraphicsAPI();
		m_VBO = graphicsAPI.CreateVertexBuffer(vertices);

		glGenVertexArrays(1, &m_VAO);

		glBindVertexArray(m_VAO);//开始记录VAO
		glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

		for (auto& element : m_vertexLayout.elements)
		{
			glVertexAttribPointer(element.index, element.size, element.type, GL_FALSE,
				m_vertexLayout.stride, (void*)(uintptr_t)element.offset);
			glEnableVertexAttribArray(element.index);

		}

		glBindVertexArray(0);//停止记录VAO


		glBindBuffer(GL_ARRAY_BUFFER, 0);

		m_vertexCount = (vertices.size() * sizeof(float)) / m_vertexLayout.stride;


	}
	void Mesh::Bind()
	{
		glBindVertexArray(m_VAO);

	}
	void Mesh::Draw()
	{
		if (m_indexCount > 0)
		{
			glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, 0);
		}
		else
		{
			glDrawArrays(GL_TRIANGLES, 0, m_vertexCount);
		}

	}

	std::shared_ptr<Mesh> Mesh::Load(const std::string& path)
	{

		
		auto& fs = eng::Engine::GetInstance().GetFileSystem();
		const std::string contentPath = fs.GetContentAssetDir() + path;
		Assimp::Importer importer;
		const aiScene* scene = importer.ReadFile(contentPath,
			aiProcess_Triangulate |
			aiProcess_GenSmoothNormals |
			aiProcess_FlipUVs |
			aiProcess_JoinIdenticalVertices);

		if (!scene || !scene->HasMeshes()) {
			std::cerr << "Assimp failed to load model: " << importer.GetErrorString() << '\n';
			return nullptr;
		}

		aiMesh* aMesh = scene->mMeshes[0]; // 先只处理第一个 mesh

		// 固定顶点布局： position(vec3) | color(vec3, 默认白色) | uv(vec2, 默认0)
		VertexLayout vertexLayout;
		VertexElement posElem; posElem.index = VertexElement::PositionIndex; posElem.size = 3; posElem.type = GL_FLOAT; posElem.offset = 0;
		VertexElement colorElem; colorElem.index = VertexElement::ColorIndex; colorElem.size = 3; colorElem.type = GL_FLOAT; colorElem.offset = 3 * sizeof(float);
		VertexElement uvElem; uvElem.index = VertexElement::UVIndex; uvElem.size = 2; uvElem.type = GL_FLOAT; uvElem.offset = (3 + 3) * sizeof(float);

		vertexLayout.elements.push_back(posElem);
		vertexLayout.elements.push_back(colorElem);
		vertexLayout.elements.push_back(uvElem);
		vertexLayout.stride = (3 + 3 + 2) * sizeof(float); // 8 floats per vertex

		std::vector<float> vertices;
		std::vector<uint32_t> indices;
		vertices.reserve(aMesh->mNumVertices * 8);

		// 是否有顶点颜色与纹理坐标
		bool hasColors = aMesh->HasVertexColors(0);
		bool hasTexCoords = aMesh->HasTextureCoords(0);

		for (unsigned int i = 0; i < aMesh->mNumVertices; ++i) {
			// position
			if (aMesh->HasPositions()) {
				aiVector3D p = aMesh->mVertices[i];
				vertices.push_back(p.x);
				vertices.push_back(p.y);
				vertices.push_back(p.z);
			}
			else {
				vertices.push_back(0.0f);
				vertices.push_back(0.0f);
				vertices.push_back(0.0f);
			}

			// color (若无则默认白色)
			if (hasColors && aMesh->mColors[0]) {
				aiColor4D c = aMesh->mColors[0][i];
				vertices.push_back(c.r);
				vertices.push_back(c.g);
				vertices.push_back(c.b);
			}
			else if (aMesh->HasNormals()) {
				// 可选：用法线映射为颜色，保持可见性；也可以改为常量白色
				aiVector3D n = aMesh->mNormals[i];
				vertices.push_back(fabs(n.x));
				vertices.push_back(fabs(n.y));
				vertices.push_back(fabs(n.z));
			}
			else {
				vertices.push_back(1.0f);
				vertices.push_back(1.0f);
				vertices.push_back(1.0f);
			}

			// uv (取第0层，若无则 0,0)
			if (hasTexCoords && aMesh->mTextureCoords[0]) {
				aiVector3D uv = aMesh->mTextureCoords[0][i];
				vertices.push_back(uv.x);
				vertices.push_back(uv.y);
			}
			else {
				vertices.push_back(0.0f);
				vertices.push_back(0.0f);
			}
		}

		// indices
		for (unsigned int f = 0; f < aMesh->mNumFaces; ++f) {
			const aiFace& face = aMesh->mFaces[f];
			if (face.mNumIndices != 3) continue; // 已经triangulate，但再检查一次
			indices.push_back(static_cast<uint32_t>(face.mIndices[0]));
			indices.push_back(static_cast<uint32_t>(face.mIndices[1]));
			indices.push_back(static_cast<uint32_t>(face.mIndices[2]));
		}

		std::shared_ptr<Mesh> result;
		if (!indices.empty()) {
			result = std::make_shared<Mesh>(vertexLayout, vertices, indices);
		}
		else {
			result = std::make_shared<Mesh>(vertexLayout, vertices);
		}

		return result;
	}
				



	
}


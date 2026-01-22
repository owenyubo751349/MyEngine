#pragma once
#include <memory>
#include <unordered_map>
#include <string>
#include"Engine\graphics\ShaderProgram.h"
namespace eng
{
	class ShaderProgram;
	class Texture;
	class Material
	{
	public:
		void SetShaderProgram(const std::shared_ptr<ShaderProgram>& shaderProgram);
		ShaderProgram* GetShaderProgram() const { return m_shaderProgram.get(); }


		void SetParam(const std::string& name, float value);
		void SetParam(const std::string& name, float v0,float v1);
		void SetParam(const std::string& name, float v0,float v1,float v2);
		void SetParam(const std::string& name, const std::shared_ptr<Texture>& texture);

		void Bind();

		static std::shared_ptr<Material> Load(const std::string& path);
		
		
	private:
		std::shared_ptr<ShaderProgram>m_shaderProgram;
		std::unordered_map<std::string, float> m_floatParams;
		std::unordered_map<std::string, std::shared_ptr<Texture>> m_textures;
		std::unordered_map<std::string, std::pair<float ,float >> m_float2Params;
		
		


	};
}
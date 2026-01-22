#pragma once
#include<glad\glad.h>
#include <string>
#include<unordered_map>
#include<glm\mat4x4.hpp>
namespace eng
{
	class Texture;
	class ShaderProgram
	{
	public:
		ShaderProgram() = delete;
		ShaderProgram(const ShaderProgram&) = delete;
		~ShaderProgram();
		
		ShaderProgram& operator=(const ShaderProgram&) = delete;

		explicit ShaderProgram(GLuint shaderProgramID);
		void Bind();
		GLint GetUniformLocation(const std::string& name);
		void SetUniform(const std::string& name, float value);
		void SetUniform(const std::string& name, float v0,float v1);
		void SetUniform(const std::string& name, float v0,float v1,float v2);
		void SetUniform(const std::string& name, const glm::mat4 &mat);
		void SetTexture(const std::string& name, Texture* texture);



	private:
		GLuint m_shaderProgramID=0;
		std::unordered_map<std::string, GLint>m_uniformLocationCache;
		int current_TextureUnitIndex;
	};
}


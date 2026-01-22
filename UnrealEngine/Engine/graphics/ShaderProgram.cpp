#include "ShaderProgram.h"
#include<glm\gtc\type_ptr.hpp>
#include"Texture.h"
namespace eng
{
	ShaderProgram::~ShaderProgram()
	{
		glDeleteProgram(m_shaderProgramID);
	}
	ShaderProgram::ShaderProgram(GLuint shaderProgramID):m_shaderProgramID(shaderProgramID)
	{
	}
	void ShaderProgram::Bind()
	{
		current_TextureUnitIndex = 0;
		glUseProgram(m_shaderProgramID);
	}
	GLint ShaderProgram::GetUniformLocation(const std::string& name)
	{
		auto it =m_uniformLocationCache.find(name);
		if (it != m_uniformLocationCache.end())
		{
			return it->second;
		}

		GLint location = glGetUniformLocation(m_shaderProgramID, name.c_str());
		m_uniformLocationCache[name] = location;
		return location;

	}
	void ShaderProgram::SetUniform(const std::string& name, float value)
	{
		auto location = GetUniformLocation(name);
		glUniform1f(location, value);
	}
	void ShaderProgram::SetUniform(const std::string& name, float v0, float v1)
	{
		auto location = GetUniformLocation(name);
		glUniform2f(location, v0,v1);
	}
	void ShaderProgram::SetUniform(const std::string& name, float v0, float v1, float v2)
	{
		auto location = GetUniformLocation(name);
		glUniform3f(location, v0, v1, v2);
	}
	void ShaderProgram::SetUniform(const std::string& name, const glm::mat4& mat)
	{

		auto location = GetUniformLocation(name);
		glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(mat));
	}
	void ShaderProgram::SetTexture(const std::string& name, Texture* texture)
	{
		
		if (!texture)
		{
			return;
		}
		auto location = GetUniformLocation(name);
		glActiveTexture(GL_TEXTURE0+ current_TextureUnitIndex);
		glBindTexture(GL_TEXTURE_2D, texture->GetID());
		glUniform1i(location, current_TextureUnitIndex);
		current_TextureUnitIndex++;
	}
}


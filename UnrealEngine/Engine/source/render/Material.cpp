#include "Material.h"
#include"Engine\graphics\GraphicsAPI.h"
#include"Engine\graphics\Texture.h"
#include"Engine\Engine.h"
#include"Engine/IO/JsonLib.h"
namespace eng
{
	void Material::SetShaderProgram(const std::shared_ptr<ShaderProgram>& shaderProgram)
	{
		m_shaderProgram = shaderProgram;
	}
	void Material::SetParam(const std::string& name, float value)
	{

		m_floatParams[name] = value;
		
	}
	void Material::SetParam(const std::string& name, float v0, float v1)
	{
		m_float2Params[name] = { v0,v1 };
	}
	void Material::SetParam(const std::string& name, float v0, float v1, float v2)
	{
	}
	void Material::SetParam(const std::string& name, const std::shared_ptr<Texture>& texture)
	{
		m_textures[name] = texture;

	}
	void Material::Bind()
	{
		if (!m_shaderProgram)
		{
			return;
		}
		m_shaderProgram->Bind();

		for (const auto& parm : m_floatParams)
		{
			m_shaderProgram->SetUniform(parm.first, parm.second);
		}

		for (const auto& parm : m_float2Params)
		{
			m_shaderProgram->SetUniform(parm.first, parm.second.first,parm.second.second);
		}
		for ( auto& parm : m_textures)
		{
			m_shaderProgram->SetTexture(parm.first, parm.second.get());
		}


	}

	std::shared_ptr<Material> Material::Load(const std::string& path)
	{
		auto& fs = Engine::GetInstance().GetFileSystem();
		auto contents = fs.LoadAssetFileText(path);
		
		
		std::shared_ptr<Material> material;
		if (contents.empty())
		{
			return nullptr;

		}
		nlohmann::json jsonData = nlohmann::json::parse(contents);

		
		if (jsonData.contains("shader"))
		{
			auto  shaderObj = jsonData["shader"];
			std::string vertexPath = shaderObj.value("vertex", "");
			std::string fragementPath = shaderObj.value("fragment", "");

			

			std::string vertexShaderSource = fs.LoadAssetFileText(vertexPath);
			std::string fragmentShaderSource = fs.LoadAssetFileText( fragementPath);

			auto& graphicsAPI = Engine::GetInstance().GetGraphicsAPI();
			
			auto shaderProgram = graphicsAPI.CreateShaderProgram(vertexShaderSource, fragmentShaderSource);
			if(shaderProgram)
			{
				material = std::make_shared<Material>();
				material->SetShaderProgram(shaderProgram);
			}
			else
			{
				return nullptr;
			}
		}

		if (jsonData.contains("params"))
		{
			auto  paramsObj = jsonData["params"];
			// Load float params
			if( paramsObj.contains("float"))
			{
				auto floatParams = paramsObj["float"];
				for (auto& p : floatParams)
				{
					std::string name = p.value("name","");
					float value = p.value("value", 0.0f);
					material->SetParam(name, value);
				}
			}

			// Load float params
			if (paramsObj.contains("float2"))
			{
				auto floatParams = paramsObj["float2"];
				for (auto& p : floatParams)
				{
					std::string name = p.value("name", "");
					float value0 = p.value("value0", 0.0f);
					float value1 = p.value("value1", 0.0f);
					material->SetParam(name, value0);
					material->SetParam(name, value1);
				}
			}

			if (paramsObj.contains("textures"))
			{
				auto floatParams = paramsObj["textures"];
				for (auto& p : floatParams)
				{
					std::string name = p.value("name", "");
					std::string texpath =  p.value("path", "");
					
					auto texture = Texture::Load( texpath);
					material->SetParam(name, texture);

				}
			}


		}
		return material;
	}

}


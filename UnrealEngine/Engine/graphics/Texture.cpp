#include"Texture.h"	
#include"Engine\Engine.h"
#include"Engine\eng.h"

#define STB_IMAGE_IMPLEMENTATION
#include "Engine\IO\stb_image.h"
namespace eng
{
	Texture::Texture(int width, int height, int numChannels, unsigned char* data)
		:m_width(width), m_height(height), m_numChannels(numChannels)
	{
		
		Init(width, height, numChannels, data);

	}
	Texture::~Texture()
	{
		if (m_textureID)
		{
			glDeleteTextures(1, &m_textureID);
		}
	}
	GLuint Texture::GetID()
	{
		return m_textureID;
	}
	void Texture::Init(int width, int height, int numChannels, unsigned char* data)
	{
		glGenTextures(1, &m_textureID);
		glBindTexture(GL_TEXTURE_2D, m_textureID);

		// 设置像素对齐，避免 width * channels 不是 4 的倍数时颜色错位
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

		GLint internalFormat = GL_RGB8;
		GLenum dataFormat = GL_RGB;

		if (numChannels == 1) {
			internalFormat = GL_R8;
			dataFormat = GL_RED;
		}
		else if (numChannels == 3) {
			internalFormat = GL_RGB8;
			dataFormat = GL_RGB;
		}
		else if (numChannels == 4) {
			internalFormat = GL_RGBA8;
			dataFormat = GL_RGBA;
		} else {
			// fallback：假设为 RGB
			internalFormat = GL_RGB8;
			dataFormat = GL_RGB;
		}

		glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, dataFormat, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);

		// 对单通道纹理，将红色分量映射到 RGB，alpha 置为 1
		if (dataFormat == GL_RED) {
			GLint swizzleMask[] = { GL_RED, GL_RED, GL_RED, GL_ONE };
			glTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_RGBA, swizzleMask);
		}

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		// 恢复默认对齐（可选）
		glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

		// 解绑
		glBindTexture(GL_TEXTURE_2D, 0);
	}
	std::shared_ptr<Texture> Texture::Load(const std::string& filepath)
	{
		auto& fs = eng::Engine::GetInstance().GetFileSystem();
		const std::string contentPath= fs.GetContentAssetDir()+ filepath;
		if (!std::filesystem::exists(contentPath))
		{
			return nullptr;	
		}
		std::shared_ptr<eng::Texture> texture;
		int width, height, channels;

		// 获取真实通道数（0 保持源通道）
		unsigned char* data = stbi_load(contentPath.c_str(), &width, &height, &channels, 0);
		
		if (data)
		{
			// channels 可能为 1/3/4，Init 会根据 channels 选择格式
			texture = std::make_shared<eng::Texture>(width, height, channels, data);
			stbi_image_free(data);
		}
		return texture;
	}
}
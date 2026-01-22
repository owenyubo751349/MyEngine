#include "FileSystem.h"
#include"Engine\Engine.h"
#include<memory>
#if defined _WIN32
#include<windows.h>
#endif

 
namespace eng
{
	

	std::vector<char> FileSystem::LoadFile(const std::string& path)
	{
		std::ifstream file(path, std::ios::binary| std::ios::ate);
		if(!file.is_open())
		{
			return {};
		}
		auto size = file.tellg();
		file.seekg(0);
		std::vector<char> buffer(size);
		if (!file.read(buffer.data(), size))
		{
			return {};
		}
		return buffer;


	}

	std::string FileSystem::LoadAssetFileText(const std::string& relativePath)
	{
		auto buffer = LoadFile(GetContentAssetDir()+ relativePath);
		return buffer.empty() ? "" : std::string(buffer.begin(), buffer.end());
	}
	void FileSystem::replace_all(std::string& str, const std::string& from, const std::string& to)
	{
		{
			if (from.empty()) return;

			size_t start_pos = 0;
			while ((start_pos = str.find(from, start_pos)) != std::string::npos) {
				str.replace(start_pos, from.length(), to);
				start_pos += to.length(); // 移动到替换后的位置继续搜索
			}
		}
	}
	std::string FileSystem::remove_filename(const std::string& path)
	{
		if (path.empty()) {
			return "";
		}

		// 找到最后一个斜杠
		size_t last_slash = path.find_last_of('/');

		if (last_slash == std::string::npos) {
			// 没有斜杠，说明只有文件名
			return "";
		}
		else {
			// 返回斜杠之前的部分
			return path.substr(0, last_slash);
		}
	}
	std::string FileSystem::GetContentAssetDir()
	{
		
		std::string path = std::filesystem::current_path().u8string();
		replace_all(path, "x64\\Debug", "\\");
		replace_all(path, "\\\\", "/");
		replace_all(path, "\\", "/");
		path += "UnrealEngine/";
		return path;
	}

}


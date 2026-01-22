#pragma once

#include<filesystem>
#include<vector>
#include<string>
#include<fstream>
namespace eng
{
	class FileSystem {
	public:
		std::vector<char>LoadFile(const std::string& path);
		std::string LoadAssetFileText(const std::string& relativePath);
		static void replace_all(std::string& str, const std::string& from, const std::string& to);
		static std::string remove_filename(const std::string& path);
		std::string GetContentAssetDir();


	};

}
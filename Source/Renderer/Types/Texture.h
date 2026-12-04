#pragma once
#include <string>

struct Texture
{
	Texture() = default;

	void LoadTexture(const std::string& path, const std::string& directory);
	uint32_t GetHandle() const { return m_handle; }
	/*Use an algorithm to trim the file name of the string and store it in the name*/
	const std::string& GetTextureByName() const { return m_name; }
	const std::uint32_t& GetTextureHeight() const { return m_height; }
	const std::uint32_t& GetTextureWidth() const { return m_width; }
	const std::string& GetTexturePath() const { return m_path; }
	
private:
	uint32_t m_handle;
	int32_t m_height;
	int32_t m_width;
	int32_t m_nrChannels;
	std::string m_name;
	std::string m_type;
	std::string m_path;
};
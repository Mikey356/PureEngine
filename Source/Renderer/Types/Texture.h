#pragma once
#include <string>

struct Texture
{
	Texture() = default;

	void LoadTexture(const std::string& path);
	uint32_t GetHandle() const { return m_handle; }
	const std::string& GetName();
	
	const std::uint32_t& GetHeight() const { return m_height; }
	const std::uint32_t& GetWidth() const { return m_width; }
	const std::string& GetPath() const { return m_path; }
	
private:
	uint32_t m_handle;
	int32_t m_height;
	int32_t m_width;
	int32_t m_nrChannels;
	std::string m_name;
	std::string m_path;
};
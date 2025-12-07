#ifndef CONFIG_READER_HPP
#define CONFIG_READER_HPP

#include "Common/toml.hpp"
#include <memory>

namespace Common {
	class ConfigReader
	{
	public:
		ConfigReader(const ConfigReader&) = delete;
		ConfigReader(ConfigReader&&) = delete;
		ConfigReader& operator=(const ConfigReader&) = delete;
		ConfigReader& operator=(ConfigReader&&) = delete;

		static ConfigReader& getInstance();

		static void init(const std::string& configPath);

		std::string getString(const std::string& section, const std::string& name, const std::string& defaultValue) const;
		int getInt(const std::string& section, const std::string& name, const int defaultValue) const;
		bool getBool(const std::string& section, const std::string& name, const bool defaultValue) const;

		~ConfigReader() = default;

	private:

		explicit ConfigReader(const std::string& configPath);

		static std::unique_ptr<ConfigReader> config;
		toml::table configTable;
	};
}
#endif // !CONFIG_READER_HPP
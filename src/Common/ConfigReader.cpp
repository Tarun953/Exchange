#include "Common/ConfigReader.hpp"

namespace Common {

	std::unique_ptr<ConfigReader> ConfigReader::config = nullptr;

	ConfigReader& ConfigReader::getInstance()
	{
		if (!config)
		{
			throw std::runtime_error("Config is not initialised yet. Please initialie it first");
		}
		return *config;
	}

	void ConfigReader::init(const std::string& configPath)
	{
		if (config)
		{
			throw std::runtime_error("Config already initialised. Try using get_instance()");
		}
		config = std::unique_ptr<ConfigReader>(new ConfigReader(configPath));
	}

	std::string ConfigReader::getString(const std::string& section, const std::string& name, const std::string& defaultValue) const
	{
		return configTable[section][name].value_or(defaultValue);
	}

	int ConfigReader::getInt(const std::string& section, const std::string& name, const int defaultValue) const
	{
		return configTable[section][name].value_or(defaultValue);
	}

	bool ConfigReader::getBool(const std::string& section, const std::string& name, const bool defaultValue) const
	{
		return configTable[section][name].value_or(defaultValue);
	}

	ConfigReader::ConfigReader(const std::string& configPath) : configTable(toml::parse_file(configPath)) {}
}
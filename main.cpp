#include "Common/ConfigReader.hpp"
#include <iostream>

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cout << "Please enter the path of config. Usage arg1<ConfigPath>\n";
        return EXIT_FAILURE;
    }

    try {
        std::string configPath = argv[1];
        Common::ConfigReader::init(configPath);
    }
    catch (const std::exception& ex)
    {
        std::cout << "Exception occured while setting config reader " << ex.what() << "\n";
    }
	return EXIT_SUCCESS;
}
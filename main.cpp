#include <iostream>
#include "include/application.hpp"

int main(int argc, char *argv[]) {

    if (argc != 2) {
        std::cout << "Please provide file path argument." << std::endl;
        std::cout << "Usage: " << argv[0] << " <path to rom>" << std::endl;
        return 1;
    }

    if (const std::string filePath = argv[1]; !filePath.ends_with(".ch8")) {
        std::cout << "File extension not supported." << std::endl;
        std::cout << "File extensions supported: .ch8" << std::endl;
        return 1;
    }

    application();

    return 0;

}
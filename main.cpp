#include <iostream>
#include "include/application.hpp"
#include "include/cpu.hpp"

int main(int argc, char *argv[]) {

    if (argc != 2) {
        std::cout << "Please provide file path argument." << std::endl;
        std::cout << "Usage: " << argv[0] << " <path to rom>" << std::endl;
        return 1;
    }

    const std::string filePath = argv[1];
    if (!filePath.ends_with(".ch8")) {
        std::cout << "File extension not supported." << std::endl;
        std::cout << "File extensions supported: .ch8" << std::endl;
        return 1;
    }

    try {
        application app(filePath);
    }
    catch (std::exception &e) {
        std::cout << e.what() << std::endl;
        return 1;
    }
    return 0;

}
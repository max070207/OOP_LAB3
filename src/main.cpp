#include "application.h"

#include <exception>
#include <iostream>

int main() {
    try {
        Application application(std::cin, std::cout);
        application.Run();
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}

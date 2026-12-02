#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: sis <add|list|update|delete> [options]\n";
        return 1;
    }
    std::string command = argv[1];
    std::cout << "Command received: " << command << "\n";
    return 0;
}

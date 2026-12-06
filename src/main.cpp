#include <iostream>

int main(int argc, char **argv)
{
    if (argc > 1 && std::string(argv[1]) == "--smoke-test")
    {
        std::cout << "smoke ok\n";
        return 0;
    }
    std::cout << "Tanks2D v0.1\n";
    return 0;
}
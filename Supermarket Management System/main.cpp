#include "Supermarket.h"
#include "Tests.h"
#include <string>

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--test") {
        Tests();
        return 0;
    }

    Supermarket supermarket;
    supermarket.run();
    return 0;
}

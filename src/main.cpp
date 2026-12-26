#include <iostream>
#include <random>

#include "cafe.h"
#include "games.h"
#include "input.h"
#include "portal.h"

// Usage: university [data-folder]
int main(int argc, char** argv) {
    const std::string dataDir = argc > 1 ? argv[1] : "data";
    std::mt19937 random(std::random_device{}());
    try {
        while (true) {
            std::cout << "\n=== University Management System ===\n"
                         "1. AU Portal (marks)\n2. Cafe\n3. Game Center\n0. Exit\n";
            switch (readInt(std::cin, std::cout, "Choice: ", 0, 3)) {
                case 1: runPortal(std::cin, std::cout, dataDir, credentialsFromEnvironment()); break;
                case 2: runCafe(std::cin, std::cout); break;
                case 3: runGames(std::cin, std::cout, random); break;
                default: std::cout << "Goodbye!\n"; return 0;
            }
        }
    } catch (const InputClosed&) {
        std::cout << "\nGoodbye!\n";
    }
    return 0;
}

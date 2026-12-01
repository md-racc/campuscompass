#include <iostream>
#include <sstream>
#include <string>
#include "CampusCompass.h"

int main() {
    CampusCompass compass;
    if (!compass.ParseCSV("data/edges.csv", "data/classes.csv")) {
        std::cerr << "Could not load campus CSV files.\n";
        return 1;
    }
    // Read whole lines so the command count leaves no newline behind.
    std::string line, extra;
    if (!std::getline(std::cin, line)) return 1;
    std::istringstream header(line);
    int count;
    if (!(header >> count) || count < 1 || count > 1000 || (header >> extra)) return 1;
    for (int i = 0; i < count; ++i) {
        if (!std::getline(std::cin, line)) return 1;
        compass.ParseCommand(line, std::cout);
    }
}

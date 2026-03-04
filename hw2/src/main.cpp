#include <iostream>
#include <string>

#include "text_mode.h"
#include "add_mode.h"
#include "stats_mode.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: ./analyzer <mode> [arguments]\n";
        return 1;
    }

    std::string mode = argv[1];
    int mode_id = 0;
    if (mode == "text") mode_id = 1;
    else if (mode == "add") mode_id = 2;
    else if (mode == "stats") mode_id = 3;

    switch (mode_id) {
        case 1:
            text_mode::run(argc, argv);
            break;
        case 2:
            add_mode::run(argc, argv);
            break;
        case 3:
            stats_mode::run(argc, argv);
            break;
        default:
            std::cout << "Invalid mode\n";
            return 1;
    }

    return 0;
}
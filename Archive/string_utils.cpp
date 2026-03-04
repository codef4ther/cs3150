#include <iostream>
#include <string>
#include "string_utils.h"

namespace string_utils{
    bool runStringOption(){
        std::cout << "Enter string length: \n";
        int length;
        std::cin >> length;

        if (length >= 20){
            std::cout << "Error: length must be less than 20 \n";
            return false;
        }

        std::cin.ignore();
        std::cout << "Enter string: \n";
        std::string line;
        std::getline(std::cin, line);

        char arr[20];

        for (int i = 0; i < length; i++) {
        arr[i] = line[i];
        }

        arr[length] = '\0';

        std::cout << "C-style string: " << arr << "\n";
        return true;
    }
}
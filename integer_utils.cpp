#include <iostream>
#include "integer_utils.h"

namespace integer_utils{
    void runIntegerOption(){
        std::cout << "Enter first integer:\n";
        int a, b;
        std::cin >> a;
        std::cout << "Enter second integer:\n";
        std::cin >> b;
        if (b == 0){
            std::cout << "Error: division by zero\n";
            return;
        }
        else{
            int c = a/b;
            std::cout << "Result: " << c << "\n";

            // increment demonstration

            a++;
            std::cout << "After post-increment: " << a << "\n";
            ++a;
            std::cout << "After pre-increment: " << a << "\n";
        }
        
    }
}
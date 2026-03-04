#include <iostream>
#include "grade_utils.h"

namespace grade_utils {

double calculateGrade() {
    std::cout << "Enter student type (U for undergrad, G for grad):\n";
    char type;
    std::cin >> type;

    std::cout << "Enter numeric grade:\n";
    double grade;
    std::cin >> grade;
    
    if (grade < 0 || grade > 100) {
        std::cout << "Invalid grade\n";
        return -1;  // signal error to main
    }

    bool pass = false;

    if (type == 'U') {
        pass = (grade >= 60);
    } 
    else if (type == 'G') {
        pass = (grade >= 70);
    }

    if (pass) {
        std::cout << "Status: Pass\n";
    } else {
        std::cout << "Status: Fail\n";
    }

    return grade;
}

}
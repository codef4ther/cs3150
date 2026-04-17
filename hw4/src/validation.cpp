#include "validation.h"
#include <cctype>

bool is_valid_password(std::string password) {
    if (password.length() < 8) return false;

    bool has_upper = false;
    bool has_non_alnum = false;

    for (char c : password) {
        if (std::isupper(static_cast<unsigned char>(c))) has_upper = true;
        if (!std::isalnum(static_cast<unsigned char>(c))) has_non_alnum = true;
    }

    return has_upper && has_non_alnum;
}

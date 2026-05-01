#pragma once
#include <string>

class Card {
public:
    virtual ~Card() = default;
    virtual int value() const = 0;
    virtual std::string toString() const = 0;
};

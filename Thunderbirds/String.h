#pragma once
#include <string>
#include <iostream>

// Emulate the Arduino String class which is not standard C++.
class String {
    std::string data;
public:
    // Constructors
    String() : data("") {}
    String(const char* s) : data(s) {}
    String(const std::string& s) : data(s) {}
    String(int i) : data(std::to_string(i)) {}
    String(unsigned int i) : data(std::to_string(i)) {}
    String(long i) : data(std::to_string(i)) {}
    String(unsigned long i) : data(std::to_string(i)) {}
    String(float f) : data(std::to_string(f)) {}

    // Concatenation with +
    String operator+(const String& other) const {
        return String(data + other.data);
    }
    String operator+(const char* s) const {
        return String(data + s);
    }

    // Implicit conversion to std::string
    operator std::string() const { return data; }

    // For printing with cout
    friend std::ostream& operator<<(std::ostream& os, const String& s) {
        os << s.data;
        return os;
    }
};

// Allow "const char* + String" style
inline String operator+(const char* lhs, const String& rhs) {
    return String(lhs) + rhs;
}

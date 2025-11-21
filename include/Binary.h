#pragma once
#include <string>

class Binary {
private:
    unsigned char* data;
    size_t size;

public:
    Binary();
    Binary(const std::string& bits);
    Binary(const Binary& other);
    Binary(Binary&& other) noexcept;
    ~Binary() noexcept;

    Binary& operator=(const Binary& other);
    Binary operator+(const Binary& other) const;
    Binary operator-(const Binary& other) const;

    bool operator==(const Binary& other) const;
    bool operator<(const Binary& other) const;
    bool operator>(const Binary& other) const;

    std::string toString() const;
    size_t length() const;
};

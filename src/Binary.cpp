#include "Binary.h"
#include <stdexcept>
#include <algorithm>

Binary::Binary() : data(nullptr), size(0) {}

Binary::Binary(const std::string& bits) {
    size = bits.size();
    data = new unsigned char[size];
    for (size_t i = 0; i < size; ++i) {
        if (bits[size - 1 - i] == '0') data[i] = 0;
        else if (bits[size - 1 - i] == '1') data[i] = 1;
        else throw std::invalid_argument("Invalid bit");
    }
}

Binary::Binary(const Binary& other) : size(other.size) {
    data = new unsigned char[size];
    std::copy(other.data, other.data + size, data);
}

Binary::Binary(Binary&& other) noexcept : data(other.data), size(other.size) {
    other.data = nullptr;
    other.size = 0;
}

Binary::~Binary() noexcept {
    delete[] data;
}

Binary& Binary::operator=(const Binary& other) {
    if (this == &other) return *this;
    delete[] data;
    size = other.size;
    data = new unsigned char[size];
    std::copy(other.data, other.data + size, data);
    return *this;
}

Binary Binary::operator+(const Binary& other) const {
    size_t maxSize = std::max(size, other.size);
    Binary result;
    result.size = maxSize + 1;
    result.data = new unsigned char[result.size]();

    unsigned char carry = 0;
    for (size_t i = 0; i < result.size; ++i) {
        unsigned char bit1 = (i < size) ? data[i] : 0;
        unsigned char bit2 = (i < other.size) ? other.data[i] : 0;

        unsigned char sum = bit1 + bit2 + carry;
        result.data[i] = sum % 2;
        carry = sum / 2;
    }

    if (result.data[result.size - 1] == 0 && result.size > 1)
        result.size--;

    return result;
}

Binary Binary::operator-(const Binary& other) const {
    if (*this < other)
        throw std::invalid_argument("Negative result");

    Binary result;
    result.size = size;
    result.data = new unsigned char[size]();

    unsigned char borrow = 0;
    for (size_t i = 0; i < size; ++i) {
        int bit1 = data[i] - borrow;
        int bit2 = (i < other.size) ? other.data[i] : 0;

        if (bit1 < bit2) {
            bit1 += 2;
            borrow = 1;
        } else {
            borrow = 0;
        }

        result.data[i] = bit1 - bit2;
    }

    while (result.size > 1 && result.data[result.size - 1] == 0)
        result.size--;

    return result;
}

bool Binary::operator==(const Binary& other) const {
    if (size != other.size) return false;
    for (size_t i = 0; i < size; ++i)
        if (data[i] != other.data[i]) return false;
    return true;
}

bool Binary::operator<(const Binary& other) const {
    if (size != other.size)
        return size < other.size;

    for (size_t i = size; i-- > 0;) {
        if (data[i] != other.data[i])
            return data[i] < other.data[i];
    }
    return false;
}

bool Binary::operator>(const Binary& other) const {
    return other < *this;
}

std::string Binary::toString() const {
    std::string str;
    for (size_t i = size; i-- > 0;)
        str += (data[i] ? '1' : '0');
    return str;
}

size_t Binary::length() const {
    return size;
}

#pragma once
#include <stdexcept>
#include <string>
#include "TrenchCoat.h"

// ValidationException.h

class ValidationException : public std::runtime_error {
public:
    explicit ValidationException(const std::string& message)
        : std::runtime_error(message) {}
};

// RepositoryException.h

class RepositoryException : public std::runtime_error {
public:
    explicit RepositoryException(const std::string& message)
        : std::runtime_error(message) {}
};

class TrenchCoatValidator {
public:
    static void validate(const TrenchCoat& coat) {
        std::string errors;

        if (coat.getSize().empty())
            errors += "Size cannot be empty!\n";
        if (coat.getColor().empty())
            errors += "Color cannot be empty!\n";
        if (coat.getPrice() <= 0)
            errors += "Price must be positive!\n";
        if (coat.getQuantity() < 0)
            errors += "Quantity cannot be negative!\n";
        if (coat.getPhotograph().empty())
            errors += "Photograph link cannot be empty!\n";

        if (!errors.empty())
            throw ValidationException(errors);
    }
};
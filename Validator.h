#pragma once
#include "Trench.h"
#include "Exceptions.h"

class TrenchCoatValidator {
public:
    static void validate(const TrenchCoat& coat) {
        if (coat.getSize().empty()) {
            throw ValidationException("Size cannot be empty.");
        }
        if (coat.getSize() != "S" && coat.getSize() != "M" && coat.getSize() != "L" && coat.getSize() != "XL") {
            throw ValidationException("Size must be S, M, L, or XL.");
        }
        if (coat.getColour().empty()) {
            throw ValidationException("Color cannot be empty.");
        }
        if (coat.getPrice() <= 0) {
            throw ValidationException("Price must be greater than 0.");
        }
        if (coat.getQuantity() < 0) {
            throw ValidationException("Quantity cannot be negative.");
        }
        if (coat.getPhotographLink().empty()) {
            throw ValidationException("Photograph link cannot be empty.");
        }
    }
};
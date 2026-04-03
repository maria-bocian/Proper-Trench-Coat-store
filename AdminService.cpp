#include "AdminService.h"
#include <string>
#include "TrenchRepo.h"
#include "Trench.h"
#include <cassert>
void AdminService::addCoat(const std::string& size, const std::string& color, double price, int quantity, const std::string& photo) {
    /*
    adds a coat to the repository based on the provided parameters.

    */
    TrenchCoat coat{ size, color, price, quantity, photo };
    repo.addCoat(coat);
}
// Remove a coat by size and color
void AdminService::removeCoat(const std::string& size, const std::string& color) {
    repo.removeCoat(size, color);
}
// Update a coat's information
void AdminService::updateCoat(const std::string& size, const std::string& color, const std::string& newSize, const std::string& newColor, double newPrice, int newQuantity, const std::string& newPhoto) {
    /*
      Updates coat information based on the provided parameters.
      If a parameter is empty or negative, the corresponding attribute of the coat will not be updated.
      If the coat is not found, a message will be displayed.
      param:: size - the size of the coat to be updated
      param:: color - the color of the coat to be updated
      param:: newSize - the new size of the coat
      param:: newColor - the new color of the coat
      etc
    */
    TrenchCoat* coat = repo.findCoat(size, color);
    if (coat == nullptr) {
        throw std::invalid_argument("Coat not found in the repository. Please check the size and color.\n");
    }

    // Update the coat's attributes based on the provided parameters
    if (!newSize.empty()) {
        coat->setSize(newSize);
    }
    if (!newColor.empty()) {
        coat->setColour(newColor);
    }
    if (newPrice > 0) {
        coat->setPrice(newPrice);
    }
    if (newQuantity >= 0) {
        coat->setQuantity(newQuantity);
    }
    if (!newPhoto.empty()) {
        coat->setPhoto(newPhoto);
    }

    // Save the updated coat back to the repository
    repo.updateCoat(*coat);
}
// Remove coats with quantity 0
void AdminService::removeCoatsWithZeroQuantity() {
    repo.removeCoatWithZeroQuantity();
}
std::vector<TrenchCoat> AdminService::getAllCoats() const {
    return repo.getAllCoats();
}

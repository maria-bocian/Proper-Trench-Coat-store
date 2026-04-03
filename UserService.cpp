#include "UserService.h"

UserService::UserService(CoatRepo& repo) : repo(repo) {}
// Get all coats from the repository
std::vector<TrenchCoat> UserService::getAllCoats() const {
    return repo.getAllCoats(); // Assuming CoatRepo has a getAllCoats() method
}

// Add a coat to the shopping basket
void UserService::addToBasket(const TrenchCoat& coat) {
    shoppingBasket.push_back(coat); // Add the coat to the basket
}

// Get the total price of the shopping basket
double UserService::getTotalPrice() const {
    double total = 0;
    for (int i = 0; i < shoppingBasket.size(); ++i) {
        total += shoppingBasket[i].getPrice(); // Assuming TrenchCoat has a getPrice() method
    }
    return total;
}

// Get the next coat for navigation
TrenchCoat UserService::getNextCoat() {
    if (repo.getSize() == 0) {
        throw std::runtime_error("No coats available.");
    }
    currentIndex = (currentIndex + 1) % repo.getSize(); // Wrap around to the beginning
    return repo.getCoatAt(currentIndex); // Assuming CoatRepo has a getCoat(index) method
}

// Get the current coat
TrenchCoat UserService::getCurrentCoat() const {
    if (repo.getSize() == 0) {
        throw std::runtime_error("No coats available.");
    }
    return repo.getCoatAt(currentIndex); // Assuming CoatRepo has a getCoat(index) method
}
// Filter coats by size
std::vector<TrenchCoat> UserService::filterCoatsBySize(const std::string& size) const {
    return repo.getCoatsBySize(size); // Assuming CoatRepo has a getCoatsBySize() method
}
// Get the shopping basket details
void UserService::getBasketDetails(std::vector<std::string>& basketDetails) const {
    basketDetails.clear();

    for (auto& coat : shoppingBasket) {

        std::string details = "Size: " + coat.getSize() + ", Color: " + coat.getColour() + ", Price: " + std::to_string(coat.getPrice());
        basketDetails.push_back(details);
    }
}
// Add a coat to the list of coats
void UserService::addCoatToList(const TrenchCoat& coat) {
    shoppingBasket.push_back(coat); // Add the coat to the list
}
// Get the list of coats
std::vector<TrenchCoat> UserService::getCoatList() const {
    return shoppingBasket; // Return the list of coats
}
// Open a file
void UserService::openfile(const std::string& filename) const {
    // Open the file using the default program
#ifdef _WIN32
    std::string command = "start " + filename; // Windows
#else
    std::string command = "xdg-open " + filename; // Linux/Mac
#endif
    if (std::system(command.c_str()) != 0) {
        throw std::runtime_error("Could not open file: " + filename);
    }
}
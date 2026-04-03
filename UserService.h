#pragma once
#include "trench.h"
#include "TrenchRepo.h"
#include <vector>
#include <string>
#include <cstdlib>
class UserService {
private:
    CoatRepo& repo;  // Reference to the coat repository
    //DynamicArray<TrenchCoat> coats;  // List of coats available for viewing
    std::vector<TrenchCoat> shoppingBasket;  // Shopping basket for the user
    double totalPrice = 0.0;  // Total price of items in the basket
    int currentIndex = 0;  // Current index for displaying coats

public:
    UserService(CoatRepo& repo);

    void addToBasket(const TrenchCoat& coat);
    void getBasketDetails(std::vector<std::string>& basketDetails) const;
    std::vector<TrenchCoat> filterCoatsBySize(const std::string& size) const;
    std::vector<TrenchCoat> getAllCoats() const;
    double getTotalPrice() const;
    TrenchCoat getNextCoat();

    void addCoatToList(const TrenchCoat& coat);

    TrenchCoat getCurrentCoat() const;

    std::vector<TrenchCoat> getCoatList() const;
    void openfile(const std::string& filename) const;


};


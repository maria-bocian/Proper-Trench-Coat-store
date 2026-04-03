#pragma once
#include <string>
#include "TrenchRepo.h"
class AdminService {
private:
	CoatRepo& repo;
public:
	AdminService(CoatRepo& repo) : repo{ repo } {}
	// Add a new coat to the repository
	void addCoat(const std::string& size, const std::string& colo, double price, int quantity, const std::string& photo);
	// Remove a coat by size and color
	void removeCoat(const std::string& size, const std::string& color);
	// Update a coat's information
	void updateCoat(const std::string& size, const std::string& color, const std::string& newsize, const std::string& newcolor, double newprice, int newquantity, const std::string& newphoto);
	// Remove coats with quantity 0
	void removeCoatsWithZeroQuantity();
	// Display all coats in the repository
	std::vector<TrenchCoat> getAllCoats() const;
};



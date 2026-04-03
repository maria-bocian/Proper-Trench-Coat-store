#include "TrenchRepo.h"
#include <iostream>
#include <cassert>
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <iomanip>
#include "Exceptions.h"
#include "Validator.h"

CoatRepo::CoatRepo(const std::string& filename) : filename(filename) {
	/*
	constructor for the CoatRepo class.
	param:: filename - the name of the file to read from
	*/
	this->filename = filename;
	readFromFile(filename); // Load coats from the file
}

TrenchCoat* CoatRepo::findCoat(const std::string& size, const std::string& color) {
	/*
	finds a coat in the repository based on the provided size and color.
	returns a pointer to the coat if found, nullptr otherwise.

	*/

	auto it = std::find_if(coats.begin(), coats.end(), [&](const TrenchCoat& c) {
		return c.getSize() == size && c.getColour() == color;
		});
	if (it == coats.end()) {
		throw RepositoryException("Coat not found in the repository.");
	}
	return &(*it);
}

// Add a new coat
void CoatRepo::addCoat(const TrenchCoat& coat) {
	/*
	adds a coat to the repository based on the provided parameters.
	param:: coat - the coat to be added
	*/
	// Validate the coat before adding it
	TrenchCoatValidator::validate(coat);
	auto it = std::find_if(coats.begin(), coats.end(), [&](const TrenchCoat& c) {
		return c.getSize() == coat.getSize() && c.getColour() == coat.getColour();
		});
	if (it != coats.end()) {
		throw RepositoryException("Coat already exists in the repository.");
	}
	coats.push_back(coat);
	writeToFile(filename);


}

// Remove a coat by size and color
void CoatRepo::removeCoat(const std::string& size, const std::string& color) {
	/*
	removes a coat from the repository based on the provided size and color.
	param:: size - the size of the coat to be removed
	param:: color - the color of the coat to be removed
	*/
	auto it = std::find_if(coats.begin(), coats.end(), [&](const TrenchCoat& c) {
		return c.getSize() == size && c.getColour() == color;
		});

	if (it == coats.end()) {
		throw RepositoryException("Coat not found in the repository.");
	}

	coats.erase(it);
	writeToFile(filename);

}


// Update a coat's information

void CoatRepo::updateCoat(const TrenchCoat& coat) {
	/*
	updates a coat's information based on the provided parameters.
	param:: coat - the coat to be updated
	*/
	// Validate the coat before updating it
	TrenchCoatValidator::validate(coat);
	auto it = std::find_if(coats.begin(), coats.end(), [&](const TrenchCoat& c) {
		return c.getSize() == coat.getSize() && c.getColour() == coat.getColour();
		});
	if (it == coats.end()) {
		throw ValidationException("Coat to update not found.");
	}

	// Update the coat
	*it = coat;
	writeToFile(filename); // Save the updated repository to the file

}
// Remove all coats with zero quantity
void CoatRepo::removeCoatWithZeroQuantity() {
	/*
	removes coats with zero quant5ity from the repository.

	*/
	for (int i = 0; i < coats.size(); i++) {
		if (coats[i].getQuantity() == 0) {
			removeCoat(coats[i].getSize(), coats[i].getColour());
			i--;  // Adjust index after removal
		}
	}
}

std::vector <TrenchCoat>& CoatRepo::getCoats() {
	/*
	returns a reference to the array of coats in the repository.
	*/
	return coats;
}

// Get all coats
const std::vector<TrenchCoat>& CoatRepo::getAllCoats() const {
	return coats;
}
// Get coats by size

std::vector<TrenchCoat> CoatRepo::getCoatsBySize(const std::string& size) const {
	/*
	returns a vector of coats that match the provided size.
	param:: size - the size of the coats to be retrieved
	*/
	std::vector<TrenchCoat> filteredCoats;
	std::copy_if(coats.begin(), coats.end(), std::back_inserter(filteredCoats),
		[&](const TrenchCoat& coat) {
			return size.empty() || coat.getSize() == size;
		});
	return filteredCoats;
}


// Get the size of the repository
int CoatRepo::getSize() const {
	/*
	returns the number of coats in the repository.
	*/
	return coats.size();
}
// Get the color of a coat 
std::string CoatRepo::getColor() const {
	/*
	returns the color of the coat.
	*/
	if (coats.size() > 0) {
		return coats[0].getColour();
	}
	return "";
}
// Set the coats in the repository
void CoatRepo::setCoats(const std::vector<TrenchCoat>& newCoats) {
	/*
	sets the coats in the repository to the provided array.
	param:: newCoats - the new array of coats
	*/
	coats = newCoats;
}
// Set a coat at a specific index

void CoatRepo::setCoatAt(int index, const TrenchCoat& coat) {
	/*
	sets a coat at the specified index in the repository.
	param:: index - the index of the coat to be set
	param:: coat - the coat to be set
	*/
	if (index < 0 || index >= coats.size()) {
		throw std::out_of_range("Index out of range.");
	}
	coats[index] = coat;
}
// Get a coat at a specific index
TrenchCoat CoatRepo::getCoatAt(int index) const {
	/*
	returns the coat at the specified index in the repository.
	param:: index - the index of the coat to be retrieved
	*/
	if (index < 0 || index >= coats.size()) {
		throw std::out_of_range("Index out of range.");
	}
	return coats[index];
}
// Read from file
void CoatRepo::readFromFile(const std::string& filename) {
	/*
	loads coats from a file into the repository.
	param:: filename - the name of the file to read from
	*/
	std::ifstream in(filename);
	if (!in.is_open()) {
		throw std::runtime_error("Could not open file for reading.");
	}
	TrenchCoat coat;
	this->coats.clear();
	while (in >> coat) {
		coats.push_back(coat);
	}
	in.close();
}

// Write to file
void CoatRepo::writeToFile(const std::string& filename) {
	/*
	saves coats from the repository to a file.
	param:: filename - the name of the file to write to
	*/
	std::ofstream out(filename);
	if (!out.is_open()) {
		std::cerr << "Error: Could not open file for writing.\n";
		return;
	}

	for (const auto& coat : coats) {
		out << coat.getSize() << ","
			<< coat.getColour() << ","
			<< std::fixed << std::setprecision(0) << coat.getPrice() << "," // Format price as an integer
			<< coat.getQuantity() << ","
			<< coat.getPhotographLink() << "\n";
	}

	out.close();
}





#pragma once
#include "Trench.h"
#include <vector>
#include <fstream>


class CoatRepo {
private:
	std::vector<TrenchCoat> coats; // List of coats in the repository
	std::string filename; // File name for saving/loading coats

public:
	CoatRepo(const std::string& filename); // Constructor declaration
	//void save(){ saveToFile(filename) }
	TrenchCoat* findCoat(const std::string& size, const std::string& color);
	void addCoat(const TrenchCoat& coat);
	void removeCoat(const std::string& size, const std::string& color);
	void removeCoatWithZeroQuantity();
	std::vector<TrenchCoat>& getCoats();
	void updateCoat(const TrenchCoat& coat);
	const std::vector<TrenchCoat>& getAllCoats() const;
	std::vector<TrenchCoat> getCoatsBySize(const std::string& size) const;

	int getSize() const;
	std::string getColor() const;
	void setCoats(const std::vector<TrenchCoat>& newCoats);
	void setCoatAt(int index, const TrenchCoat& coat);
	TrenchCoat getCoatAt(int index) const;

	void readFromFile(const std::string& filename);
	void writeToFile(const std::string& filename);

};

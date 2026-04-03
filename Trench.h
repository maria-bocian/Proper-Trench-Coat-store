#pragma once
#include <iostream>
#include <string>
#include <sstream>
//I've decided that the size and color make a coat unique
class TrenchCoat
{
private:
	std::string size;
	std::string colour;
	double price;
	int quantity;
	std::string photograph_link;
public:
	TrenchCoat() = default;
	TrenchCoat(const std::string& size, const std::string& colour, double price, int quantity, const std::string& photograph_link) :
		size(size), colour(colour), price(price), quantity(quantity), photograph_link(photograph_link) {}
	//~TrenchCoat();
	//TrenchCoat(const TrenchCoat& t);
	std::string getSize() const { return size; }
	std::string getColour() const { return colour; }
	double getPrice() const { return price; }
	int getQuantity() const { return quantity; }
	std::string getPhotographLink() const { return photograph_link; }

	void setSize(const std::string& size) { this->size = size; }
	void setColour(const std::string& colour) { this->colour = colour; }
	void setPrice(double price) { this->price = price; }
	void setQuantity(int quantity) { this->quantity = quantity; }
	void setPhoto(const std::string& photograph_link) { this->photograph_link = photograph_link; }


	bool operator==(const TrenchCoat& other) const {
		return(size == other.size && colour == other.colour);

	}
	std::string toString() const {
		return "Size " + size + ", Colour " + colour + ", Price " + std::to_string(price) + ", Quantity " + std::to_string(quantity) + ", Photograph Link " + photograph_link;
	}
	friend std::ostream& operator<<(std::ostream& os, const TrenchCoat& coat) {
		os << coat.toString();
		return os;

	}
	friend std::istream& operator>>(std::istream& is, TrenchCoat& coat) {
		std::string line;
		if (std::getline(is, line)) {
			std::istringstream ss(line);
			std::string token;
			std::getline(ss, coat.size, ',');
			std::getline(ss, coat.colour, ',');
			std::getline(ss, token, ','); coat.price = std::stod(token);
			std::getline(ss, token, ','); coat.quantity = std::stoi(token);
			std::getline(ss, coat.photograph_link, ',');
		}
		return is;
	}


};

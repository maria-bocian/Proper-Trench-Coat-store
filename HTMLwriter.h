#pragma once
#include "FileWriter.h"
#include <fstream>

class HTMLFileWriter : public FileWriter {
public:
    void writeToFile(const std::vector<TrenchCoat>& shoppingBasket, const std::string& filename) const override {
        std::ofstream outFile(filename);

        if (!outFile.is_open()) {
            throw std::runtime_error("Could not open file: " + filename);
        }

        outFile << "<!DOCTYPE html>\n<html>\n<head>\n<title>Shopping Basket</title>\n</head>\n<body>\n";
        outFile << "<h1>Shopping Basket</h1>\n<table border=\"1\">\n";
        outFile << "<tr><th>Size</th><th>Color</th><th>Price</th><th>Quantity</th><th>Photo</th></tr>\n";

        //write each coat in the shopping basket
        for (const auto& coat : shoppingBasket) {
            outFile << "<tr>"
                << "<td>" << coat.getSize() << "</td>"
                << "<td>" << coat.getColour() << "</td>"
                << "<td>" << coat.getPrice() << "</td>"
                << "<td>" << coat.getQuantity() << "</td>"
                << "<td><a href=\"" << coat.getPhotographLink() << "\">Link</a></td>"
                << "</tr>\n";
        }

        outFile << "</table>\n</body>\n</html>\n";

        outFile.close();
    }
};

#pragma once
#include "FileWriter.h"
#include <fstream>

class CSVFileWriter : public FileWriter {
public:
    void writeToFile(const std::vector<TrenchCoat>& shoppingBasket, const std::string& filename) const override {
        std::ofstream outFile(filename);

        if (!outFile.is_open()) {
            throw std::runtime_error("Could not open file: " + filename);
        }

        // Write CSV header
        outFile << "Size,Color,Price,Quantity,Photo\n";

        // Write each coat in the shopping basket
        for (const auto& coat : shoppingBasket) {
            outFile << coat.getSize() << ","
                << coat.getColour() << ","
                << coat.getPrice() << ","
                << coat.getQuantity() << ","
                << coat.getPhotographLink() << "\n";
        }

        outFile.close();
    }
};

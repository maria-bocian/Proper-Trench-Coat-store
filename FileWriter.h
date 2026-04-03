#pragma once
#include <vector>
#include "Trench.h"

class FileWriter {
public:
    virtual ~FileWriter() = default;
    virtual void writeToFile(const std::vector<TrenchCoat>& shoppingBasket, const std::string& filename) const = 0;
};
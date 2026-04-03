#include "AdminUI.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QTableWidget>
#include <QLineEdit>
#include <QLabel>
#include <QMessageBox>

AdminUi::AdminUi(AdminService& service, QWidget* parent) : QWidget(parent), service(service) {
    setWindowTitle("Admin Mode - Trench Coat Shop");

    QVBoxLayout* layout = new QVBoxLayout(this);

    // Table to display all coats
    coatTable = new QTableWidget(this);
    coatTable->setColumnCount(5);
    coatTable->setHorizontalHeaderLabels({ "Size", "Color", "Price", "Quantity", "Photo" });
    layout->addWidget(coatTable);

    // Input fields
    sizeInput = new QLineEdit(this);
    colorInput = new QLineEdit(this);
    priceInput = new QLineEdit(this);
    quantityInput = new QLineEdit(this);
    photoInput = new QLineEdit(this);

    layout->addWidget(new QLabel("Size:"));
    layout->addWidget(sizeInput);
    layout->addWidget(new QLabel("Color:"));
    layout->addWidget(colorInput);
    layout->addWidget(new QLabel("Price:"));
    layout->addWidget(priceInput);
    layout->addWidget(new QLabel("Quantity:"));
    layout->addWidget(quantityInput);
    layout->addWidget(new QLabel("Photo URL:"));
    layout->addWidget(photoInput);

    // Buttons
    QPushButton* addButton = new QPushButton("Add Coat", this);
    QPushButton* removeButton = new QPushButton("Remove Coat", this);
    QPushButton* updateButton = new QPushButton("Update Coat", this);
    QPushButton* displayButton = new QPushButton("Display All Coats", this);

    layout->addWidget(addButton);
    layout->addWidget(removeButton);
    layout->addWidget(updateButton);
    layout->addWidget(displayButton);

    // Connect buttons to actions
    connect(addButton, &QPushButton::clicked, this, &AdminUi::addCoat);
    connect(removeButton, &QPushButton::clicked, this, &AdminUi::removeCoat);
    connect(updateButton, &QPushButton::clicked, this, &AdminUi::updateCoat);
    connect(displayButton, &QPushButton::clicked, this, &AdminUi::displayAllCoats);

    displayAllCoats(); // Initial display
}

void AdminUi::addCoat() {
    try {
        std::string size = sizeInput->text().toStdString();
        std::string color = colorInput->text().toStdString();
        double price = priceInput->text().toDouble();
        int quantity = quantityInput->text().toInt();
        std::string photo = photoInput->text().toStdString();

        service.addCoat(size, color, price, quantity, photo);
        QMessageBox::information(this, "Success", "Coat added successfully!");
        displayAllCoats();
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    }
}

void AdminUi::removeCoat() {
    try {
        std::string size = sizeInput->text().toStdString();
        std::string color = colorInput->text().toStdString();

        service.removeCoat(size, color);
        QMessageBox::information(this, "Success", "Coat removed successfully!");
        displayAllCoats();
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    }
}

void AdminUi::updateCoat() {
    try {
        std::string size = sizeInput->text().toStdString();
        std::string color = colorInput->text().toStdString();
        std::string newSize = sizeInput->text().toStdString();
        std::string newColor = colorInput->text().toStdString();
        double newPrice = priceInput->text().toDouble();
        int newQuantity = quantityInput->text().toInt();
        std::string newPhoto = photoInput->text().toStdString();

        service.updateCoat(size, color, newSize, newColor, newPrice, newQuantity, newPhoto);
        QMessageBox::information(this, "Success", "Coat updated successfully!");
        displayAllCoats();
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    }
}

void AdminUi::displayAllCoats() {
    coatTable->setRowCount(0); // Clear the table

    std::vector<TrenchCoat> allCoats = service.getAllCoats();
    for (const auto& coat : allCoats) {
        int row = coatTable->rowCount();
        coatTable->insertRow(row);

        coatTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(coat.getSize())));
        coatTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(coat.getColour())));
        coatTable->setItem(row, 2, new QTableWidgetItem(QString::number(coat.getPrice())));
        coatTable->setItem(row, 3, new QTableWidgetItem(QString::number(coat.getQuantity())));
        coatTable->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(coat.getPhotographLink())));
    }
}

#ifndef ADMINUI_H
#define ADMINUI_H

#include <QWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>
#include "AdminService.h"

class AdminUi : public QWidget {
    Q_OBJECT

private:
    AdminService& service;

    // GUI components
    QTableWidget* coatTable;
    QLineEdit* sizeInput;
    QLineEdit* colorInput;
    QLineEdit* priceInput;
    QLineEdit* quantityInput;
    QLineEdit* photoInput;

public:
    explicit AdminUi(AdminService& service, QWidget* parent = nullptr);

private slots:
    void addCoat();
    void removeCoat();
    void updateCoat();
    void displayAllCoats();
};

#endif // ADMINUI_H

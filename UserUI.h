#ifndef USERUI_H
#define USERUI_H

#include <QMainWindow>
#include <QListWidget>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "UserService.h"
#include "CSVwriter.h"
#include "HTMLwriter.h"

class UserUI : public QMainWindow {
    Q_OBJECT

public:
    explicit UserUI(UserService& service, QWidget* parent = nullptr);
    ~UserUI();

private slots:
    void onFileFormatSelected();
    void onDisplayCoats();
    void onFilterBySize();
    void onViewBasket();
    void onOpenFile();
    void onAddToBasket();
    void onNextCoat();
    void onExit();

private:
    void setupUI();
    void displayCoatDetails(const TrenchCoat& coat);
    void updateBasketFile();

    UserService& service;
    QString selectedFormat;
    QString fileName;
    int currentCoatIndex;
    QListWidget* coatListWidget;
    QLabel* coatDetailsLabel;
    QPushButton* addToBasketButton;
    QPushButton* nextCoatButton;
    QPushButton* exitButton;
};

#endif // USERUI_H

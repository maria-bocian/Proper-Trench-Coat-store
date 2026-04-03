#include "UserUI.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QDesktopServices>
#include <QUrl>
#include <QInputDialog>

UserUI::UserUI(UserService& service, QWidget* parent)
    : QMainWindow(parent), service(service), currentCoatIndex(0) {
    setupUI();
}

UserUI::~UserUI() {}

void UserUI::setupUI() {
    // Main layout
    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);

    // File format selection
    QComboBox* fileFormatComboBox = new QComboBox(this);
    fileFormatComboBox->addItem("CSV");
    fileFormatComboBox->addItem("HTML");
    connect(fileFormatComboBox, &QComboBox::currentIndexChanged, this, &UserUI::onFileFormatSelected);
    mainLayout->addWidget(fileFormatComboBox);

    // Coat details
    coatDetailsLabel = new QLabel("Coat details will appear here.", this);
    mainLayout->addWidget(coatDetailsLabel);

    // Buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    addToBasketButton = new QPushButton("Add to Basket", this);
    nextCoatButton = new QPushButton("Next Coat", this);
    exitButton = new QPushButton("Exit", this);

    connect(addToBasketButton, &QPushButton::clicked, this, &UserUI::onAddToBasket);
    connect(nextCoatButton, &QPushButton::clicked, this, &UserUI::onNextCoat);
    connect(exitButton, &QPushButton::clicked, this, &UserUI::onExit);

    buttonLayout->addWidget(addToBasketButton);
    buttonLayout->addWidget(nextCoatButton);
    buttonLayout->addWidget(exitButton);
    mainLayout->addLayout(buttonLayout);

    // Set central widget
    setCentralWidget(centralWidget);
}

void UserUI::onFileFormatSelected() {
    QComboBox* comboBox = qobject_cast<QComboBox*>(sender());
    if (comboBox) {
        selectedFormat = comboBox->currentText();
        fileName = (selectedFormat == "CSV") ? "basket.csv" : "basket.html";
        QMessageBox::information(this, "File Format", "Selected format: " + selectedFormat);
    }
}

void UserUI::onDisplayCoats() {
    std::vector<TrenchCoat> allCoats = service.getAllCoats();
    if (allCoats.empty()) {
        QMessageBox::warning(this, "No Coats", "No coats available.");
        return;
    }

    displayCoatDetails(allCoats[currentCoatIndex]);
}

void UserUI::onFilterBySize() {
    bool ok;
    QString size = QInputDialog::getText(this, "Filter by Size", "Enter size (e.g., S, M, L):", QLineEdit::Normal, "", &ok);
    if (!ok || size.isEmpty()) {
        QMessageBox::information(this, "Filter Canceled", "No size entered. Displaying all coats.");
        onDisplayCoats();
        return;
    }

    size = size.toUpper();
    QStringList validSizes = { "S", "M", "L", "XL" };
    if (!validSizes.contains(size)) {
        QMessageBox::warning(this, "Invalid Size", "Please enter a valid size (e.g., S, M, L, XL).");
        return;
    }



    std::vector<TrenchCoat> filteredCoats = service.filterCoatsBySize(size.toStdString());
    if (filteredCoats.empty()) {
        QMessageBox::warning(this, "No Coats", "No coats found for size: " + size);
        return;
    }

    currentCoatIndex = 0;
    displayCoatDetails(filteredCoats[currentCoatIndex]);
}

void UserUI::onViewBasket() {
    std::vector<std::string> basketDetails;
    service.getBasketDetails(basketDetails);

    QString details;
    for (const auto& item : basketDetails) {
        details += QString::fromStdString(item) + "\n";
    }

    QMessageBox::information(this, "Shopping Basket", details);
}

void UserUI::onOpenFile() {
    QDesktopServices::openUrl(QUrl::fromLocalFile(fileName));
}

void UserUI::onAddToBasket() {
    std::vector<TrenchCoat> allCoats = service.getAllCoats();
    if (allCoats.empty()) return;

    const TrenchCoat& currentCoat = allCoats[currentCoatIndex];
    service.addToBasket(currentCoat);
    QMessageBox::information(this, "Basket", "Added to basket. Current total: $" + QString::number(service.getTotalPrice()));

    updateBasketFile();
}

void UserUI::onNextCoat() {
    std::vector<TrenchCoat> allCoats = service.getAllCoats();
    if (allCoats.empty()) return;

    currentCoatIndex = (currentCoatIndex + 1) % allCoats.size();
    displayCoatDetails(allCoats[currentCoatIndex]);
}

void UserUI::onExit() {
    close();
}

void UserUI::displayCoatDetails(const TrenchCoat& coat) {
    QString details = QString("Size: %1\nColor: %2\nPrice: $%3\nQuantity: %4\nPhotograph: %5")
        .arg(QString::fromStdString(coat.getSize()))
        .arg(QString::fromStdString(coat.getColour()))
        .arg(coat.getPrice())
        .arg(coat.getQuantity())
        .arg(QString::fromStdString(coat.getPhotographLink()));

    coatDetailsLabel->setText(details);
}

void UserUI::updateBasketFile() {
    if (selectedFormat == "CSV") {
        CSVFileWriter csvWriter;
        csvWriter.writeToFile(service.getCoatList(), fileName.toStdString());
    }
    else if (selectedFormat == "HTML") {
        HTMLFileWriter htmlWriter;
        htmlWriter.writeToFile(service.getCoatList(), fileName.toStdString());
    }
}

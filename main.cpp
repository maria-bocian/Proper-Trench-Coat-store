#include "UserUi.h"
#include "UserService.h"
#include <QApplication>
#include <QMainWindow>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include "AdminUi.h"
#include "AdminService.h"
#include "TrenchRepo.h"


class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr) : QMainWindow(parent),
        repo("coats.txt"), adminService(repo), userService(repo) {
        // Set up the main widget and layout
        QWidget* centralWidget = new QWidget(this);
        QVBoxLayout* layout = new QVBoxLayout(centralWidget);

        // Create buttons for Administrator and User modes
        QPushButton* adminButton = new QPushButton("Administrator Mode", this);
        QPushButton* userButton = new QPushButton("User Mode", this);
        QPushButton* exitButton = new QPushButton("Exit", this);

        // Add buttons to the layout
        layout->addWidget(adminButton);
        layout->addWidget(userButton);
        layout->addWidget(exitButton);

        // Set the central widget
        setCentralWidget(centralWidget);

        // Connect button signals to slots
        connect(adminButton, &QPushButton::clicked, this, &MainWindow::openAdminMode);
        connect(userButton, &QPushButton::clicked, this, &MainWindow::openUserMode);
        connect(exitButton, &QPushButton::clicked, this, &MainWindow::close);
    }

private slots:
    void openAdminMode() {
        AdminUi* adminUi = new AdminUi(adminService, this);
        adminUi->setAttribute(Qt::WA_DeleteOnClose);
        adminUi->show();
    }

    void openUserMode() {
        UserUI* userUi = new UserUI(userService, this);
        userUi->setAttribute(Qt::WA_DeleteOnClose);
        userUi->show();
    }

private:
    CoatRepo repo;
    AdminService adminService;
    UserService userService;
};

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    MainWindow mainWindow;
    mainWindow.setWindowTitle("Trench Coat Management");
    mainWindow.resize(400, 200);
    mainWindow.show();

    return app.exec();
}

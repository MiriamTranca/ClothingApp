#include <QApplication>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QLabel>
#include <iostream>

#include "AdminWindow.h" 
#include "UserWindow.h"
#include "FileRepository.h"
#include "MemoryRepository.h"
#include "Service.h"
#include "Basket.h"
#include "TrenchCoat.h"  

class Setup;

QWidget* createMainMenu(Service& service) {
    QWidget* menu = new QWidget;
    menu->setWindowTitle("Trench Coat Store");
    QVBoxLayout* layout = new QVBoxLayout(menu);

    QPushButton* adminBtn = new QPushButton("Admin Mode");
    QPushButton* userBtn = new QPushButton("User Mode");

    layout->addWidget(adminBtn);
    layout->addWidget(userBtn);

    QObject::connect(adminBtn, &QPushButton::clicked, [&]() {
        AdminWindow* adminWin = new AdminWindow(service);
        adminWin->setAttribute(Qt::WA_DeleteOnClose);
        adminWin->show();
        });

    QObject::connect(userBtn, &QPushButton::clicked, [&]() {
        UserWindow* userWin = new UserWindow(service);
        userWin->setAttribute(Qt::WA_DeleteOnClose);
        userWin->show();
    });
    
    return menu;
}

class Setup : public QWidget {
    Q_OBJECT

private:
    int repoChoice = 0;
    int basketChoice = 0;

    void checkIfComplete() {
        if (repoChoice > 0 && basketChoice > 0) {
            emit setupComplete(repoChoice, basketChoice);  
            this->close();
        }
    }

public:
    Setup() {
        setWindowTitle("Trench Coat Store Setup");
        resize(300, 200);
        QVBoxLayout* mainLayout = new QVBoxLayout(this);

        QLabel* repoLabel = new QLabel("Select repository type:");
        mainLayout->addWidget(repoLabel);

        QPushButton* memoryButton = new QPushButton("Memory Repository");
        QPushButton* fileButton = new QPushButton("File Repository");
        mainLayout->addWidget(memoryButton);
        mainLayout->addWidget(fileButton);

        QLabel* basketLabel = new QLabel("Select basket type:");
        mainLayout->addWidget(basketLabel);

        QPushButton* csvButton = new QPushButton("CSV Basket");
        QPushButton* htmlButton = new QPushButton("HTML Basket");
        mainLayout->addWidget(csvButton);
        mainLayout->addWidget(htmlButton);

        connect(memoryButton, &QPushButton::clicked, [=]() { repoChoice = 1; checkIfComplete(); });
        connect(fileButton, &QPushButton::clicked, [=]() { repoChoice = 2; checkIfComplete(); });
        connect(csvButton, &QPushButton::clicked, [=]() { basketChoice = 1; checkIfComplete(); });
        connect(htmlButton, &QPushButton::clicked, [=]() { basketChoice = 2; checkIfComplete(); });
    }

signals:
    void setupComplete(int repoChoice, int basketChoice);
};


int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    Setup wizard;

    QObject::connect(&wizard, &Setup::setupComplete, [&app](int repoChoice, int basketChoice) {
        IRepository* repo = nullptr;
        if (repoChoice == 1) {
            auto* memRepo = new MemoryRepository;
            memRepo->addTrenchCoat(TrenchCoat("S", "black", 100, 3, "https://imgur.com/a/W8YA8jU"));
            memRepo->addTrenchCoat(TrenchCoat("M", "blue", 150, 5, "https://imgur.com/a/8oOnv38"));
            memRepo->addTrenchCoat(TrenchCoat("L", "red", 200, 3, "https://imgur.com/a/LKxWkyA"));
            memRepo->addTrenchCoat(TrenchCoat("XL", "black", 100, 6, "https://imgur.com/a/c57sazD"));
            memRepo->addTrenchCoat(TrenchCoat("S", "red", 120, 2, "https://imgur.com/a/7I21VuC"));
            repo = memRepo;
        }
        else {
            repo = new FileRepository();  
        }

        FileBasket* basket = nullptr;
        if (basketChoice == 1)
            basket = new CSVBasket("basket.csv");
        else
            basket = new HTMLBasket("basket.html");

        Service* service = new Service(*repo, *basket);

        QWidget* mainMenu = createMainMenu(*service);
        mainMenu->setAttribute(Qt::WA_DeleteOnClose);
        mainMenu->resize(300, 100);
        mainMenu->show();

        
        QObject::connect(&app, &QApplication::aboutToQuit, [repo, basket, service]() {
            delete repo;
            delete basket;
            delete service;
            });
        });

    wizard.show();
    return app.exec();
}

#include "main.moc"  
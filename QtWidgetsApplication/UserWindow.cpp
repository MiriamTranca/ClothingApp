#include "UserWindow.h"
#include <QMessageBox>
#include <QLabel>
#include <QDesktopServices> \
#include <QUrl>

UserWindow::UserWindow(Service& service) : service(service)
{
	QVBoxLayout* mainlayout = new QVBoxLayout(this);

	QHBoxLayout* buttonLayout = new QHBoxLayout(this);
	displayBySizeBtn = new QPushButton("Display By Size", this);
	seeBasketBtn = new QPushButton("See Basket", this);

	buttonLayout->addWidget(displayBySizeBtn);
	buttonLayout->addWidget(seeBasketBtn);

	mainlayout->addLayout(buttonLayout);

    QHBoxLayout* sizeLayout = new QHBoxLayout();
    QLabel* sizeLabel = new QLabel("Size:", this);
    inputSize = new QLineEdit(this);
    sizeLayout->addWidget(sizeLabel);
    sizeLayout->addWidget(inputSize);
    mainlayout->addLayout(sizeLayout);

    coatInfoLabel = new QLabel(this);
    coatInfoLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    coatInfoLabel->setStyleSheet(R"(
    QLabel {
        background: qlineargradient(
            x1: 0, y1: 0,
            x2: 0, y2: 1,
            stop: 0 #2196F3, 
            stop: 1 #4CAF50
        );
        border: 1px solid #aaa;
        padding: 10px;
        border-radius: 10px;
    }
)");
    mainlayout->addWidget(coatInfoLabel);


    displayButtonsLayout = new QHBoxLayout();

    goToNextBtn = new QPushButton("Go to Next", this);
    addToBasketBtn = new QPushButton("Add to Basket", this);
    exitBtn = new QPushButton("Exit", this);

    displayButtonsLayout->addWidget(goToNextBtn);
    displayButtonsLayout->addWidget(addToBasketBtn);
    displayButtonsLayout->addWidget(exitBtn);

    QWidget* buttonContainer = new QWidget(this);
    buttonContainer->setLayout(displayButtonsLayout);
    buttonContainer->hide();  

    mainlayout->addWidget(buttonContainer);  

    connect(displayBySizeBtn, &QPushButton::clicked, this, [this, buttonContainer]() {
            QString size = inputSize->text();
            filteredCoats.clear();
            currentIndex = 0;

            for (const auto& coat : this->service.getTrenchCoatsService()) {
                if (size.isEmpty() || QString::fromStdString(coat.getSize()) == size)
                    filteredCoats.push_back(coat);
            }

            if (filteredCoats.empty()) {
                QMessageBox::information(this, "No Results", "No trench coats found for the selected size.");
                return;
            }

            displayBySizeBtn->hide();
            seeBasketBtn->hide();
            buttonContainer->show();
            updateCoatInfo();

        });
    connect(seeBasketBtn, &QPushButton::clicked, this, &UserWindow::handleShowBasket);
    connect(goToNextBtn, &QPushButton::clicked, this, &UserWindow::handleGoToNext);
    connect(addToBasketBtn, &QPushButton::clicked, this, &UserWindow::handleAddToBasket);
    connect(exitBtn, &QPushButton::clicked, this, [this, buttonContainer]() {
        displayBySizeBtn->show();
        seeBasketBtn->show();
        buttonContainer->hide();
        coatInfoLabel->clear();
        });
}

void UserWindow::updateCoatInfo()
{
    if (filteredCoats.empty()) return;

    const TrenchCoat& coat = filteredCoats[currentIndex];
    QString info = QString("Size: %1\nColor: %2\nPrice: %3\nQuantity: %4\nPhotograph: %5")
        .arg(QString::fromStdString(coat.getSize()))
        .arg(QString::fromStdString(coat.getColor()))
        .arg(coat.getPrice())
        .arg(coat.getQuantity())
        .arg(QString::fromStdString(coat.getPhotograph()));
    coatInfoLabel->setText(info);

    
    QDesktopServices::openUrl(QUrl(QString::fromStdString(coat.getPhotograph())));
}

void UserWindow::handleShowBasket()
{
    service.displayBasket();
}

void UserWindow::handleDisplayBySize()
{
	goToNextBtn->show();
	addToBasketBtn->show();
}

void UserWindow::handleGoToNext()
{
    if (filteredCoats.empty()) return;
    currentIndex = (currentIndex + 1) % filteredCoats.size();
    updateCoatInfo();   
}

void UserWindow::handleAddToBasket()
{
    if (filteredCoats.empty()) return;

    TrenchCoat& coat = filteredCoats[currentIndex];

    try {
        if (coat.getQuantity() > 0) {
            service.addCoatToBasket(coat);
            service.updateTrenchCoatService(coat.getPhotograph(), coat.getPrice(), coat.getQuantity() - 1);
            coat.setQuantity(coat.getQuantity() - 1);

            if (coat.getQuantity() == 0) {
                QMessageBox::information(this, "Out of Stock", "This coat is now out of stock.");
            }

            updateCoatInfo();
        }
        else {
            throw std::invalid_argument("Coat out of stock");
        }
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Add to basket error", e.what());
    }
}




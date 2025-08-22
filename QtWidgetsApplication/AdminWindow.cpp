#include "AdminWindow.h"
#include <QMessageBox>
#include <qlabel.h>
#include "Service.h"
#include <QComboBox>

void AdminWindow::setInputsVisible(bool size, bool color, bool price, bool quantity, bool photograph)
{
    sizeInput->setVisible(size);
    colorInput->setVisible(color);
    priceInput->setVisible(price);
    quantityInput->setVisible(quantity);
    photoInput->setVisible(photograph);

    inputLabels[0]->setVisible(size);     
    inputLabels[1]->setVisible(color);    
    inputLabels[2]->setVisible(price);    
    inputLabels[3]->setVisible(quantity); 
    inputLabels[4]->setVisible(photograph);

    sizeInput->clear();
    colorInput->clear();
    priceInput->clear();
    quantityInput->clear();
    photoInput->clear();
}

AdminWindow::AdminWindow(Service& service): service(service)
{
    QVBoxLayout* mainlayout = new QVBoxLayout(this);

    table = new QTableWidget(this);
    mainlayout->addWidget(table);

    QHBoxLayout* buttonLayout = new QHBoxLayout();

    showAllBtn = new QPushButton("Show All", this);
    addBtn = new QPushButton("Add", this);
    updateBtn = new QPushButton("Update", this);
    deleteBtn = new QPushButton("Delete", this);

    buttonLayout->addWidget(showAllBtn);
    buttonLayout->addWidget(addBtn);
    buttonLayout->addWidget(updateBtn);
    buttonLayout->addWidget(deleteBtn);

    mainlayout->addLayout(buttonLayout);
    
    connect(showAllBtn, &QPushButton::clicked, this, &AdminWindow::showAll);
    connect(addBtn, &QPushButton::clicked, this, &AdminWindow::prepareAdd);
    connect(updateBtn, &QPushButton::clicked, this, &AdminWindow::prepareUpdate);
    connect(deleteBtn, &QPushButton::clicked, this, &AdminWindow::prepareDelete);
    box = new QComboBox(this);
    box->addItem("Detailed");
    box->addItem("Short");
    buttonLayout->addWidget(box);
    connect(box, &QComboBox::currentTextChanged, this, &AdminWindow::comboBox);

    formContainer = new QWidget(this);
    formContainer->setVisible(false);
    mainlayout->addWidget(formContainer);

    QVBoxLayout* formLayout = new QVBoxLayout(formContainer);
    QStringList labelNames = { "Size:", "Color:", "Price:", "Quantity:", "Photograph:" };
    std::vector<QLineEdit**> inputs = { &sizeInput, &colorInput, &priceInput, &quantityInput, &photoInput };

    for (int i = 0; i < labelNames.size(); ++i) {
        QLabel* label = new QLabel(labelNames[i], this);
        QLineEdit* input = new QLineEdit(this);

        inputLabels.push_back(label);
        *(inputs[i]) = input;

        QHBoxLayout* rowLayout = new QHBoxLayout();
        rowLayout->addWidget(label);
        rowLayout->addWidget(input);
        formLayout->addLayout(rowLayout);
    }

    doneBtn = new QPushButton("Done", this);
    formLayout->addWidget(doneBtn);

    connect(doneBtn, &QPushButton::clicked, this, [this]() {
        switch (current) {
        case Add: handleAdd(); break;
        case Update: handleUpdate(); break;
        case Delete: handleDelete(); break;
        default: break;
        }
        });
}

void AdminWindow::prepareAdd()
{
    setInputsVisible(true, true, true, true, true);
    current = Add;
    formContainer->setVisible(true);

}

void AdminWindow::prepareUpdate()
{
    setInputsVisible(false, false, true, true, true);
    current = Update;
    formContainer->setVisible(true);
}

void AdminWindow::prepareDelete()
{   
    setInputsVisible(false, false, false, false, true);
    current = Delete;
    formContainer->setVisible(true);
}

void AdminWindow::showAll()
{
        auto coats = service.getTrenchCoatsService();
        table->setRowCount(static_cast<int>(coats.size()));
        table->setColumnCount(5);
        QStringList headers = { "Size", "Color", "Price", "Quantity", "Photo" };
        table->setHorizontalHeaderLabels(headers);

        for (int i = 0; i < coats.size(); ++i) {
            table->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(coats[i].getSize())));
            table->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(coats[i].getColor())));
            table->setItem(i, 2, new QTableWidgetItem(QString::number(coats[i].getPrice())));
            table->setItem(i, 3, new QTableWidgetItem(QString::number(coats[i].getQuantity())));
            table->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(coats[i].getPhotograph())));
        }
        table->resizeColumnsToContents();
        formContainer->setVisible(false);
        current = None;
}

void AdminWindow::handleAdd() {
    try {
        bool ok1, ok2;
        int price = priceInput->text().toInt(&ok1);
        int quantity = quantityInput->text().toInt(&ok2);
        if (!ok1 || !ok2)
            throw std::runtime_error("Price and Quantity must be valid integers.");

        TrenchCoat coat(
            sizeInput->text().toStdString(),
            colorInput->text().toStdString(),
            price,
            quantity,
            photoInput->text().toStdString()
        );
        service.addTrenchCoatService(coat);
        showAll();
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Add Error", e.what());
    }
}

void AdminWindow::handleUpdate() {
    try {
        bool ok1, ok2;
        int price = priceInput->text().toInt(&ok1);
        int quantity = quantityInput->text().toInt(&ok2);
        if (!ok1 || !ok2)
            throw std::runtime_error("Price and Quantity must be valid integers.");

        service.updateTrenchCoatService(photoInput->text().toStdString(), price, quantity);
        showAll();
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Update Error", e.what());
    }
}

void AdminWindow::handleDelete() {
    try {
        service.deleteTrenchCoatService(photoInput->text().toStdString());
        showAll();
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Delete Error", e.what());
    }
}

void AdminWindow::comboBox()
{
        if (box->currentText() == "Detailed") {
            auto coats = service.getTrenchCoatsService();
            table->setRowCount(static_cast<int>(coats.size()));
            table->setColumnCount(5);
            QStringList headers = { "Size", "Color", "Price", "Quantity", "Photo" };
            table->setHorizontalHeaderLabels(headers);

            for (int i = 0; i < coats.size(); ++i) {
                table->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(coats[i].getSize())));
                table->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(coats[i].getColor())));
                table->setItem(i, 2, new QTableWidgetItem(QString::number(coats[i].getPrice())));
                table->setItem(i, 3, new QTableWidgetItem(QString::number(coats[i].getQuantity())));
                table->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(coats[i].getPhotograph())));
            }
            table->resizeColumnsToContents();
            formContainer->setVisible(false);
            current = None;
        }
        else if (box->currentText() == "Short") {
            auto coats = service.getTrenchCoatsService();
            table->setRowCount(static_cast<int>(coats.size()));
            table->setColumnCount(1);
            QStringList headers = { "Photo" };
            table->setHorizontalHeaderLabels(headers);

            for (int i = 0; i < coats.size(); ++i) {

                table->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(coats[i].getPhotograph())));
            }
            table->resizeColumnsToContents();
            formContainer->setVisible(false);
            current = None;
        }

}

#pragma once
#include "Service.h"
#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <qlabel.h>

class UserWindow : public QWidget
{
	Q_OBJECT

private:
	Service service;
	QTableWidget* table;
	QPushButton* displayBySizeBtn;
	QPushButton* seeBasketBtn;
	QPushButton* goToNextBtn;
	QPushButton* addToBasketBtn;
	QPushButton* exitBtn;

	std::vector<TrenchCoat> filteredCoats;
	int currentIndex = 0;

	QLabel* coatInfoLabel;
	QLineEdit* inputSize;

	QHBoxLayout* displayButtonsLayout;
public:
	UserWindow(Service& service);
private slots:

	void handleShowBasket();
	void handleDisplayBySize();
	void handleGoToNext();
	void handleAddToBasket();
	void updateCoatInfo();

};


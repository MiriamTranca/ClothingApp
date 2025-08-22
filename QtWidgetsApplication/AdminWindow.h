#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <qlabel.h>
#include "Service.h"

class AdminWindow: public QWidget
{
	Q_OBJECT
private:
	enum OperationMode {None, Add, Update, Delete};
	OperationMode current = OperationMode::None;

	Service service;
	QTableWidget* table;

	QComboBox* box;

	QLineEdit* sizeInput;
	QLineEdit* colorInput;
	QLineEdit* priceInput;
	QLineEdit* quantityInput;
	QLineEdit* photoInput;

	std::vector<QLabel*> inputLabels;

	QPushButton* showAllBtn;
	QPushButton* addBtn;
	QPushButton* updateBtn;
	QPushButton* deleteBtn;

	QWidget* formContainer;
	QPushButton* doneBtn;

	void setInputsVisible(bool size, bool color, bool price, bool quantity, bool photograph);

public:
	AdminWindow(Service& service);
private slots:
	void showAll();
	void prepareAdd();
	void prepareDelete();
	void prepareUpdate();
	void handleAdd();
	void handleUpdate();
	void handleDelete();
	void comboBox();
};


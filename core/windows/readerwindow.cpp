#include "readerwindow.h"

#include "../lists/readerlist.h"

#define MAX_STRING_LEN 100
#define MAX_BIRTHYEAR_LEN 4

ReaderWindow::ReaderWindow(QWidget* parent)
    : QWidget(parent), ui(new Ui::ReaderWindow), model(new QStandardItemModel(this)) {
    ui->setupUi(this);

    ui->readersTableView->setModel(model);

    connect(ui->addReaderButton, &QPushButton::clicked, this, &ReaderWindow::addReader);
    connect(ui->removeReaderButton, &QPushButton::clicked, this, &ReaderWindow::removeReader);
    connect(ui->clearListButton, &QPushButton::clicked, this, &ReaderWindow::clearList);
    connect(ui->returnButton, &QPushButton::clicked, this, &ReaderWindow::returnToMenu);
    connect(ui->searchLineEdit, &QLineEdit::textChanged, this, &ReaderWindow::searchReaders);

    ui->fullNameLineEdit->setMaxLength(MAX_STRING_LEN);
    ui->birthYearLineEdit->setMaxLength(MAX_BIRTHYEAR_LEN);
    QIntValidator* validator = new QIntValidator(1900, QDate::currentDate().year(), this);
    ui->birthYearLineEdit->setValidator(validator);
    ui->addressLineEdit->setMaxLength(MAX_STRING_LEN);
    ui->profPlaceLineEdit->setMaxLength(MAX_STRING_LEN);

    clearInput();
    refreshTable();
}

ReaderWindow::~ReaderWindow() { delete ui; }

void ReaderWindow::refreshTable() {
    model->clear();
    model->setHorizontalHeaderLabels(QStringList() << "Номер билета" << "ФИО" << "Год рождения" << "Адрес"
                                                   << "Место работы/учебы");

    for (Reader* reader : ReaderList::getReaders()) {
        QList<QStandardItem*> row;
        row.append(new QStandardItem(reader->ticketNumber));
        row.append(new QStandardItem(reader->name));
        row.append(new QStandardItem(QString::number(reader->birthYear)));
        row.append(new QStandardItem(reader->address));
        row.append(new QStandardItem(reader->profPlace));

        for (QStandardItem* item : row) {
            item->setEditable(false);
        }

        model->appendRow(row);
    }

    ui->readersTableView->resizeColumnsToContents();
    ui->readersTableView->horizontalHeader()->setStretchLastSection(true);
    ui->readersTableView->resizeRowsToContents();
}

void ReaderWindow::clearInput() {
    ui->fullNameLineEdit->clear();
    ui->birthYearLineEdit->clear();
    ui->addressLineEdit->clear();
    ui->profPlaceLineEdit->clear();
    ui->accessComboBox->setCurrentIndex(0);
}

void ReaderWindow::addReader() {
    try {
        QString access{};
        switch (ui->accessComboBox->currentIndex()) {
            case 0:
                access = "А";
                break;
            case 1:
                access = "Ч";
                break;
            case 2:
                access = "В";
                break;
        }

        ReaderList::addReader(ReaderList::getNextId(), access, QDate::currentDate().year(),
                              ui->fullNameLineEdit->text().trimmed(), ui->birthYearLineEdit->text().toInt(),
                              ui->addressLineEdit->text().trimmed(), ui->profPlaceLineEdit->text().trimmed());

        refreshTable();
        clearInput();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    }
}

void ReaderWindow::removeReader() {
    QModelIndexList selectedIndexes = ui->readersTableView->selectionModel()->selectedRows();

    if (selectedIndexes.isEmpty()) {
        QMessageBox::warning(this, "Предупреждение", "Выберите читателя для удаления");
        return;
    }

    int row = selectedIndexes.first().row();
    QString ticketNumber = model->item(row, 0)->text();
    Reader* reader = ReaderList::findReaderByTicket(ticketNumber);

    if (!reader) {
        QMessageBox::warning(this, "Ошибка", "Читатель не найден");
        return;
    }

    if (reader->issuedBook) {
        QMessageBox::warning(this, "Ошибка", "Нельзя удалить пользователя, пока ему выдана книга");
        return;
    }

    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Подтверждение");
    msgBox.setText("Вы уверены, что хотите удалить выбранного читателя?");
    QPushButton* yesButton = msgBox.addButton("Да", QMessageBox::YesRole);
    QPushButton* noButton = msgBox.addButton("Нет", QMessageBox::NoRole);
    msgBox.setDefaultButton(noButton);
    msgBox.exec();

    try {
        if (msgBox.clickedButton() == yesButton) {
            ReaderList::removeReader(reader);
            refreshTable();
        }
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    }
}

void ReaderWindow::clearList() {
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Подтверждение");
    msgBox.setText("Вы уверены, что хотите полностью очистить список читателей? (Отмена этого действия невозможна)");
    QPushButton* yesButton = msgBox.addButton("Да", QMessageBox::YesRole);
    QPushButton* noButton = msgBox.addButton("Нет", QMessageBox::NoRole);
    msgBox.setDefaultButton(noButton);
    msgBox.exec();

    try {
        if (msgBox.clickedButton() == yesButton) {
            ReaderList::clear();
            refreshTable();
        }
    } catch (const std::logic_error& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    }
}

void ReaderWindow::searchReaders() {
    QString query = ui->searchLineEdit->text().trimmed();
    model->clear();
    model->setHorizontalHeaderLabels(QStringList() << "Номер билета" << "ФИО" << "Год рождения" << "Адрес"
                                                   << "Место работы/учебы");

    QList<Reader*> foundReaders;

    // Проверяем, похоже ли на номер билета (например, "А1234-25")
    QRegularExpression ticketRegex("^[АВЧ]\\d{4}-\\d{2}$", QRegularExpression::CaseInsensitiveOption);
    if (ticketRegex.match(query).hasMatch()) {
        Reader* reader = ReaderList::findReaderByTicket(query);
        if (reader) foundReaders.append(reader);
    } else {
        // Поиск по ФИО с использованием Боуера-Мура
        foundReaders = ReaderList::searchByNameBM(query);
    }

    for (Reader* reader : foundReaders) {
        QList<QStandardItem*> row;
        row.append(new QStandardItem(reader->ticketNumber));
        row.append(new QStandardItem(reader->name));
        row.append(new QStandardItem(QString::number(reader->birthYear)));
        row.append(new QStandardItem(reader->address));
        row.append(new QStandardItem(reader->profPlace));
        for (QStandardItem* item : row) item->setEditable(false);
        model->appendRow(row);
    }

    if (foundReaders.isEmpty()) {
        model->clear();
        QList<QStandardItem*> row;
        model->setHorizontalHeaderLabels(QStringList() << "Результат поиска");
        row.append(new QStandardItem("Читателей не найдено."));
        row.first()->setEditable(false);
        model->appendRow(row);
        // QMessageBox::information(this, "Результат поиска", "Читателей не найдено.");
    }

    ui->readersTableView->resizeColumnsToContents();
    ui->readersTableView->horizontalHeader()->setStretchLastSection(true);
    ui->readersTableView->resizeRowsToContents();
}

void ReaderWindow::returnToMenu() { emit returnToMainMenu(); }

#include "issuewindow.h"

#include "../lists/issuelist.h"

IssueWindow::IssueWindow(QWidget* parent)
    : QWidget(parent), ui(new Ui::IssueWindow), model(new QStandardItemModel(this)) {
    ui->setupUi(this);

    ui->issuesTableView->setModel(model);

    // Устанавливаем текущую дату
    ui->issueDateEdit->setDate(QDate::currentDate());

    // Подключаем сигналы и слоты
    connect(ui->issueBookButton, &QPushButton::clicked, this, &IssueWindow::issueBook);
    connect(ui->returnBookButton, &QPushButton::clicked, this, &IssueWindow::returnBook);
    connect(ui->returnButton, &QPushButton::clicked, this, &IssueWindow::returnToMenu);

    ui->bookComboBox->addItem("-- Выберите книгу --", -1);
    ui->readerComboBox->addItem("-- Выберите читателя --", -1);

    refreshData();
}

IssueWindow::~IssueWindow() { delete ui; }

void IssueWindow::refreshData() {
    updateReaderComboBox();
    updateBookComboBox();
    refreshTable();
}

void IssueWindow::refreshTable() {
    model->clear();
    model->setHorizontalHeaderLabels(QStringList()
                                     << "ID" << "Читатель" << "Книга" << "Дата выдачи" << "Дата возврата" << "Статус");

    ui->issuesTableView->setColumnHidden(0, true);
    for (Issue* issue : IssueList::toQList()) {
        QList<QStandardItem*> row;

        row.append(new QStandardItem(QString::number(issue->id)));

        Reader* reader = ReaderList::findReaderByIdNum(issue->readerId);
        QString id =
            QString("%1%2-%3").arg(reader->idAccess).arg(reader->idNum, 4, 10, QChar('0')).arg(reader->regYear % 100);
        QString readerTableItem = QString("%1 (%2)").arg(id).arg(reader->name);
        row.append(new QStandardItem(readerTableItem));

        Book* book = BookList::findBookById(issue->bookId);
        QString genreid =
            QString("%1.%2").arg(book->genreid / 1000, 3, 10, QChar('0')).arg(book->genreid % 1000, 3, 10, QChar('0'));
        QString bookTableItem = QString("%1 (%2 - %3)").arg(genreid).arg(book->title).arg(book->author);
        row.append(new QStandardItem(bookTableItem));
        row.append(new QStandardItem(issue->issueDate.toString("dd.MM.yyyy")));
        row.append(new QStandardItem(issue->isReturned ? issue->returnDate.toString("dd.MM.yyyy") : "-"));
        row.append(new QStandardItem(issue->isReturned ? "Возвращена" : "Выдана"));

        for (QStandardItem* item : row) {
            item->setEditable(false);
        }

        model->appendRow(row);
    }

    ui->issuesTableView->resizeColumnsToContents();
    ui->issuesTableView->horizontalHeader()->setStretchLastSection(true);
    ui->issuesTableView->resizeRowsToContents();
}

void IssueWindow::updateBookComboBox() {
    ui->bookComboBox->clear();
    ui->bookComboBox->addItem("-- Выберите книгу --", -1);
    int readerId = ui->readerComboBox->currentData().toInt();
    for (const Book* book : BookList::getBooks()) {
        if (book->copyStock > 0) {
            QString genreid = QString("%1.%2")
                                  .arg(book->genreid / 1000, 3, 10, QChar('0'))
                                  .arg(book->genreid % 1000, 3, 10, QChar('0'));
            QString itemText = QString("%1 (%2 - %3)").arg(genreid).arg(book->title).arg(book->author);
            ui->bookComboBox->addItem(itemText, book->genreid);
        }
    }
}

void IssueWindow::updateReaderComboBox() {
    ui->readerComboBox->clear();
    ui->readerComboBox->addItem("-- Выберите читателя --", -1);
    for (Reader* reader : ReaderList::getReaders()) {
        // if (!reader.issuedBook || reader.issuedBook->copyStock > 0) {
        QString id =
            QString("%1%2-%3").arg(reader->idAccess).arg(reader->idNum, 4, 10, QChar('0')).arg(reader->regYear % 100);
        QString itemText = QString("%1 (%2)").arg(id).arg(reader->name);
        ui->readerComboBox->addItem(itemText, reader->idNum);
        // }
    }
    updateBookComboBox();
}

void IssueWindow::clearInput() {
    ui->readerComboBox->setCurrentIndex(0);
    ui->bookComboBox->setCurrentIndex(0);
}

void IssueWindow::issueBook() {
    int readerId = ui->readerComboBox->currentData().toInt();
    int bookId = ui->bookComboBox->currentData().toInt();

    if (readerId == -1 || bookId == -1) {
        QMessageBox::warning(this, "Ошибка", "Выберите читателя и книгу");
        return;
    }

    // Проверяем, не выдана ли уже книга этому читателю
    for (Issue* issue : IssueList::toQList()) {
        if (issue->readerId == readerId && issue->bookId == bookId && !issue->isReturned) {
            QMessageBox::warning(this, "Ошибка", "Эта книга уже выдана данному читателю");
            return;
        }
    }

    // Создаем новую запись о выдаче
    try {
        IssueList::addIssue(readerId, bookId, ui->issueDateEdit->date());
        refreshData();
        clearInput();
    } catch (const std::logic_error& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    }
}

void IssueWindow::returnBook() {
    QModelIndexList selectedIndexes = ui->issuesTableView->selectionModel()->selectedRows();

    if (selectedIndexes.isEmpty()) {
        QMessageBox::warning(this, "Предупреждение", "Выберите запись о выдаче для возврата");
        return;
    }

    int row = selectedIndexes.first().row();

    int id = model->item(row, 0)->text().toInt();
    Issue* issue = IssueList::findIssueById(id);

    if (!issue) {
        QMessageBox::warning(this, "Ошибка", "Запись о выдаче не найдена");
        return;
    }
    if (issue->isReturned) {
        QMessageBox::warning(this, "Предупреждение", "Книга уже возвращена");
        return;
    }

    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Подтверждение");
    msgBox.setText("Вы уверены, что хотите отметить книгу как возвращенную?");
    QPushButton* yesButton = msgBox.addButton("Да", QMessageBox::YesRole);
    QPushButton* noButton = msgBox.addButton("Нет", QMessageBox::NoRole);
    msgBox.setDefaultButton(noButton);
    msgBox.exec();

    if (msgBox.clickedButton() == yesButton) {
        // Отмечаем книгу как возвращенную
        issue->isReturned = true;
        issue->returnDate = QDate::currentDate();

        // Отмечаем книгу как доступную
        Book* book = BookList::findBookById(issue->bookId);
        if (book && book->copyStock != book->copy) {
            book->copyStock++;
        }
        refreshData();
    }
}

void IssueWindow::returnToMenu() { emit returnToMainMenu(); }

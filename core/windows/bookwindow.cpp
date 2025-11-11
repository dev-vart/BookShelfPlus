#include "bookwindow.h"

#include "../lists/booklist.h"

#define MAX_STRING_LEN 100

BookWindow::BookWindow(QWidget* parent) : QWidget(parent), ui(new Ui::BookWindow), model(new QStandardItemModel(this)) {
    ui->setupUi(this);

    ui->booksTableView->setModel(model);

    connect(ui->addBookButton, &QPushButton::clicked, this, &BookWindow::addBook);
    connect(ui->removeBookButton, &QPushButton::clicked, this, &BookWindow::removeBook);
    connect(ui->returnButton, &QPushButton::clicked, this, &BookWindow::returnToMenu);
    connect(ui->clearListButton, &QPushButton::clicked, this, &BookWindow::clearList);
    connect(ui->searchLineEdit, &QLineEdit::textChanged, this, &BookWindow::searchBooks);

    QIntValidator* genreValidator = new QIntValidator(1, 999, this);
    ui->genreLineEdit->setValidator(genreValidator);
    ui->authorLineEdit->setMaxLength(MAX_STRING_LEN);
    ui->titleLineEdit->setMaxLength(MAX_STRING_LEN);
    ui->publisherLineEdit->setMaxLength(MAX_STRING_LEN);
    QIntValidator* yearValidator = new QIntValidator(868, QDate::currentDate().year(), this);
    ui->yearLineEdit->setValidator(yearValidator);
    QIntValidator* copyValidator = new QIntValidator(0, 100, this);
    ui->copyLineEdit->setValidator(copyValidator);

    refreshTable();
}

BookWindow::~BookWindow() { delete ui; }

void BookWindow::refreshTable() {
    model->clear();
    model->setHorizontalHeaderLabels(QStringList()
                                     << "Шифр" << "Автор(ы)" << "Название" << "Издательство" << "Год издания"
                                     << "В наличии" << "Всего");

    for (const Book* book : BookList::getBooks()) {
        QList<QStandardItem*> row;
        QString genreid = QString("%1").arg(book->genreid / 1000, 3, 10, QChar('0')) + "." +
                          QString("%1").arg(book->genreid % 1000, 3, 10, QChar('0'));
        row.append(new QStandardItem(genreid));
        row.append(new QStandardItem(book->author));
        row.append(new QStandardItem(book->title));
        row.append(new QStandardItem(book->publisher));
        row.append(new QStandardItem(QString::number(book->year)));
        row.append(new QStandardItem(QString::number(book->copyStock)));
        row.append(new QStandardItem(QString::number(book->copy)));

        // Делаем строки только для чтения
        for (QStandardItem* item : row) {
            item->setEditable(false);
        }

        model->appendRow(row);
    }

    ui->booksTableView->resizeColumnsToContents();
    ui->booksTableView->horizontalHeader()->setStretchLastSection(true);
}

void BookWindow::clearInput() {
    ui->genreLineEdit->clear();
    ui->authorLineEdit->clear();
    ui->titleLineEdit->clear();
    ui->publisherLineEdit->clear();
    ui->yearLineEdit->clear();
    ui->copyLineEdit->clear();
}

void BookWindow::addBook() {
    try {
        int genreid = ui->genreLineEdit->text().trimmed().toInt() * 1000 +
                      BookList::getNextId(ui->genreLineEdit->text().trimmed().toInt());
        BookList::addBook(genreid, ui->authorLineEdit->text().trimmed(), ui->titleLineEdit->text().trimmed(),
                          ui->publisherLineEdit->text().trimmed(), ui->yearLineEdit->text().trimmed().toInt(),
                          ui->copyLineEdit->text().trimmed().toInt(), ui->copyLineEdit->text().trimmed().toInt());
        refreshTable();
        clearInput();
    } catch (const std::logic_error& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    }
}

void BookWindow::removeBook() {
    QModelIndexList selectedIndexes = ui->booksTableView->selectionModel()->selectedRows();

    if (selectedIndexes.isEmpty()) {
        QMessageBox::warning(this, "Предупреждение", "Выберите книгу для удаления");
        return;
    }

    int row = selectedIndexes.first().row();
    int genreid = model->item(row, 0)->text().mid(0, 3).toInt() * 1000 + model->item(row, 0)->text().mid(4, 3).toInt();
    Book* book = BookList::findBookById(genreid);

    if (!(book)) {
        QMessageBox::warning(this, "Ошибка", "Выберите книгу для удаления");
        return;
    } else if (book->copyStock != book->copy) {
        QMessageBox::warning(this, "Ошибка", "Нельзя удалить книгу, если ее экземпляр(ы) выдан(ы) читателям");
        return;
    }

    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Подтверждение");
    msgBox.setText("Вы уверены, что хотите удалить выбранную книгу?");
    QPushButton* yesButton = msgBox.addButton("Да", QMessageBox::YesRole);
    QPushButton* noButton = msgBox.addButton("Нет", QMessageBox::NoRole);
    msgBox.setDefaultButton(noButton);
    msgBox.exec();

    try {
        if (msgBox.clickedButton() == yesButton) {
            BookList::removeBook(book);
            refreshTable();
        }
    } catch (const std::logic_error& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    }
}

void BookWindow::clearList() {
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Подтверждение");
    msgBox.setText("Вы уверены, что хотите полностью очистить список книг? (Отмена этого действия невозможна)");
    QPushButton* yesButton = msgBox.addButton("Да", QMessageBox::YesRole);
    QPushButton* noButton = msgBox.addButton("Нет", QMessageBox::NoRole);
    msgBox.setDefaultButton(noButton);
    msgBox.exec();

    try {
        if (msgBox.clickedButton() == yesButton) {
            BookList::clear();
            refreshTable();
        }
    } catch (const std::logic_error& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Ошибка", e.what());
    }
}

void BookWindow::returnToMenu() { emit returnToMainMenu(); }

void BookWindow::searchBooks() {
    QString query = ui->searchLineEdit->text().trimmed();
    model->clear();
    model->setHorizontalHeaderLabels(QStringList()
                                     << "Шифр" << "Автор(ы)" << "Название" << "Издательство" << "Год издания"
                                     << "В наличии" << "Всего");

    QList<const Book*> foundBooks;

    // Проверяем, похож ли запрос на шифр (например, "100.001")
    QRegularExpression codeRegex("^\\d{3}\\.\\d{3}$");
    if (codeRegex.match(query).hasMatch()) {
        Book* book = BookList::findBookByCode(query);
        if (book) foundBooks.append(book);
    } else {
        // Поиск по фрагменту автора или названия с Боуэр-Муром
        QList<Book*> books = BookList::searchByAuthorOrTitleBM(query);
        for (Book* b : books) foundBooks.append(b);
    }

    for (const Book* book : foundBooks) {
        QList<QStandardItem*> row;
        QString genreid = QString("%1").arg(book->genreid / 1000, 3, 10, QChar('0')) + "." +
                          QString("%1").arg(book->genreid % 1000, 3, 10, QChar('0'));
        row.append(new QStandardItem(genreid));
        row.append(new QStandardItem(book->author));
        row.append(new QStandardItem(book->title));
        row.append(new QStandardItem(book->publisher));
        row.append(new QStandardItem(QString::number(book->year)));
        row.append(new QStandardItem(QString::number(book->copyStock)));
        row.append(new QStandardItem(QString::number(book->copy)));
        for (QStandardItem* item : row) item->setEditable(false);
        model->appendRow(row);
    }

    if (foundBooks.isEmpty()) {
        model->clear();
        QList<QStandardItem*> row;
        model->setHorizontalHeaderLabels(QStringList() << "Результат поиска");
        row.append(new QStandardItem("Книги по запросу не найдены"));
        row.first()->setEditable(false);
        model->appendRow(row);
        // QMessageBox::information(this, "Результат поиска", "Книги не найдены.");
    }

    ui->booksTableView->resizeColumnsToContents();
    ui->booksTableView->horizontalHeader()->setStretchLastSection(true);
}

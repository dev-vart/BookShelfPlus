#include "issuelist.h"

IssueList::Node* IssueList::head = nullptr;
int IssueList::nextId = 1;

IssueList::IssueList() { loadFromFile(ISSUE_DATA_FILENAME); }
IssueList::~IssueList() { saveToFile(ISSUE_DATA_FILENAME); }

void IssueList::addIssue(int readerId, int bookId, const QDate& issueDate) {
    // Валидация
    Reader* reader = ReaderList::findReaderByIdNum(readerId);
    Book* book = BookList::findBookById(bookId);
    if (!reader) throw std::logic_error("Неверный ID читателя");
    if (!book) throw std::logic_error("Неверный ID книги");
    if (issueDate > QDate::currentDate()) throw std::logic_error("Дата выдачи не может быть больше текущей даты");
    if (book->copyStock <= 0) throw std::logic_error("Все копии этой книги уже выданы");

    book->copyStock--;
    reader->issuedBook = book;

    Issue issue(nextId++, readerId, bookId, issueDate);
    Node* newNode = new Node(issue);
    insertSorted(newNode);
}

void IssueList::insertSorted(Node* newNode) {
    Book* newBook = BookList::findBookById(newNode->data.bookId);
    QString newKey = newBook ? newBook->code : "";

    if (!head) {
        head = newNode;
        return;
    }

    Book* headBook = BookList::findBookById(head->data.bookId);
    QString headKey = headBook ? headBook->code : "";
    if (newKey < headKey) {
        newNode->next = head;
        head = newNode;
        return;
    }

    Node* cur = head;
    while (cur->next) {
        Book* nextBook = BookList::findBookById(cur->next->data.bookId);
        QString nextKey = nextBook ? nextBook->code : "";
        if (newKey < nextKey) break;
        cur = cur->next;
    }
    newNode->next = cur->next;
    cur->next = newNode;
}

Issue* IssueList::findIssueById(int id) {
    Node* cur = head;
    while (cur) {
        if (cur->data.id == id) return &(cur->data);
        cur = cur->next;
    }
    return nullptr;
}

void IssueList::loadFromFile(const QString& filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Не удалось открыть файл для чтения:" << filename;
        return;
    }

    QTextStream in(&file);
    if (!in.atEnd()) in.readLine();  // Пропуск заголовка

    clear();

    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(';');
        if (parts.size() < 6) continue;  // Должно быть как минимум 6 полей

        // Обработка кавычек в полях (если есть)
        for (int i = 0; i < parts.size(); ++i) {
            QString& field = parts[i];
            if (field.startsWith('"') && field.endsWith('"') && field.size() > 1)
                field = field.mid(1, field.size() - 2);
        }

        int id = parts[0].toInt();
        int readerId = parts[1].toInt();
        int bookId = parts[2].toInt();
        QDate issueDate = QDate::fromString(parts[3], Qt::ISODate);
        QDate returnDate = parts[4].isEmpty() ? QDate() : QDate::fromString(parts[4], Qt::ISODate);
        bool isReturned = parts[5].toInt() != 0;

        Issue issue(id, readerId, bookId, issueDate);
        issue.returnDate = returnDate;
        issue.isReturned = isReturned;

        // Обновляем состояние книги и читателя
        Book* book = BookList::findBookById(bookId);
        Reader* reader = ReaderList::findReaderByIdNum(readerId);
        if (book && reader) {
            if (!isReturned) {
                if (book->copyStock <= 0) continue;
                reader->issuedBook = book;
            } else {
                if (reader->issuedBook && reader->issuedBook->genreid == bookId) {
                    reader->issuedBook = nullptr;
                }
            }
        }

        // Вставляем в список с сортировкой включением
        Node* newNode = new Node(issue);
        insertSorted(newNode);

        if (id >= nextId) nextId = id + 1;
    }
    file.close();
}

void IssueList::saveToFile(const QString& filename) {
    // QFile file(filename);
    // if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    //     qWarning() << "Не удалось открыть файл для записи:" << filename;
    //     return;
    // }

    // QTextStream out(&file);
    // out << "id;readerId;bookId;issueDate;returnDate;isReturned\n";

    // for (const Issue& issue : issues) {
    //     QString returnDateStr = issue.returnDate.isValid() ? issue.returnDate.toString(Qt::ISODate) : "";
    //     out << issue.id << ";" << issue.readerId << ";" << issue.bookId << ";" <<
    //     issue.issueDate.toString(Qt::ISODate) << ";" << returnDateStr <<
    //     ";"
    //         << (issue.isReturned ? "1" : "0") << "\n";
    // }

    // file.close();
}

void IssueList::clear() {
    Node* cur = head;
    while (cur) {
        Node* tmp = cur->next;
        delete cur;
        cur = tmp;
    }
    head = nullptr;
    nextId = 1;
}

QList<Issue*> IssueList::toQList() {
    QList<Issue*> result;
    Node* cur = head;
    while (cur) {
        result.append(&(cur->data));
        cur = cur->next;
    }
    return result;
}

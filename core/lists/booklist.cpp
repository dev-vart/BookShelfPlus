#include "booklist.h"

#include <QDebug>

BookAVLTree BookList::tree;
QMap<int, int> BookList::genreMap;

BookList::BookList() { loadFromFile(BOOK_DATA_FILENAME); }
BookList::~BookList() { saveToFile(BOOK_DATA_FILENAME); }

QString BookList::makeCode(int genreid) {
    int genre = genreid / 1000;
    int id = genreid % 1000;
    return QString("%1.%2").arg(genre, 3, 10, QChar('0')).arg(id, 3, 10, QChar('0'));
}

QList<Book*> BookList::getBooks() {
    QList<Book*> result;
    tree.inOrder([&result](Book& book) { result.append(&book); });
    return result;
}

bool BookList::isEmpty() { return tree.size() == 0; }

void BookList::addBook(int genreid, const QString& author, const QString& title, const QString& publisher, int year,
                       int copyStock, int copy) {
    validateInput(genreid, author, title, publisher, year, copyStock, copy);
    QString code = makeCode(genreid);
    Book newBook(code, genreid, author, title, publisher, year, copyStock, copy);
    tree.insert(code, newBook);
    int genre = genreid / 1000;
    genreMap[genre]++;
}

void BookList::validateInput(int genreid, const QString& author, const QString& title, const QString& publisher,
                             int year, int copyStock, int copy) {
    if (author.trimmed().isEmpty()) throw std::logic_error("Поле 'Автор' не может быть пустым");
    if (author.size() > 100) throw std::logic_error("Поле 'Автор' не может быть больше 100 символов");
    if (title.trimmed().isEmpty()) throw std::logic_error("Поле 'Название' не может быть пустым");
    if (title.size() > 100) throw std::logic_error("Поле 'Название' не может быть больше 100 символов");
    if (publisher.trimmed().isEmpty()) throw std::logic_error("Поле 'Издательство' не может быть пустым");
    if (publisher.size() > 100) throw std::logic_error("Поле 'Издательство' не может быть больше 100 символов");
    if (year < 868) throw std::logic_error("Год выпуска книги не может быть меньше 868");
    if (year > QDate::currentDate().year()) throw std::logic_error("Год выпуска книги не может быть больше текущего");
    if (copy < 1) throw std::logic_error("Нельзя добавить книгу, если у нее меньше одного экземпляра");
    if (copy > 100) throw std::logic_error("Нельзя добавить больше 100 копий одной книги");
    if (copyStock > copy) throw std::logic_error("Копий в наличии не может быть больше чем копий всего");
}

void BookList::removeBook(Book* book) {
    if (book && book->copy != book->copyStock)
        throw std::logic_error("Нельзя удалить книгу, если одна или несколько ее копий выданы читателям");
    if (book) tree.remove(book->code);
}

Book* BookList::findBookById(int genreid) {
    QString code = makeCode(genreid);
    return tree.find(code);
}

QList<Book*> BookList::searchByAuthorOrTitleBM(const QString& pattern) { return tree.searchByAuthorOrTitleBM(pattern); }

Book* BookList::findBookByCode(const QString& code) { return tree.find(code); }

void BookList::clear() {
    tree.clear();
    genreMap.clear();
}

int BookList::getNextId(int genre) { return genreMap[genre] + 1; }

void BookList::loadFromFile(const QString& filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning("Не удалось открыть файл для чтения");
        return;
    }
    QTextStream in(&file);
    if (!in.atEnd()) in.readLine();
    clear();

    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(';');
        if (parts.size() < 8) continue;
        for (int i = 0; i < parts.size(); ++i) {
            QString& field = parts[i];
            if (field.startsWith('"') && field.endsWith('"') && field.size() > 1)
                field = field.mid(1, field.size() - 2);
        }
        int genre = parts[0].toInt();
        int id = parts[1].toInt();
        QString author = parts[2];
        QString title = parts[3];
        QString publisher = parts[4];
        int year = parts[5].toInt();
        int copy = parts[6].toInt();
        int copyStock = parts[7].toInt();
        int genreid = genre * 1000 + id;
        QString code = makeCode(genreid);
        Book book(code, genreid, author, title, publisher, year, copyStock, copy);
        try {
            tree.insert(code, book);
            genreMap[genre]++;
        } catch (const std::logic_error&) {
            continue;
        }
    }
    file.close();
}

void BookList::saveToFile(const QString& filename) {
    // QFile file(filename);
    // if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    //     qWarning("Не удалось открыть файл для записи");
    //     return;
    // }
    // QTextStream out(&file);
    // out << "genre;id;author;title;publisher;year;copyStock;copy\n";
    // tree.inOrder([&out](Book& book) {
    //     int genre = book.genreid / 1000;
    //     int id = book.genreid % 1000;
    //     out << genre << ';' << id << ';' << book.author << ';' << book.title << ';' << book.publisher << ';'
    //         << book.year << ';' << book.copyStock << ';' << book.copy << '\n';
    // });
    // file.close();
}

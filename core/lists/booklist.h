#ifndef BOOKLIST_H
#define BOOKLIST_H

#include <QDate>
#include <QFile>
#include <QList>
#include <QMap>
#include <QString>
#include <QStringList>
#include <QTextStream>

#include "bookavltree.h"

#define BOOK_AVAILABLE true
#define BOOK_ISSUED false
#define BOOK_DATA_FILENAME "../../data/bookData.csv"

class BookList {
   public:
    BookList();
    ~BookList();

    static QList<Book*> getBooks();
    static bool isEmpty();
    static void addBook(int genreid, const QString& author, const QString& title, const QString& publisher, int year,
                        int copyStock, int copy);
    static void removeBook(Book* book);
    static void clear();
    static Book* findBookById(int genreid);
    static Book* findBookByCode(const QString& code);
    static void loadFromFile(const QString& filename);
    static void saveToFile(const QString& filename);
    static int getNextId(int genre);
    // Поиск по фрагменту ФИО автора или названия (Боуэр-Мур)
    static QList<Book*> searchByAuthorOrTitleBM(const QString& pattern);

   private:
    static void validateInput(int genreid, const QString& author, const QString& title, const QString& publisher,
                              int year, int copyStock, int copy);
    static BookAVLTree tree;
    static QMap<int, int> genreMap;
    static QString makeCode(int genreid);
};

#endif  // BOOKSLIST_H

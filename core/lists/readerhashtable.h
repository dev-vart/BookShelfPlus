#ifndef READERHASHTABLE_H
#define READERHASHTABLE_H

#include <QList>
#include <QString>
#include <memory>
#include <stdexcept>

#include "booklist.h"

const int TABLE_SIZE = 1000;

struct Reader {
    QString ticketNumber;  // "A0001-24"
    int idNum;
    QString idAccess;
    int regYear;
    QString name;
    int birthYear;
    QString address;
    QString profPlace;
    Book* issuedBook;

    Reader(const QString& ticketNumber, int idNum, const QString& idAccess, int regYear, const QString& name,
           int birthYear, const QString& address, const QString& profPlace, Book* issuedBook)
        : ticketNumber(ticketNumber),
          idNum(idNum),
          idAccess(idAccess),
          regYear(regYear),
          name(name),
          birthYear(birthYear),
          address(address),
          profPlace(profPlace),
          issuedBook(issuedBook) {}
};

class ReaderHashTable {
   public:
    ReaderHashTable();
    ~ReaderHashTable();
    void add(const Reader& reader);
    void remove(const QString& ticketNumber);
    Reader* find(const QString& ticketNumber);
    void clear();
    QList<Reader*> all() const;
    QList<Reader*> searchByNameBM(const QString& pattern) const;
    static QString makeTicketNumber(const QString& idAccess, int idNum, int regYear);

   private:
    struct Slot {
        std::unique_ptr<Reader> reader;
        bool deleted = false;
    };

    Slot table[TABLE_SIZE];

    int hash(const QString& ticketNumber) const;
    int probe(const QString& ticketNumber, int& foundIndex) const;
    bool boyerMooreSearch(const QString& text, const QString& pattern) const;
};

#endif  // READERHASHTABLE_H

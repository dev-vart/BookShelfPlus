#ifndef READERLIST_H
#define READERLIST_H

#include <QDate>
#include <QDebug>
#include <QFile>
#include <QList>
#include <QRegularExpression>
#include <QString>
#include <QTextStream>

#include "readerhashtable.h"

#define READER_DATA_FILENAME "../../data/readerData.csv"

class ReaderList {
   public:
    ReaderList();
    ~ReaderList();

    static QList<Reader*> getReaders() { return table.all(); }
    static bool isEmpty() { return table.all().isEmpty(); }
    static void addReader(int idNum, const QString& idAccess, int regYear, const QString& name, int birthYear,
                          const QString& address, const QString& profPlace);
    static void removeReader(Reader* reader);
    static void clear() { table.clear(); }
    static Reader* findReaderById(int idNum, const QString& idAccess, int regYear);
    static Reader* findReaderByTicket(const QString& ticketNumber);
    static Reader* findReaderByIdNum(int idNum);
    static QList<Reader*> searchByNameBM(const QString& pattern);
    static void loadFromFile(const QString& filename);
    static void saveToFile(const QString& filename);
    static int getNextId() { return nextId; }

   private:
    static ReaderHashTable table;
    static int nextId;
    static void validateInput(int idNum, const QString& idAccess, int regYear, const QString& name, int birthYear,
                              const QString& address, const QString& profPlace);
};

#endif  // READERSLIST_H

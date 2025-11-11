#include "readerhashtable.h"

ReaderHashTable::ReaderHashTable() {}
ReaderHashTable::~ReaderHashTable() { clear(); }

int ReaderHashTable::hash(const QString& ticketNumber) const {
    uint h = 0;
    for (QChar c : ticketNumber) h = h * 31 + c.unicode();
    return h % TABLE_SIZE;
}

// Возвращает индекс найденного элемента, либо -1. foundIndex — куда вставлять, если не найден.
int ReaderHashTable::probe(const QString& ticketNumber, int& foundIndex) const {
    int h = hash(ticketNumber);
    int i = 0;
    int firstDeleted = -1;
    while (i < TABLE_SIZE) {
        int idx = (h + i * i) % TABLE_SIZE;
        if (!table[idx].reader) {
            if (table[idx].deleted) {
                if (firstDeleted == -1) firstDeleted = idx;
                i++;
                continue;
            }
            foundIndex = (firstDeleted != -1) ? firstDeleted : idx;
            return -1;  // not found
        }
        if (table[idx].reader->ticketNumber == ticketNumber) {
            foundIndex = idx;
            return idx;  // found
        }
        i++;
    }
    foundIndex = -1;
    return -1;  // table full
}

void ReaderHashTable::add(const Reader& reader) {
    int foundIndex = -1;
    if (probe(reader.ticketNumber, foundIndex) != -1)
        throw std::logic_error("Читатель с таким номером билета уже существует");
    if (foundIndex == -1) throw std::overflow_error("Хэш-таблица переполнена");
    table[foundIndex].reader = std::make_unique<Reader>(reader);
    table[foundIndex].deleted = false;
}

void ReaderHashTable::remove(const QString& ticketNumber) {
    int foundIndex = -1;
    if (probe(ticketNumber, foundIndex) == -1) throw std::logic_error("Читатель с таким номером билета не найден");
    table[foundIndex].reader.reset();
    table[foundIndex].deleted = true;
}

Reader* ReaderHashTable::find(const QString& ticketNumber) {
    int foundIndex = -1;
    if (probe(ticketNumber, foundIndex) == -1) return nullptr;
    return table[foundIndex].reader.get();
}

void ReaderHashTable::clear() {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        table[i].reader.reset();
        table[i].deleted = false;
    }
}

QList<Reader*> ReaderHashTable::all() const {
    QList<Reader*> result;
    for (int i = 0; i < TABLE_SIZE; ++i)
        if (table[i].reader) result.append(table[i].reader.get());
    return result;
}

// Реализация Боуера-Мура (только "плохой символ", для поиска подстроки)
bool ReaderHashTable::boyerMooreSearch(const QString& text, const QString& pattern) const {
    int n = text.size();
    int m = pattern.size();
    if (m == 0) return true;
    QMap<QChar, int> badChar;
    for (int i = 0; i < m - 1; ++i) badChar[pattern[i]] = m - 1 - i;
    int s = 0;
    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0 && pattern[j] == text[s + j]) --j;
        if (j < 0) return true;
        int shift = badChar.value(text[s + j], m);
        s += qMax(1, shift);
    }
    return false;
}

QList<Reader*> ReaderHashTable::searchByNameBM(const QString& pattern) const {
    QList<Reader*> result;
    QString lowerPattern = pattern.toLower();
    for (int i = 0; i < TABLE_SIZE; ++i) {
        if (table[i].reader) {
            QString name = table[i].reader->name.toLower();
            if (boyerMooreSearch(name, lowerPattern)) {
                result.append(table[i].reader.get());
            }
        }
    }
    return result;
}

QString ReaderHashTable::makeTicketNumber(const QString& idAccess, int idNum, int regYear) {
    return QString("%1%2-%3")
        .arg(idAccess)
        .arg(QString::number(idNum).rightJustified(4, '0'))
        .arg(regYear % 100, 2, 10, QChar('0'));
}

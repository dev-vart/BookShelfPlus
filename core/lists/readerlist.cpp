#include "readerlist.h"

ReaderHashTable ReaderList::table;
int ReaderList::nextId = 1;

ReaderList::ReaderList() { loadFromFile(READER_DATA_FILENAME); }

ReaderList::~ReaderList() { saveToFile(READER_DATA_FILENAME); }

void ReaderList::addReader(int idNum, const QString& idAccess, int regYear, const QString& name, int birthYear,
                           const QString& address, const QString& profPlace) {
    validateInput(idNum, idAccess, regYear, name, birthYear, address, profPlace);
    QString ticketNumber = ReaderHashTable::makeTicketNumber(idAccess, idNum, regYear);
    Reader reader(ticketNumber, idNum, idAccess, regYear, name, birthYear, address, profPlace, nullptr);
    table.add(reader);
    nextId++;
}

void ReaderList::validateInput(int idNum, const QString& idAccess, int regYear, const QString& name, int birthYear,
                               const QString& address, const QString& profPlace) {
    if (name.trimmed().isEmpty()) throw std::logic_error("Поле 'ФИО' не может быть пустым");
    if (name.size() > 100) throw std::logic_error("Поле 'ФИО' не может быть больше 100 символов");
    QRegularExpression nameRegex("^[А-Яа-яЁёA-Za-z\\s]+$");
    if (!nameRegex.match(name).hasMatch()) throw std::logic_error("ФИО должно содержать только буквы и пробелы");
    if (birthYear < 1900) throw std::logic_error("Год рождения не может быть меньше 1900 года");
    if (birthYear > QDate::currentDate().year())
        throw std::logic_error("Год рождения не может быть больше текущего года");
    if (address.trimmed().isEmpty()) throw std::logic_error("Поле 'Адрес' не может быть пустым");
    if (address.size() > 100) throw std::logic_error("Поле 'Адрес' не может быть больше 100 символов");
    if (profPlace.isEmpty()) throw std::logic_error("Поле 'Место работы/учёбы' не может быть пустым");
    if (profPlace.size() > 100) throw std::logic_error("Поле 'Место работы/учёбы' не может быть больше 100 символов");
}

void ReaderList::removeReader(Reader* reader) {
    if (reader && reader->issuedBook) {
        throw std::logic_error("Нельзя удалить читателя, пока ему выдана книга");
    }
    if (reader) {
        table.remove(reader->ticketNumber);
    }
}

Reader* ReaderList::findReaderById(int idNum, const QString& idAccess, int regYear) {
    QString ticketNumber = ReaderHashTable::makeTicketNumber(idAccess, idNum, regYear);
    return table.find(ticketNumber);
}

Reader* ReaderList::findReaderByTicket(const QString& ticketNumber) { return table.find(ticketNumber); }

Reader* ReaderList::findReaderByIdNum(int idNum) {
    for (Reader* reader : table.all()) {
        if (reader->idNum == idNum) {
            return reader;
        }
    }
    return nullptr;
}

QList<Reader*> ReaderList::searchByNameBM(const QString& pattern) { return table.searchByNameBM(pattern); }

void ReaderList::loadFromFile(const QString& filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning("Не удалось открыть файл для чтения");
        return;
    }

    QTextStream in(&file);
    if (!in.atEnd()) in.readLine();
    table.clear();
    nextId = 1;

    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(';');
        if (parts.size() < 8) continue;

        int idNum = parts[0].toInt();
        QString idAccess = parts[1].trimmed();
        int regYear = parts[2].toInt();
        QString name = parts[3].trimmed();
        int birthYear = parts[4].toInt();
        QString address = parts[5].trimmed();
        QString profPlace = parts[6].trimmed();
        int issuedBookId = parts[7].toInt();
        Book* issuedBook = (issuedBookId != -1) ? BookList::findBookById(issuedBookId) : nullptr;
        QString ticketNumber = ReaderHashTable::makeTicketNumber(idAccess, idNum, regYear);

        try {
            validateInput(idNum, idAccess, regYear, name, birthYear, address, profPlace);
            Reader reader(ticketNumber, idNum, idAccess, regYear, name, birthYear, address, profPlace, issuedBook);
            table.add(reader);
            if (idNum >= nextId) nextId = idNum + 1;
        } catch (const std::exception&) {
            continue;
        }
    }
    file.close();
}

void ReaderList::saveToFile(const QString& filename) {
    // QFile file(filename);
    // if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    //     qWarning("Не удалось открыть файл для записи");
    //     return;
    // }

    // QTextStream out(&file);
    // out << "id;name;address;phone;issuedBookId\n";

    // for (const Reader& reader : readers) {
    //     // Если в поле есть точка с запятой — заключаем его в кавычки
    //     auto escapeField = [](const QString& field) -> QString {
    //         if (field.contains(';') || field.contains('"')) {
    //             return "\"" + field + "\"";
    //         }
    //         return field;
    //     };

    //     int issuedBookId = (reader.issuedBook) ? reader.issuedBook->id : -1;
    //     out << reader.id << ";" << escapeField(reader.name) << ";" << escapeField(reader.address) << ";" <<
    //     escapeField(reader.phone) << ";"
    //         << issuedBookId << "\n";
    // }
    // file.close();
}

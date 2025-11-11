#ifndef ISSUELIST_H
#define ISSUELIST_H

#include <QDate>
#include <QList>
#include <QString>

#include "booklist.h"
#include "readerlist.h"

#define ISSUE_DATA_FILENAME "../../data/issueData.csv"

struct Issue {
    int id;
    int readerId;
    int bookId;
    QDate issueDate;
    QDate returnDate;
    bool isReturned;

    Issue() : id(0), readerId(0), bookId(0), isReturned(false) {}
    Issue(int id, int readerId, int bookId, const QDate& issueDate)
        : id(id), readerId(readerId), bookId(bookId), issueDate(issueDate), isReturned(false) {}
};

class IssueList {
   public:
    IssueList();
    ~IssueList();

    static void addIssue(int readerId, int bookId, const QDate& issueDate = QDate::currentDate());
    static Issue* findIssueById(int id);
    static void clear();
    static QList<Issue*> toQList();
    static int getNextId() { return nextId; }
    static void loadFromFile(const QString& filename);
    static void saveToFile(const QString& filename);

   private:
    struct Node {
        Issue data;
        Node* next;
        Node(const Issue& issue) : data(issue), next(nullptr) {}
    };
    static Node* head;
    static int nextId;

    static void insertSorted(Node* newNode);
};

#endif  // ISSUELIST_H

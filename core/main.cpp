#include <QApplication>

#include "lists/booklist.h"
#include "lists/issuelist.h"
#include "lists/readerlist.h"
#include "windows/mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    BookList bookList;
    ReaderList readerList;
    IssueList issueList;

    return app.exec();
}

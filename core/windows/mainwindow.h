#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QKeyEvent>
#include <QMainWindow>
#include <QStackedWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class BookWindow;
class ReaderWindow;
class IssueWindow;

class MainWindow : public QMainWindow {
    Q_OBJECT

   public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void showBookWindow();
    void showReaderWindow();
    void showIssueWindow();
    void returnToMainMenu();

   private:
    Ui::MainWindow *ui;
    QStackedWidget *stackedWidget;
    BookWindow *booksWindow;
    ReaderWindow *readersWindow;
    IssueWindow *issueBookWindow;

    void setupConnections();
    void keyPressEvent(QKeyEvent *event);
};

#endif  // MAINWINDOW_H

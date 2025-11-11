#ifndef BOOKWINDOW_H
#define BOOKWINDOW_H

#include <QDate>
#include <QList>
#include <QMessageBox>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QString>
#include <QWidget>

#include "ui_bookwindow.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class BookWindow;
}
QT_END_NAMESPACE

class BookWindow : public QWidget {
    Q_OBJECT

   public:
    explicit BookWindow(QWidget* parent = nullptr);
    ~BookWindow();
    void refreshTable();

   signals:
    void returnToMainMenu();

   private slots:
    void addBook();
    void removeBook();
    void clearList();
    void returnToMenu();
    void searchBooks();

   private:
    void setupModel();
    void clearInput();

   private:
    Ui::BookWindow* ui;
    QStandardItemModel* model;
};

#endif  // BOOKSWINDOW_H

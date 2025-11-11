#ifndef READERWINDOW_H
#define READERWINDOW_H

#include <QList>
#include <QMessageBox>
#include <QRegularExpression>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QString>
#include <QWidget>

#include "ui_readerwindow.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class ReaderWindow;
}
QT_END_NAMESPACE

class ReaderWindow : public QWidget {
    Q_OBJECT

   public:
    explicit ReaderWindow(QWidget* parent = nullptr);
    ~ReaderWindow();
    void refreshTable();

   signals:
    void returnToMainMenu();

   private slots:
    void addReader();
    void removeReader();
    void clearList();
    void returnToMenu();
    void searchReaders();

   private:
    void setupModel();
    void clearInput();

   private:
    Ui::ReaderWindow* ui;
    QStandardItemModel* model;
};

#endif  // READERSWINDOW_H

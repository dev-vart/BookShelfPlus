#ifndef ISSUEBOOKWINDOW_H
#define ISSUEBOOKWINDOW_H

#include <QComboBox>
#include <QDate>
#include <QMessageBox>
#include <QStandardItemModel>
#include <QWidget>

#include "ui_issuewindow.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class IssueWindow;
}
QT_END_NAMESPACE

class IssueWindow : public QWidget {
    Q_OBJECT

   public:
    explicit IssueWindow(QWidget *parent = nullptr);
    ~IssueWindow();
    void refreshData();
    void refreshTable();

   signals:
    void returnToMainMenu();

   private slots:
    void issueBook();
    void returnBook();
    void returnToMenu();

   private:
    void setupModel();
    void clearInput();
    void updateReaderComboBox();
    void updateBookComboBox();
    QString getReaderName(int readerId);
    QString getBookTitle(int bookId);

   private:
    Ui::IssueWindow *ui;
    QStandardItemModel *model;
};

#endif  // ISSUEBOOKSWINDOW_H

#include "mainwindow.h"

#include "bookwindow.h"
#include "issuewindow.h"
#include "readerwindow.h"
#include "ui/ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow),
      booksWindow(nullptr),
      readersWindow(nullptr),
      issueBookWindow(nullptr) {
    ui->setupUi(this);

    stackedWidget = ui->stackedWidget;

    // Создаем окна для управления сущностями
    booksWindow = new BookWindow();
    readersWindow = new ReaderWindow();
    issueBookWindow = new IssueWindow();

    // Добавляем окна в stacked widget
    stackedWidget->addWidget(booksWindow);
    stackedWidget->addWidget(readersWindow);
    stackedWidget->addWidget(issueBookWindow);

    setupConnections();
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::setupConnections() {
    // Подключаем кнопки главного меню
    connect(ui->booksButton, &QPushButton::clicked, this, &MainWindow::showBookWindow);
    connect(ui->readersButton, &QPushButton::clicked, this, &MainWindow::showReaderWindow);
    connect(ui->issueBooksButton, &QPushButton::clicked, this, &MainWindow::showIssueWindow);

    // Подключаем сигналы возврата в главное меню от дочерних окон
    connect(booksWindow, &BookWindow::returnToMainMenu, this, &MainWindow::returnToMainMenu);
    connect(readersWindow, &ReaderWindow::returnToMainMenu, this, &MainWindow::returnToMainMenu);
    connect(issueBookWindow, &IssueWindow::returnToMainMenu, this, &MainWindow::returnToMainMenu);
}

void MainWindow::showBookWindow() {
    booksWindow->refreshTable();
    stackedWidget->setCurrentWidget(booksWindow);
}

void MainWindow::showReaderWindow() {
    readersWindow->refreshTable();
    stackedWidget->setCurrentWidget(readersWindow);
}

void MainWindow::showIssueWindow() {
    // Обновляем данные в окне выдачи книг
    issueBookWindow->refreshData();
    issueBookWindow->refreshTable();
    stackedWidget->setCurrentWidget(issueBookWindow);
}

void MainWindow::returnToMainMenu() { stackedWidget->setCurrentIndex(0); }

void MainWindow::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Escape) {
        if (stackedWidget->currentIndex() == 0) {
            close();
        } else {
            returnToMainMenu();
        }
    } else {
        QMainWindow::keyPressEvent(event);
    }
}

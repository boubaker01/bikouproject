#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QtSql/QSqlDatabase>
#include <QDebug>
#include "connection.h"
#include <QtSql/QSqlError>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QSqlDatabase db = Connection::getDB();
    if (!db.isOpen()) {
        qDebug() << "DB Connection Failed:" << db.lastError().text();
    } else {
        qDebug() << "DB Connected";
    }

    tabWidget = ui->tabWidget;

    // Remove default tabs if any
    while (tabWidget->count() > 0)
        tabWidget->removeTab(0);

    // Store pointers
    clientTab = new ClientTab(db, this);
    livreurTab = new LivreurTab(db, this);

    tabWidget->addTab(clientTab, "Clients");
    tabWidget->addTab(livreurTab, "Livreurs");
    setCentralWidget(tabWidget);

    // Connect signal -> slot
    connect(clientTab, &ClientTab::clientsChanged,
            livreurTab, &LivreurTab::refreshClientsComboPublic); // Use public wrapper
}

MainWindow::~MainWindow()
{
    delete ui;
}

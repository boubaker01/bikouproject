#ifndef CLIENTTAB_H
#define CLIENTTAB_H

#include <QWidget>
#include <QSqlDatabase>
#include "client.h" // your client class

namespace Ui {
class ClientTab;
}

class ClientTab : public QWidget
{
    Q_OBJECT

public:
    explicit ClientTab(QSqlDatabase db, QWidget *parent = nullptr);
    ~ClientTab();

signals:
    void clientsChanged(); // <-- new signal

private slots:
    void on_addButton_clicked();
    void on_updateButton_clicked();
    void on_deleteButton_clicked();
    void on_searchButton_clicked();
    void on_triButton_clicked();
    void on_exportButton_clicked();

private:
    Ui::ClientTab *ui;
    QSqlDatabase db;
    Client client;
};

#endif // CLIENTTAB_H

#ifndef LIVREURTAB_H
#define LIVREURTAB_H

#include <QWidget>
#include <QtSql/QSqlDatabase>
#include "Livreur.h"

namespace Ui {
class LivreurTab;
}

class LivreurTab : public QWidget
{
    Q_OBJECT

public:
    explicit LivreurTab(QSqlDatabase db, QWidget *parent = nullptr);
    ~LivreurTab();

private slots:
    void on_addButton_clicked();
    void on_updateButton_clicked();
    void on_deleteButton_clicked();
    void on_searchButton_clicked();
    void on_triButton_clicked();
    void on_exportButton_clicked();

private:
    Ui::LivreurTab *ui;
    Livreur livreur;
    QSqlDatabase db;

    void refreshClientsCombo(int currentClientId = -1); // Keep selection if needed
    void syncLineEditsWithSelection();

public slots:
    void refreshClientsComboPublic() { refreshClientsCombo(); }
};

#endif // LIVREURTAB_H

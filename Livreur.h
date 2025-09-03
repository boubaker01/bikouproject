#ifndef LIVREUR_H
#define LIVREUR_H

#include <QtSql/QSqlDatabase>
#include <QString>

class Livreur {
public:
    int id_livreur;
    QString nom, adresse, email;
    int id_client;

    bool create();
    bool read(int id);
    bool update();
    bool remove();

private:
    int getNextId(const QString& table, const QString& column);
};

#endif // LIVREUR_H

#ifndef CLIENT_H
#define CLIENT_H

#include <QtSql/QSqlDatabase>
#include <QString>

class Client {
public:
    int id_client;
    QString nom, adresse, email;

    bool create();
    bool read(int id);
    bool update();
    bool remove();

private:
    int getNextId(const QString& table, const QString& column);
};

#endif // CLIENT_H

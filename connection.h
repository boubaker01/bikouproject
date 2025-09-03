#ifndef CONNECTION_H
#define CONNECTION_H

#include <QtSql/QSqlDatabase>

class Connection {
public:
    static QSqlDatabase getDB();
};

#endif // CONNECTION_H

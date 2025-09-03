#include "connection.h"
#include <QtSql/QSqlDatabase>
#include <QSqlError>
#include <QDebug>

QSqlDatabase Connection::getDB() {
    static QSqlDatabase db;
    if (db.isValid()) return db;

    db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("Source_Projet2A");
    db.setUserName("bikou");
    db.setPassword("bikou01");
    if (!db.open()) {
        qDebug() << "DB Failed:" << db.lastError().text();
    } else {
        qDebug() << "DB Connected";
    }
    return db;
}

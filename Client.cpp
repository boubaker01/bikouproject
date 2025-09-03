#include "Client.h"
#include "connection.h"
#include <QtSql/QSqlQuery>
#include <QSqlError>
#include <QMessageBox>

bool Client::create() {
    if (nom.isEmpty() || adresse.isEmpty() || email.isEmpty()) {
        QMessageBox::warning(nullptr, "Input Error", "NOM, ADRESSE, and EMAIL are required.");
        return false;
    }
    id_client = getNextId("BIKOU.CLIENTS", "ID_CLIENT");

    QSqlQuery query(Connection::getDB());
    query.prepare("INSERT INTO BIKOU.CLIENTS (ID_CLIENT, NOM, ADRESSE, EMAIL) "
                  "VALUES (:id, :nom, :adresse, :email)");
    query.bindValue(":id", id_client);
    query.bindValue(":nom", nom);
    query.bindValue(":adresse", adresse);
    query.bindValue(":email", email);
    return query.exec();
}

bool Client::read(int id) {
    QSqlQuery query(Connection::getDB());
    query.prepare("SELECT * FROM BIKOU.CLIENTS WHERE ID_CLIENT = :id");
    query.bindValue(":id", id);
    if (query.exec() && query.next()) {
        id_client = query.value("ID_CLIENT").toInt();
        nom = query.value("NOM").toString();
        adresse = query.value("ADRESSE").toString();
        email = query.value("EMAIL").toString();
        return true;
    }
    return false;
}

bool Client::update() {
    if (nom.isEmpty() || adresse.isEmpty() || email.isEmpty()) {
        QMessageBox::warning(nullptr, "Input Error", "NOM, ADRESSE, and EMAIL are required.");
        return false;
    }
    QSqlQuery query(Connection::getDB());
    query.prepare("UPDATE BIKOU.CLIENTS SET NOM = :nom, ADRESSE = :adresse, EMAIL = :email "
                  "WHERE ID_CLIENT = :id");
    query.bindValue(":id", id_client);
    query.bindValue(":nom", nom);
    query.bindValue(":adresse", adresse);
    query.bindValue(":email", email);
    return query.exec();
}

bool Client::remove() {
    QSqlQuery query(Connection::getDB());
    query.prepare("DELETE FROM BIKOU.CLIENTS WHERE ID_CLIENT = :id");
    query.bindValue(":id", id_client);
    return query.exec();
}

int Client::getNextId(const QString& table, const QString& column) {
    QSqlQuery query(Connection::getDB());
    query.prepare(QString("SELECT COALESCE(MAX(%1), 0) + 1 FROM %2").arg(column).arg(table));
    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }
    return 1; // Default if query fails
}

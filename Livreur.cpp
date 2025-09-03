#include "Livreur.h"
#include "connection.h"
#include <QtSql/QSqlQuery>
#include <QSqlError>
#include <QMessageBox>

bool Livreur::create() {
    if (nom.isEmpty() || adresse.isEmpty() || email.isEmpty() || id_client <= 0) {
        QMessageBox::warning(nullptr, "Input Error", "NOM, ADRESSE, EMAIL, and ID_CLIENT are required.");
        return false;
    }
    id_livreur = getNextId("BIKOU.LIVREURS", "ID_LIVREUR");

    QSqlQuery query(Connection::getDB());
    query.prepare("INSERT INTO BIKOU.LIVREURS (ID_LIVREUR, NOM, ADRESSE, EMAIL, ID_CLIENT) "
                  "VALUES (:id, :nom, :adresse, :email, :client)");
    query.bindValue(":id", id_livreur);
    query.bindValue(":nom", nom);
    query.bindValue(":adresse", adresse);
    query.bindValue(":email", email);
    query.bindValue(":client", id_client);
    return query.exec();
}

bool Livreur::read(int id) {
    QSqlQuery query(Connection::getDB());
    query.prepare("SELECT * FROM BIKOU.LIVREURS WHERE ID_LIVREUR = :id");
    query.bindValue(":id", id);
    if (query.exec() && query.next()) {
        id_livreur = query.value("ID_LIVREUR").toInt();
        nom = query.value("NOM").toString();
        adresse = query.value("ADRESSE").toString();
        email = query.value("EMAIL").toString();
        id_client = query.value("ID_CLIENT").toInt();
        return true;
    }
    return false;
}

bool Livreur::update() {
    if (nom.isEmpty() || adresse.isEmpty() || email.isEmpty() || id_client <= 0) {
        QMessageBox::warning(nullptr, "Input Error", "NOM, ADRESSE, EMAIL, and ID_CLIENT are required.");
        return false;
    }
    QSqlQuery query(Connection::getDB());
    query.prepare("UPDATE BIKOU.LIVREURS SET NOM = :nom, ADRESSE = :adresse, EMAIL = :email, ID_CLIENT = :client "
                  "WHERE ID_LIVREUR = :id");
    query.bindValue(":id", id_livreur);
    query.bindValue(":nom", nom);
    query.bindValue(":adresse", adresse);
    query.bindValue(":email", email);
    query.bindValue(":client", id_client);
    return query.exec();
}

bool Livreur::remove() {
    QSqlQuery query(Connection::getDB());
    query.prepare("DELETE FROM BIKOU.LIVREURS WHERE ID_LIVREUR = :id");
    query.bindValue(":id", id_livreur);
    return query.exec();
}

int Livreur::getNextId(const QString& table, const QString& column) {
    QSqlQuery query(Connection::getDB());
    query.prepare(QString("SELECT COALESCE(MAX(%1), 0) + 1 FROM %2").arg(column).arg(table));
    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }
    return 1; // Default if query fails
}

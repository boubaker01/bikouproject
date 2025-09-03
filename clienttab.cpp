#include "clienttab.h"
#include "ui_clienttab.h"
#include <QSqlTableModel>
#include <QSqlRecord>
#include <QFile>
#include <QFileDialog>
#include <QMessageBox>
#include <QItemSelectionModel>
#include <QSqlQuery>

ClientTab::ClientTab(QSqlDatabase db, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ClientTab)
    , db(db)
{
    ui->setupUi(this);
    // Fill sorting combo box
    ui->comboTri->addItem("Nom");
    ui->comboTri->addItem("ID");
    ui->comboTri->addItem("Email");

    // Setup model
    QSqlTableModel *model = new QSqlTableModel(this, db);
    model->setTable("BIKOU.CLIENTS");
    model->select();
    ui->tableView->setModel(model);

    // Auto-fill QLineEdits when selecting a row
    QItemSelectionModel *selectionModel = ui->tableView->selectionModel();
    connect(selectionModel, &QItemSelectionModel::currentRowChanged,
            this, [this, model](const QModelIndex &current, const QModelIndex &){
                if (!current.isValid()) return;
                int row = current.row();
                ui->nomLineEdit1->setText(model->record(row).value("NOM").toString());
                ui->adresseLineEdit1->setText(model->record(row).value("ADRESSE").toString());
                ui->emailLineEdit1->setText(model->record(row).value("EMAIL").toString());
            });
}

ClientTab::~ClientTab()
{
    delete ui;
}

void ClientTab::on_addButton_clicked()
{
    client.nom = ui->nomLineEdit1->text().trimmed();
    client.adresse = ui->adresseLineEdit1->text().trimmed();
    client.email = ui->emailLineEdit1->text().trimmed();

    if (client.nom.isEmpty() || client.adresse.isEmpty() || client.email.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "All fields are required.");
        return;
    }

    // Duplicate check
    QSqlQuery query(db);
    query.prepare("SELECT COUNT(*) FROM BIKOU.CLIENTS WHERE NOM = :nom AND EMAIL = :email");
    query.bindValue(":nom", client.nom);
    query.bindValue(":email", client.email);
    query.exec();
    query.next();
    if (query.value(0).toInt() > 0) {
        QMessageBox::warning(this, "Duplicate Error", "Client with same name and email already exists.");
        return;
    }

    if (client.create()) {
        QSqlTableModel *model = qobject_cast<QSqlTableModel*>(ui->tableView->model());
        if (model) { model->setFilter(""); model->select();}


        // Clear QLineEdits after add
        ui->nomLineEdit1->clear();
        ui->adresseLineEdit1->clear();
        ui->emailLineEdit1->clear();

        emit clientsChanged();

        // Optional: refresh LivreurTab combobox if pointer exists
        // if (livreurTab) livreurTab->refreshClientCombo();
    }
}

void ClientTab::on_updateButton_clicked()
{
    QModelIndex index = ui->tableView->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "Selection Error", "Please select a client to update.");
        return;
    }

    QSqlTableModel *model = qobject_cast<QSqlTableModel*>(ui->tableView->model());
    if (!model) return;

    int row = index.row();
    client.id_client = model->record(row).value("ID_CLIENT").toInt();
    client.nom = ui->nomLineEdit1->text().trimmed();
    client.adresse = ui->adresseLineEdit1->text().trimmed();
    client.email = ui->emailLineEdit1->text().trimmed();

    if (client.nom.isEmpty() || client.adresse.isEmpty() || client.email.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "All fields are required.");
        return;
    }

    // Duplicate check (excluding current ID)
    QSqlQuery dupCheck(db);
    dupCheck.prepare("SELECT COUNT(*) FROM BIKOU.CLIENTS WHERE NOM = :nom AND EMAIL = :email AND ID_CLIENT != :id");
    dupCheck.bindValue(":nom", client.nom);
    dupCheck.bindValue(":email", client.email);
    dupCheck.bindValue(":id", client.id_client);
    dupCheck.exec();
    dupCheck.next();
    if (dupCheck.value(0).toInt() > 0) {
        QMessageBox::warning(this, "Duplicate Error", "Another client with same name and email exists.");
        return;
    }

    if (client.update()) {
        model->setFilter("");
        model->select();
        QMessageBox::information(this, "Success", "Client updated successfully.");

        // Clear QLineEdits after update
        ui->nomLineEdit1->clear();
        ui->adresseLineEdit1->clear();
        ui->emailLineEdit1->clear();

        emit clientsChanged();

    } else {
        QMessageBox::warning(this, "Update Failed", "Failed to update client.");
    }
}

void ClientTab::on_searchButton_clicked()
{
    QString keyword = ui->lineSearch->text().trimmed();

    QSqlTableModel *model = qobject_cast<QSqlTableModel*>(ui->tableView->model());
    if (!model) return;

    if (keyword.isEmpty()) {
        // Reset to full table if search field is empty
        model->setFilter("");
    } else {
        // Search in multiple columns
        QString filter = QString(
                             "NOM LIKE '%%1%' OR ADRESSE LIKE '%%1%' OR EMAIL LIKE '%%1%'"
                             ).arg(keyword);

        model->setFilter(filter);
    }

    model->select();
}

void ClientTab::on_triButton_clicked()
{
    QString critere = ui->comboTri->currentText();
    QSqlTableModel *model = qobject_cast<QSqlTableModel*>(ui->tableView->model());
    if (!model) return;

    if (critere == "Nom") {
        model->setSort(model->fieldIndex("NOM"), Qt::AscendingOrder);
    } else if (critere == "ID") {
        model->setSort(model->fieldIndex("ID_CLIENT"), Qt::AscendingOrder);
    } else if (critere == "Email") {
        model->setSort(model->fieldIndex("EMAIL"), Qt::AscendingOrder);
    }

    model->setFilter("");
    model->select(); // Refresh with sorting applied
}

void ClientTab::on_exportButton_clicked()
{
    QSqlTableModel *model = qobject_cast<QSqlTableModel*>(ui->tableView->model());
    if (!model) return;

    QString fileName = QFileDialog::getSaveFileName(this, "Save CSV", "", "*.csv");
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Cannot open file for writing.");
        return;
    }

    QTextStream out(&file);

    // Header
    QStringList headers;
    for (int c = 0; c < model->columnCount(); ++c)
        headers << model->headerData(c, Qt::Horizontal).toString();
    out << headers.join(",") << "\n";

    // Data
    for (int r = 0; r < model->rowCount(); ++r) {
        QStringList row;
        for (int c = 0; c < model->columnCount(); ++c)
            row << model->record(r).value(c).toString();
        out << row.join(",") << "\n";
    }

    file.close();
    QMessageBox::information(this, "Success", "CSV exported successfully.");
}


void ClientTab::on_deleteButton_clicked()
{
    QModelIndex index = ui->tableView->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "Selection Error", "Please select a client to delete.");
        return;
    }

    QSqlTableModel *model = qobject_cast<QSqlTableModel*>(ui->tableView->model());
    if (!model) return;

    int row = index.row();
    client.id_client = model->record(row).value("ID_CLIENT").toInt();

    if (client.remove()) {
        model->setFilter("");
        model->select();
        QMessageBox::information(this, "Success", "Client deleted successfully.");

        // Clear QLineEdits after delete
        ui->nomLineEdit1->clear();
        ui->adresseLineEdit1->clear();
        ui->emailLineEdit1->clear();

        emit clientsChanged();


    } else {
        QMessageBox::warning(this, "Delete Failed", "Cannot delete client. Remove linked livreur first.");
    }
}

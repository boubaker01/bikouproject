#include "livreurtab.h"
#include "ui_livreurtab.h"
#include <QSqlQuery>
#include <QSqlTableModel>
#include <QSqlRecord>
#include <QFile>
#include <QFileDialog>
#include <QMessageBox>
#include <QItemSelectionModel>

LivreurTab::LivreurTab(QSqlDatabase db, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LivreurTab)
    , db(db)
{
    ui->setupUi(this);
    ui->comboTri->addItem("Nom");
    ui->comboTri->addItem("ID");
    ui->comboTri->addItem("Email");

    // Setup table model
    QSqlTableModel *model = new QSqlTableModel(this, db);
    model->setTable("BIKOU.LIVREURS");
    model->select();
    ui->tableView->setModel(model);

    // Sync QLineEdits when selecting a row
    syncLineEditsWithSelection();

    // Initial combobox load
    refreshClientsCombo();
}

LivreurTab::~LivreurTab()
{
    delete ui;
}

// Refresh the clients combobox, optionally keeping a selection
void LivreurTab::refreshClientsCombo(int currentClientId)
{
    ui->clientComboBox->clear();
    ui->clientComboBox->addItem("Unassigned", -1);

    QSqlQuery query(db);
    query.exec("SELECT ID_CLIENT, NOM FROM BIKOU.CLIENTS "
               "WHERE ID_CLIENT NOT IN (SELECT ID_CLIENT FROM BIKOU.LIVREURS WHERE ID_CLIENT IS NOT NULL)");

    while (query.next()) {
        ui->clientComboBox->addItem(query.value("NOM").toString(), query.value("ID_CLIENT").toInt());
    }

    // Preserve previous selection if it exists
    if (currentClientId != -1) {
        int index = ui->clientComboBox->findData(currentClientId);
        if (index != -1) ui->clientComboBox->setCurrentIndex(index);
    }
}

// Sync line edits with table selection
void LivreurTab::syncLineEditsWithSelection()
{
    QSqlTableModel *model = qobject_cast<QSqlTableModel*>(ui->tableView->model());
    if (!model) return;

    QItemSelectionModel *selectionModel = ui->tableView->selectionModel();
    connect(selectionModel, &QItemSelectionModel::currentRowChanged,
            this, [this, model](const QModelIndex &current, const QModelIndex &){
                if (!current.isValid()) return;
                int row = current.row();
                ui->nomLineEdit->setText(model->record(row).value("NOM").toString());
                ui->adresseLineEdit->setText(model->record(row).value("ADRESSE").toString());
                ui->emailLineEdit->setText(model->record(row).value("EMAIL").toString());

                // Set combobox to current client
                QVariant clientId = model->record(row).value("ID_CLIENT");
                int id = clientId.isNull() ? -1 : clientId.toInt();
                refreshClientsCombo(id);
            });
}

// Add a new livreur (with duplicate check)
void LivreurTab::on_addButton_clicked()
{
    livreur.nom = ui->nomLineEdit->text().trimmed();
    livreur.adresse = ui->adresseLineEdit->text().trimmed();
    livreur.email = ui->emailLineEdit->text().trimmed();
    livreur.id_client = ui->clientComboBox->currentData().toInt();

    if (livreur.nom.isEmpty() || livreur.adresse.isEmpty() || livreur.email.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "All fields are required.");
        return;
    }

    // Duplicate check
    QSqlQuery dupCheck(db);
    dupCheck.prepare("SELECT COUNT(*) FROM BIKOU.LIVREURS "
                     "WHERE NOM = :nom AND EMAIL = :email");
    dupCheck.bindValue(":nom", livreur.nom);
    dupCheck.bindValue(":email", livreur.email);
    dupCheck.exec();
    dupCheck.next();
    if (dupCheck.value(0).toInt() > 0) {
        QMessageBox::warning(this, "Duplicate Error", "A livreur with the same name and email already exists.");
        return;
    }

    if (livreur.create()) {
        QSqlTableModel *model = qobject_cast<QSqlTableModel*>(ui->tableView->model());
        if (model) { model->setFilter(""); model->select(); }
        refreshClientsCombo();

        ui->nomLineEdit->clear();
        ui->adresseLineEdit->clear();
        ui->emailLineEdit->clear();
        ui->clientComboBox->setCurrentIndex(0);

        QMessageBox::information(this, "Success", "Livreur added successfully.");
    } else {
        QMessageBox::warning(this, "Add Failed", "Failed to add livreur.");
    }
}

// Update an existing livreur (with duplicate check)
void LivreurTab::on_updateButton_clicked()
{
    QModelIndex index = ui->tableView->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "Selection Error", "Please select a livreur to update.");
        return;
    }

    QSqlTableModel *model = qobject_cast<QSqlTableModel*>(ui->tableView->model());
    if (!model) return;

    int row = index.row();
    int currentId = model->record(row).value("ID_LIVREUR").toInt();
    livreur.id_livreur = currentId;
    livreur.nom = ui->nomLineEdit->text().trimmed();
    livreur.adresse = ui->adresseLineEdit->text().trimmed();
    livreur.email = ui->emailLineEdit->text().trimmed();

    // Get combobox value
    int selectedClientId = ui->clientComboBox->currentData().toInt();
    QVariant currentClient = model->record(row).value("ID_CLIENT");

    if (selectedClientId == -1 && !currentClient.isNull()) {
        // Keep current client if "Unassigned" is selected but livreur already has a client
        livreur.id_client = currentClient.toInt();
    } else {
        livreur.id_client = selectedClientId;
    }

    if (livreur.nom.isEmpty() || livreur.adresse.isEmpty() || livreur.email.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "All fields are required.");
        return;
    }

    // Duplicate check (excluding current livreur)
    QSqlQuery dupCheck(db);
    dupCheck.prepare("SELECT COUNT(*) FROM BIKOU.LIVREURS "
                     "WHERE NOM = :nom AND EMAIL = :email AND ID_LIVREUR != :id");
    dupCheck.bindValue(":nom", livreur.nom);
    dupCheck.bindValue(":email", livreur.email);
    dupCheck.bindValue(":id", currentId);
    dupCheck.exec();
    dupCheck.next();
    if (dupCheck.value(0).toInt() > 0) {
        QMessageBox::warning(this, "Duplicate Error", "Another livreur with the same name and email exists.");
        return;
    }

    if (livreur.update()) { model->setFilter("");
        model->select();
        refreshClientsCombo(livreur.id_client);        // Keep current client selected

        ui->nomLineEdit->clear();
        ui->adresseLineEdit->clear();
        ui->emailLineEdit->clear();
        ui->clientComboBox->setCurrentIndex(0);

        QMessageBox::information(this, "Success", "Livreur updated successfully.");
    } else {
        QMessageBox::warning(this, "Update Failed", "Failed to update livreur.");
    }
}

// Delete livreur
void LivreurTab::on_deleteButton_clicked()
{
    QModelIndex index = ui->tableView->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "Selection Error", "Please select a livreur to delete.");
        return;
    }

    QSqlTableModel *model = qobject_cast<QSqlTableModel*>(ui->tableView->model());
    if (!model) return;

    int row = index.row();
    livreur.id_livreur = model->record(row).value("ID_LIVREUR").toInt();

    if (livreur.remove()) { model->setFilter("");
        model->select();
        refreshClientsCombo();

        ui->nomLineEdit->clear();
        ui->adresseLineEdit->clear();
        ui->emailLineEdit->clear();
        ui->clientComboBox->setCurrentIndex(0);
        QMessageBox::information(this, "Success", "Livreur deleted successfully.");
    } else {
        QMessageBox::warning(this, "Delete Failed", "Failed to delete livreur.");
    }
}

void LivreurTab::on_triButton_clicked()
{
    QString critere = ui->comboTri->currentText();
    QSqlTableModel *model = qobject_cast<QSqlTableModel*>(ui->tableView->model());
    if (!model) return;

    if (critere == "Nom") {
        model->setSort(model->fieldIndex("NOM"), Qt::AscendingOrder);
    } else if (critere == "ID") {
        model->setSort(model->fieldIndex("ID_LIVREUR"), Qt::AscendingOrder);
    } else if (critere == "Email") {
        model->setSort(model->fieldIndex("EMAIL"), Qt::AscendingOrder);
    }

    model->setFilter("");
    model->select(); // Refresh to apply sort
}

void LivreurTab::on_exportButton_clicked()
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


void LivreurTab::on_searchButton_clicked()
{
    QString keyword = ui->lineSearch->text().trimmed();

    QSqlTableModel *model = qobject_cast<QSqlTableModel*>(ui->tableView->model());
    if (!model) return;

    if (keyword.isEmpty()) {
        // Show all records
        model->setFilter("");
    } else {
        // Filter by multiple columns (NOM, ADRESSE, EMAIL)
        model->setFilter(QString("LOWER(NOM) LIKE '%%1%' OR LOWER(ADRESSE) LIKE '%%1%' OR LOWER(EMAIL) LIKE '%%1%'")
                             .arg(keyword.toLower()));
    }
    model->select();
}

#include "database.h"




database::database(Ui::MainWindow* ui, QObject *parent) : QObject(parent), ui(ui)
{
    db = QSqlDatabase::addDatabase("QODBC");
    db.setHostName("127.0.0.1");
    db.setUserName("karim");
    db.setPassword("15026109");
    db.setDatabaseName("Source_Projet2A");

}


bool database::connectToDatabase()
{
    db.open();

    if (db.open()) {
        //QMessageBox::information(nullptr, "Connection", "Database Connected Successfully");
        return true;
    } else {
        //QMessageBox::warning(nullptr, "Error", "Failed to connect to database: " + db.lastError().text());
        return false;
    }
}


database::~database()
{
    db.close();
}




QList<QMap<QString, QString>> database::retrieveAllDataAsList(const QString& tableName)
{
    QList<QMap<QString, QString>> dataList;

    QSqlQuery query;

    if (!query.exec("SELECT * FROM " + tableName)) {
        qDebug() << "Error executing query:" << query.lastError().text();
        return dataList;
    }

    while (query.next()) {
        QMap<QString, QString> rowData;
        QSqlRecord record = query.record();

        for (int i = 0; i < record.count(); ++i) {
            rowData[record.fieldName(i).toLower()] = query.value(i).toString();
        }

        dataList.append(rowData);
    }

    qDebug() << "Data retrieved successfully!";
    return dataList;
}



QList<QMap<QString, QString>> database::searchData(const QString& tableName, const QString& column, const QString& searchTerm)
{
    QList<QMap<QString, QString>> searchResults;

    QSqlQuery query;
    QString queryString = "SELECT * FROM " + tableName + " WHERE " + column + " LIKE ?";
    query.prepare(queryString);
    query.addBindValue("%" + searchTerm + "%");

    if (!query.exec()) {
        qDebug() << "Error executing query:" << query.lastError().text();
        return searchResults;
    }

    while (query.next()) {
        QMap<QString, QString> rowData;
        QSqlRecord record = query.record();

        for (int i = 0; i < record.count(); ++i) {
            rowData[record.fieldName(i).toLower()] = query.value(i).toString();
        }

        searchResults.append(rowData);
    }

    qDebug() << "Search results retrieved successfully!";
    return searchResults;
}



//########### PRODUCT

bool database::product_insertData(const QString &code, const QString &supplier, const QString &type, const QString &soustype,
                                  const QString &name, const QString &price, const QString &description, const QString &quantite)
{
    QSqlQuery query;
    query.prepare("INSERT INTO PRODUCTS (CODE, SUPPLIER, TYPE, SOUSTYPE, NAME, PRICE, DESCRIPTION, QUANTITE) "
                        "VALUES (:code, :supplier, :type, :soustype, :name, :price, :description, :quantite)");

    query.bindValue(":code", code);
    query.bindValue(":supplier", supplier);
    query.bindValue(":type", type);
    query.bindValue(":soustype", soustype);
    query.bindValue(":name", name);
    query.bindValue(":price", price);
    query.bindValue(":description", description);
    query.bindValue(":quantite", quantite);

    if (query.exec())
    {
        QMessageBox::information(nullptr, "Success", "Data inserted successfully!");
        return true;
    }
    else
    {
        QMessageBox::warning(nullptr, "Error", "Failed to insert data: " + query.lastError().text());
        return false;
    }
}


void database::product_readDbandDisplayTable()
{
    QSqlQuery query(db);

    QString str = "SELECT * FROM PRODUCTS";

    if(!query.exec(str))
    {
        qDebug() << "Query execution failed";
        return ;
    }

    ui->tableWidget_products->setColumnCount(8);


    QStringList labels;
    labels << "Code" << "Supplier" << "Type" << "Sous-Category" << "Name" << "Price" << "Description" << "Quantité";

    ui->tableWidget_products->setHorizontalHeaderLabels(labels);

    int row = 0;
    ui->tableWidget_products->setRowCount(0);

    while (query.next()) {
        QString code = query.value(0).toString(); // Assuming code is in the first column (index 0)
        QString supplier = query.value(1).toString();
        QString type = query.value(2).toString();
        QString soustype = query.value(3).toString();
        QString name = query.value(4).toString();
        QString price = query.value(5).toString();
        QString description = query.value(6).toString();
        QString quantite = query.value(7).toString();

        ui->tableWidget_products->insertRow(row);
        ui->tableWidget_products->setItem(row, 0, new QTableWidgetItem(code));
        ui->tableWidget_products->setItem(row, 1, new QTableWidgetItem(supplier));
        ui->tableWidget_products->setItem(row, 2, new QTableWidgetItem(type));
        ui->tableWidget_products->setItem(row, 3, new QTableWidgetItem(soustype));
        ui->tableWidget_products->setItem(row, 4, new QTableWidgetItem(name));
        ui->tableWidget_products->setItem(row, 5, new QTableWidgetItem(price));
        ui->tableWidget_products->setItem(row, 6, new QTableWidgetItem(description));
        ui->tableWidget_products->setItem(row, 7, new QTableWidgetItem(quantite));

        row++;
    }
}



int database::product_countRows()
{
    QSqlQuery query(db);

    QString str = "SELECT COUNT(*) FROM PRODUCTS";

    if (query.exec(str)) {
        if (query.next()) {
            int rowCount = query.value(0).toInt();
            return rowCount;
        }
    } else {
        qDebug() << "Query execution failed:" << query.lastError().text();
    }

    return -1; // Return -1 to indicate an error occurred
}


void database::product_insert()
{

    QString code = ui->product_code->text();
    QString supplier = ui->product_supplier->currentText();
    QString type = ui->product_type->currentText();
    QString soustype = ui->product_soustype->currentText();
    QString name = ui->product_name->text();
    QString price = ui->product_price->text();
    QString description = ui->product_description->toPlainText();
    QString quantite = ui->product_quantity->text();

    if (product_insertData(code, supplier, type, soustype, name, price, description, quantite))
    {
        int row = ui->tableWidget_products->rowCount();

        if(row == -1)
        {
            qDebug() << "Count Rows failed";
            return ;
        }

        ui->tableWidget_products->insertRow(row);
        ui->tableWidget_products->setItem(row, 0, new QTableWidgetItem(code));
        ui->tableWidget_products->setItem(row, 1, new QTableWidgetItem(supplier));
        ui->tableWidget_products->setItem(row, 2, new QTableWidgetItem(type));
        ui->tableWidget_products->setItem(row, 3, new QTableWidgetItem(soustype));
        ui->tableWidget_products->setItem(row, 4, new QTableWidgetItem(name));
        ui->tableWidget_products->setItem(row, 5, new QTableWidgetItem(price));
        ui->tableWidget_products->setItem(row, 6, new QTableWidgetItem(description));
        ui->tableWidget_products->setItem(row, 7, new QTableWidgetItem(quantite));

        QMessageBox::information(nullptr, "Success", "Data inserted successfully!");

    }
    else
    {
        // Failed to insert data
        QMessageBox::information(nullptr, "Error", "Failed to insert data!");
    }
}


void database::product_delete_p()
{
    QSqlQuery query(db);

    // Use a prepared statement to prevent SQL injection
    query.prepare("DELETE FROM PRODUCTS WHERE CODE = :code ");
    query.bindValue(":code", ui->edit_code->text());

    if (query.exec()) {
        qDebug() << "Product deleted successfully";
        product_readDbandDisplayTable();
    } else {
        qDebug() << "Error deleting product:" << query.lastError().text();
    }
}


void database::product_update()
{
    QSqlQuery query(db);

    query.prepare("UPDATE PRODUCTS SET SUPPLIER = :supplier, TYPE = :type, SOUSTYPE = :soustype, NAME = :name, PRICE = :price, DESCRIPTION = :description, QUANTITE = :quantite WHERE CODE = :code");
    query.bindValue(":code", ui->edit_code->text());

    query.bindValue(":supplier", ui->edit_supplier->currentText());
    query.bindValue(":type", ui->edit_type->currentText());
    query.bindValue(":soustype", ui->edit_soustype->currentText());
    query.bindValue(":name", ui->edit_name->text());
    query.bindValue(":price", ui->edit_price->text());
    query.bindValue(":description", ui->edit_description->toPlainText());
    query.bindValue(":quantite", ui->edit_quantite->text());

    if (query.exec()) {
        qDebug() << "Product updated successfully";
        product_readDbandDisplayTable();
    } else {
        qDebug() << "Error updating product:" << query.lastError().text();
    }
}


void database::product_read()
{
    QSqlQuery query(db);

    query.prepare("SELECT * FROM PRODUCTS");

    if (query.exec())
    {
        int row = 0;
        ui->tableWidget_products->setRowCount(query.size());

        while (query.next())
        {
            // Assuming column indices, adjust them according to your database schema
            ui->tableWidget_products->setItem(row, 0, new QTableWidgetItem(query.value(0).toString()));
            ui->tableWidget_products->setItem(row, 1, new QTableWidgetItem(query.value(1).toString()));
            ui->tableWidget_products->setItem(row, 2, new QTableWidgetItem(query.value(2).toString()));
            ui->tableWidget_products->setItem(row, 3, new QTableWidgetItem(query.value(3).toString()));
            ui->tableWidget_products->setItem(row, 4, new QTableWidgetItem(query.value(4).toString()));
            ui->tableWidget_products->setItem(row, 5, new QTableWidgetItem(query.value(5).toString()));
            ui->tableWidget_products->setItem(row, 6, new QTableWidgetItem(query.value(6).toString()));
            ui->tableWidget_products->setItem(row, 7, new QTableWidgetItem(query.value(7).toString()));

            row++;
        }
    }
    else
    {
        qDebug() << "Error reading products:" << query.lastError().text();
    }
}


void database::product_insert_supplier()
{
    QSqlQuery query;

    // Use a prepared statement to retrieve supplier names
    query.prepare("SELECT DISTINCT NOM_DE_LA_SOCIETE FROM FOURNISSEUR");

    if (query.exec())
    {
        ui->product_supplier->clear(); // Clear existing items in the combobox

        // Create a standard item model
        QStandardItemModel *model = new QStandardItemModel(this);

        // Add default item ("Choose Supplier") without making it selectable
        QStandardItem *item = new QStandardItem("Choose Supplier");
        item->setSelectable(false);
        item->setEditable(false);
        model->appendRow(item);

        while (query.next())
        {
            // Retrieve supplier names from the query and add them to the model
            item = new QStandardItem(query.value("NOM_DE_LA_SOCIETE").toString());
            model->appendRow(item);
        }

        // Set the custom model as the combobox model
        ui->product_supplier->setModel(model);
        ui->product_supplier->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item
    }
    else
    {
        qDebug() << "Failed to execute query:" << query.lastError().text();
    }
}


void database::product_insert_edit_supplier()
{
    QSqlQuery query;

    // Use a prepared statement to retrieve supplier names
    query.prepare("SELECT DISTINCT supplier AS NOM_DE_LA_SOCIETE FROM products UNION SELECT DISTINCT NOM_DE_LA_SOCIETE FROM FOURNISSEUR");

    if (query.exec())
    {
        ui->edit_supplier->clear(); // Clear existing items in the combobox

        // Create a standard item model
        QStandardItemModel *model = new QStandardItemModel(this);

        // Add default item ("Choose Supplier") without making it selectable
        QStandardItem *item = new QStandardItem("Choose Supplier");
        item->setSelectable(false);
        item->setEditable(false);
        model->appendRow(item);

        while (query.next())
        {
            // Retrieve supplier names from the query and add them to the model
            item = new QStandardItem(query.value("NOM_DE_LA_SOCIETE").toString());
            model->appendRow(item);
        }

        // Set the custom model as the combobox model
        ui->edit_supplier->setModel(model);
        ui->edit_supplier->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item
    }
    else
    {
        qDebug() << "Failed to execute query:" << query.lastError().text();
    }
}



//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################

//########### CLIENT

bool isAlphabetic(const QString &text) {
    for (const QChar &ch : text) {
        if (!ch.isLetter()) {
            return false;
        }
    }
    return true;
}


bool isTunisianPhoneNumber(const QString &text) {
    // Utiliser une expression régulière pour valider le format du numéro de téléphone tunisien.
    QRegExp regex("^\\+216 \\d{2} \\d{3} \\d{3}$");
    return regex.exactMatch(text);
}


bool isValidEmail(const QString &text) {
    // Utiliser une expression régulière pour valider une adresse email contenant "@" et ".".
    QRegExp regex("\\b[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,4}\\b");
    return regex.exactMatch(text);
}


bool database::client_verifyClientData( const QString &cin, const QString &nom, const QString &prenom, const QString &email, const QString &num, const QString &region, const QString &ville)
{

    QString error_txt;

    if (cin.isEmpty() || cin.length() != 8 || (cin[0] != '0' && cin[0] != '1'))
    {
        //QMessageBox::warning(nullptr, "Erreur", "Le CIN doit commencer par 0 ou 1 et doit avoir exactement 8 caractères.");

        error_txt = "Le CIN doit commencer par 0 ou 1 et doit avoir exactement 8 caractères.";
        ui->client_error_lb->setText(error_txt);
        return false;
    }
    else if ((prenom.isEmpty() || nom.isEmpty()) || (!isAlphabetic(nom) || !isAlphabetic(prenom)))
    {
        //QMessageBox::warning(nullptr, "Erreur", "Le nom et le prénom doivent contenir uniquement des lettres de A à Z.");


        error_txt = "Le nom et le prénom doivent contenir uniquement des lettres de A à Z.";
        ui->client_error_lb->setText(error_txt);
        return false;
    }
    else if (email.isEmpty() || (!isValidEmail(email)))
    {
        //QMessageBox::warning(nullptr, "Erreur", "L'adresse email n'est pas valide.");

        error_txt = "L'adresse email n'est pas valide.";
        ui->client_error_lb->setText(error_txt);
        return false;
    }

    else if (num.isEmpty() || (!isTunisianPhoneNumber(num)))
    {
        //QMessageBox::warning(nullptr, "Erreur", "Le numéro de téléphone doit être un numéro tunisien valide.");

        error_txt = "Le numéro de téléphone doit être un numéro tunisien valide.";
        ui->client_error_lb->setText(error_txt);
        return false;
    }

    else if (region.isEmpty())
    {
        //QMessageBox::warning(nullptr, "Erreur", "L'adresse est obligatoire.");

        error_txt = "Erreur Region. L'adresse est obligatoire.";
        ui->client_error_lb->setText(error_txt);
        return false;
    }
    else if (ville.isEmpty())
    {
        //QMessageBox::warning(nullptr, "Erreur", "L'adresse est obligatoire.");

        error_txt = "Erreur Ville. L'adresse est obligatoire.";
        ui->client_error_lb->setText(error_txt);
        return false;
    }

    return true; // All data is valid
}


bool database::client_insertClientData(const QString &cin, const QString &nom, const QString &prenom, const QString &email, const QString &num, const QString &region, const QString &ville)
{
    // Check if the CIN already exists in the database
    QSqlQuery checkQuery(db);
    checkQuery.prepare("SELECT COUNT(*) FROM CLIENT WHERE CIN = ?");
    checkQuery.bindValue(0, cin);

    if (checkQuery.exec() && checkQuery.next() && checkQuery.value(0).toInt() > 0)
    {
        // CIN already exists, show an error message
        QMessageBox::warning(nullptr, "Erreur", "Ce CIN existe déjà dans la base de données.");
        return false;
    }

    // CIN is not found in the database, proceed with the insertion
    QSqlQuery insertQuery(db);

    insertQuery.prepare("INSERT INTO CLIENT (CIN, NOM , PRENOM , EMAIL , NUMERO , REGION, VILLE) VALUES (?, ?, ?, ?, ?, ?, ?)");
    insertQuery.bindValue(0, cin);
    insertQuery.bindValue(1, nom);
    insertQuery.bindValue(2, prenom);
    insertQuery.bindValue(3, email);
    insertQuery.bindValue(4, num);
    insertQuery.bindValue(5, region);
    insertQuery.bindValue(6, ville);


    if (insertQuery.exec())
    {
        return true; // Successful insert
    }
    return false; // Failed to insert
}


bool database::client_updateClientData(const QString &cin, const QString &newNom, const QString &newPrenom, const QString &newEmail, const QString &newNum, const QString &newRegion, const QString &newVille)
{

    QSqlQuery updateQuery(db);

    updateQuery.prepare("UPDATE CLIENT SET NOM = ?, PRENOM = ?, EMAIL = ?, NUMERO = ?, REGION = ?, VILLE = ? WHERE CIN = ?");
    updateQuery.bindValue(0, newNom);
    updateQuery.bindValue(1, newPrenom);
    updateQuery.bindValue(2, newEmail);
    updateQuery.bindValue(3, newNum);
    updateQuery.bindValue(4, newRegion);
    updateQuery.bindValue(5, newVille);
    updateQuery.bindValue(6, cin);

    if(client_verifyClientData(cin, newNom, newPrenom, newEmail, newNum, newRegion, newVille))
    {
        if (updateQuery.exec())
        {
            // Update was successful
            return true;
        }
        else
        {
            // Update failed, handle the error
            return false;
        }
    }
   return false;
}


bool database::client_delete_p()
{

    QSqlQuery query;

    // Use a prepared statement to prevent SQL injection
    query.prepare("DELETE FROM client WHERE cin = :cin ");
    query.bindValue(":cin", ui->edit_cin_client->text());

    if (query.exec())
    {
        return true; // Successful insert
    }
    else
    {
        return false; // Failed to inser
    }

}




//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################


//########### SUPPLIER

bool database::supplier_insertData(const QString &id, const QString &nom_de_la_societe, const QString &numero, const QString &email,
                                  const QString &adress, const QString &pays, const QString &ville, const QString &code_postal)
{
    QSqlQuery query;
    query.prepare("INSERT INTO FOURNISSEUR (ID_F, NOM_DE_LA_SOCIETE, NUMERO_DE_TELEPHONE_F, ADRESSE_EMAIL_F, ADRESSE_DU_SIEGE_SOCIAL, PAYS, VILLE, CODE_POSTAL) "
                        "VALUES (:ID_F, :NOM_DE_LA_SOCIETE, :NUMERO_DE_TELEPHONE_F, :ADRESSE_EMAIL_F, :ADRESSE_DU_SIEGE_SOCIAL, :PAYS, :VILLE, :CODE_POSTAL)");

    query.bindValue(":ID_F", id);
    query.bindValue(":NOM_DE_LA_SOCIETE", nom_de_la_societe);
    query.bindValue(":NUMERO_DE_TELEPHONE_F", numero);
    query.bindValue(":ADRESSE_EMAIL_F", email);
    query.bindValue(":ADRESSE_DU_SIEGE_SOCIAL", adress);
    query.bindValue(":PAYS", pays);
    query.bindValue(":VILLE", ville);
    query.bindValue(":CODE_POSTAL", code_postal);

    if (query.exec())
    {
        QMessageBox::information(nullptr, "Success", "Data inserted successfully!");
        return true;
    }
    else
    {
        QMessageBox::warning(nullptr, "Error", "Failed to insert data: " + query.lastError().text());
        return false;
    }
}


bool database::supplier_verifySupplierData( const QString &id, const QString &nom, const QString &numero, const QString &email, const QString &adress, const QString &region, const QString &ville, const QString &postal)
{

    QString error_txt;

    if (id.isEmpty() || id.length() != 8){
        error_txt = "L'ID doit avoir exactement 8 caractères.";
        ui->supplier_error_lb->setText(error_txt);
        return false;
    }
    else if (nom.isEmpty() || !isAlphabetic(nom))
    {
        error_txt = "Le nom doit contenir uniquement des lettres de A à Z.";
        ui->supplier_error_lb->setText(error_txt);
        return false;
    }
    else if (email.isEmpty() || (!isValidEmail(email)))
    {
        error_txt = "L'adresse email n'est pas valide.";
        ui->supplier_error_lb->setText(error_txt);
        return false;
    }
    else if (adress.isEmpty())
    {
        error_txt = "Error Adress. L'adresse est obligatoire.";
        ui->supplier_error_lb->setText(error_txt);
        return false;
    }
    else if (numero.isEmpty() || !isTunisianPhoneNumber(numero))
    {
        error_txt = "Le numéro de téléphone doit être un numéro tunisien valide.";
        ui->supplier_error_lb->setText(error_txt);
        return false;
    }
    else if (region.isEmpty())
    {
        error_txt = "Erreur Region. L'adresse est obligatoire.";
        ui->supplier_error_lb->setText(error_txt);
        return false;
    }
    else if (ville.isEmpty())
    {
        error_txt = "Erreur Ville. L'adresse est obligatoire.";
        ui->supplier_error_lb->setText(error_txt);
        return false;
    }
    else if (postal.isEmpty())
    {
        error_txt = "Erreur Code Postal. Code Postal est obligatoire.";
        ui->supplier_error_lb->setText(error_txt);
        return false;
    }

    return true; // All data is valid
}


bool database::supplier_insertSupplierData( const QString &id, const QString &nom, const QString &numero, const QString &email, const QString &adress, const QString &region, const QString &ville, const QString &postal)
{
    // Check if the CIN already exists in the database
    QSqlQuery checkQuery(db);
    checkQuery.prepare("SELECT COUNT(*) FROM FOURNISSEUR WHERE ID = ?");
    checkQuery.bindValue(0, id);

    if (checkQuery.exec() && checkQuery.next() && checkQuery.value(0).toInt() > 0)
    {
        // CIN already exists, show an error message
        QMessageBox::warning(nullptr, "Erreur", "Ce Fournisseur existe déjà dans la base de données.");
        return false;
    }

    // CIN is not found in the database, proceed with the insertion
    QSqlQuery insertQuery(db);

    insertQuery.prepare("INSERT INTO FOURNISSEUR (ID_F, NOM_DE_LA_SOCIETE, NUMERO_DE_TELEPHONE_F, ADRESSE_EMAIL_F, ADRESSE_DU_SIEGE_SOCIAL, PAYS, VILLE, CODE_POSTAL) VALUES (?, ?, ?, ?, ?, ?, ?, ?)");
    insertQuery.bindValue(0, id);
    insertQuery.bindValue(1, nom);
    insertQuery.bindValue(2, numero);
    insertQuery.bindValue(3, email);
    insertQuery.bindValue(4, adress);
    insertQuery.bindValue(5, region);
    insertQuery.bindValue(6, ville);
    insertQuery.bindValue(7, postal);


    if (insertQuery.exec())
    {
        return true; // Successful insert
    }
    return false; // Failed to insert
}


bool database::supplier_delete_p()
{
    QSqlQuery query;

    // Use a prepared statement to prevent SQL injection
    query.prepare("DELETE FROM fournisseur WHERE id_f = :id ");
    query.bindValue(":id", ui->edit_id_supplier->text());

    if (query.exec())
    {
        return true; // Successful insert
    }
    else
    {
        return false; // Failed to inser
    }

}


bool database::supplier_updateSupplierData(const QString &id, const QString &nom, const QString &numero, const QString &email, const QString &adress, const QString &pays, const QString &ville, const QString &postal)
{

    QSqlQuery updateQuery(db);

    updateQuery.prepare("UPDATE FOURNISSEUR SET NOM_DE_LA_SOCIETE = ?, NUMERO_DE_TELEPHONE_F = ?, ADRESSE_EMAIL_F = ?, ADRESSE_DU_SIEGE_SOCIAL = ?, PAYS = ?, VILLE = ?, CODE_POSTAL = ? WHERE ID_F = ?");
    updateQuery.bindValue(0, nom);
    updateQuery.bindValue(1, numero);
    updateQuery.bindValue(2, email);
    updateQuery.bindValue(3, adress);
    updateQuery.bindValue(4, pays);
    updateQuery.bindValue(5, ville);
    updateQuery.bindValue(6, postal);
    updateQuery.bindValue(7, id);

    if(supplier_verifySupplierData(id, nom, numero, email, adress, pays, ville, postal))
    {
        if (updateQuery.exec())
        {
            // Update was successful
            return true;
        }
        else
        {
            // Update failed, handle the error
            return false;
        }
    }
   return false;
}





//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################

//########### RECLAMATION


QStringList database::retrieveClientCin()
{
    QStringList clientCinList;

    // Assuming 'db' is your QSqlDatabase object
    if (db.isOpen()) {
        QSqlQuery query(db);

        // Assuming 'clients' is the name of your table and 'Cin' is the column name
        if (query.exec("SELECT cin FROM client")) {
            while (query.next()) {
                QString clientCin = query.value("cin").toString();
                clientCinList.append(clientCin);
            }
        } else {
            qDebug() << "Query error:" << query.lastError().text();
        }
    } else {
        qDebug() << "Database is not open.";
    }

    return clientCinList;
}



QStringList database::retrieveLivreurCin()
{
    QStringList livreurCinList;

    // Assuming 'db' is your QSqlDatabase object
    if (db.isOpen()) {
        QSqlQuery query(db);

        // Assuming 'LIVREUR' is the name of your table and 'ID' is the column name
        if (query.exec("SELECT ID FROM LIVREUR")) {
            while (query.next()) {
                QString livreurCin = query.value("ID").toString();
                livreurCinList.append(livreurCin);
            }
        } else {
            qDebug() << "Query error:" << query.lastError().text();
        }
    } else {
        qDebug() << "Database is not open.";
    }

    return livreurCinList;
}



QStringList database::retrieveDistinctLivreurIds()
{
    QStringList livreurIdList;

    // Assuming 'db' is your QSqlDatabase object
    if (db.isOpen()) {
        QSqlQuery query(db);

        // Assuming 'reclamations' is the name of your table and 'livreur_id' is the column name
        if (query.exec("SELECT DISTINCT id_livreur FROM reclamations")) {
            while (query.next()) {
                QString livreurId = query.value("id_livreur").toString();
                livreurIdList.append(livreurId);
            }
        } else {
            qDebug() << "Query error:" << query.lastError().text();
        }
    } else {
        qDebug() << "Database is not open.";
    }

    return livreurIdList;
}






QMap <QString, QList<int>> database::retrieveReclamationsData(const QString &tableName) {
    QMap <QString, QList<int>> sourceData;

    QSqlQuery query;
    if (!query.exec("SELECT type_reclamation, count(type_reclamation) FROM " + tableName + " GROUP BY type_reclamation")) {
        qDebug() << "Error executing query:" << query.lastError().text();
        return sourceData;
    }

    while (query.next()) {
        QString source = query.value(0).toString();
        int quantity = query.value(1).toInt();

        if (!sourceData.contains(source)) {
            sourceData[source] = QList<int>();
        }

        sourceData[source].append(quantity);
    }

    qDebug() << "Source data retrieved successfully!";
    return sourceData;
}

QStringList database::retrieveAllReclamationsTypes(const QString &tableName) {
    QStringList employerIds;

    // Assuming you have a QSqlDatabase named 'db'
        QSqlQuery query;

        // Adjust the SQL query according to your database schema
        QString queryString = "SELECT DISTINCT type_reclamation FROM " + tableName;
        if (query.exec(queryString)) {
            while (query.next()) {
                QString employerId = query.value("type_reclamation").toString();
                employerIds.append(employerId);
            }
        } else {
            qDebug() << "Error executing query: " << query.lastError().text();
        }


    return employerIds;
}

QStringList database::retrieveAllClientsCin(const QString &tableName) {
    QStringList employerIds;

    // Assuming you have a QSqlDatabase named 'db'
        QSqlQuery query;

        // Adjust the SQL query according to your database schema
        QString queryString = "SELECT DISTINCT cin FROM " + tableName;
        if (query.exec(queryString)) {
            while (query.next()) {
                QString employerId = query.value("cin").toString();
                employerIds.append(employerId);
            }
        } else {
            qDebug() << "Error executing query: " << query.lastError().text();
        }


    return employerIds;
}

QString database::retrievePhoneNumberById(const QString &tableName, const QString &id) {
    QString phoneNumber;

    QSqlQuery query;
    QString queryString = "SELECT numero FROM " + tableName + " WHERE cin = :cin";

    query.prepare(queryString);
    query.bindValue(":cin", id);

    if (query.exec() && query.next()) {
        phoneNumber = query.value("numero").toString();
    } else {
        qDebug() << "Error executing query: " << query.lastError().text();
    }

    return phoneNumber;
}





//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################


//########### DELIVERY


bool database::delivery_Ajouter( const int &ID, const QString &Nom, const QString &Prenom, const QString &CIN, const QString &Adresse_Email, const QString &Numero_de_telephone, const QString &Adresse, const QString &Nombre_des_livraisons, const QString &Salaire)
{
    QSqlQuery query;

    // Utilize placeholders in the prepare statement and bind values accordingly
    query.prepare("INSERT INTO livreur (ID, Nom, Prenom, CIN, Adresse_Email, Numero_de_telephone, Adresse, Nombre_des_livraisons, Salaire ) "
                  "VALUES (:ID, :Nom, :Prenom, :CIN, :Adresse_Email,  :Numero_de_telephone,  :Adresse, :Nombre_des_livraisons, :Salaire)");

    // Bind values to the placeholders in the appropriate order
    query.bindValue(":ID",ID);
    query.bindValue(":Nom", Nom);
    query.bindValue(":Prenom", Prenom);
    query.bindValue(":CIN", CIN);
    query.bindValue(":Adresse_Email", Adresse_Email);
    query.bindValue(":Numero_de_telephone", Numero_de_telephone);
    query.bindValue(":Adresse", Adresse);
    query.bindValue(":Nombre_des_livraisons", Nombre_des_livraisons);
    query.bindValue(":Salaire", Salaire);


    if (query.exec()) {
        qDebug() << "Record ajouté avec succès";
        return true;
    } else {
        qDebug() << "Erreur lors de l'ajout du record :" << query.lastError().text();
        return false;
    }
}


QMap<QString, QList<int>> database::retrieveDeliveryData(const QString &tableName) {
    QMap<QString, QList<int>> sourceData;

    QSqlQuery query;
    if (!query.exec("SELECT id, nombre_des_livraisons FROM " + tableName)) {
        qDebug() << "Error executing query:" << query.lastError().text();
        return sourceData;
    }

    while (query.next()) {
        QString source = query.value(0).toString();
        int quantity = query.value(1).toInt();

        if (!sourceData.contains(source)) {
            sourceData[source] = QList<int>();
        }

        sourceData[source].append(quantity);
    }

    qDebug() << "Source data retrieved successfully!";
    return sourceData;
}


QStringList database::retrieveAllLivreurIds(const QString &tableName) {
    QStringList employerIds;

    // Assuming you have a QSqlDatabase named 'db'
    QSqlQuery query;

    // Adjust the SQL query according to your database schema
    QString queryString = "SELECT id FROM " + tableName;
    if (query.exec(queryString)) {
        while (query.next()) {
            QString employerId = query.value("id").toString();
            employerIds.append(employerId);
        }
    } else {
        qDebug() << "Error executing query: " << query.lastError().text();
    }

    return employerIds;
}


bool database::delivery_Supprimer(int ID )
{
    QSqlQuery query;
    QString res = QString::number(ID);

    query.prepare("delete from livreur where id = :ID ");
    query.bindValue(":ID",res);

    return query.exec();
}


bool database::delivery_Modifier( const int &ID, const QString &Nom, const QString &Prenom, const QString &CIN, const QString &Adresse_Email, const QString &Numero_de_telephone, const QString &Adresse, const QString &Nombre_des_livraisons, const QString &Salaire)
{

    // Vous devez construire la requête SQL pour la mise à jour des données.
    QSqlQuery query(db);
    query.prepare("UPDATE livreur  SET  Nom = :Nom, Prenom = :Prenom, CIN= :CIN, Adresse_Email = :Adresse_Email, Numero_de_telephone = :Numero_de_telephone, Adresse = :Adresse, Nombre_des_livraisons = :Nombre_des_livraisons, Salaire = :Salaire "
                  "WHERE ID = :ID");


    query.bindValue(":ID", QVariant(ID));
    query.bindValue(":Nom", Nom);
    query.bindValue(":Prenom", Prenom);
    query.bindValue(":CIN", CIN);
    query.bindValue(":Adresse_Email", Adresse_Email);
    query.bindValue(":Numero_de_telephone", Numero_de_telephone);
    query.bindValue(":Adresse", Adresse);
    query.bindValue(":Nombre_des_livraisons", Nombre_des_livraisons);
    query.bindValue(":Salaire", Salaire);

    if (query.exec()) {
        qDebug() << "Modification réussie pour ID : " << ID;
        return true;  // La mise à jour a réussi.
    } else {
        qDebug() << "Erreur lors de la modification pour l ID " << ID << " : " << query.lastError().text();
        // Gérez l'erreur de mise à jour ici si nécessaire.
        return false;
    }
}





//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################


//########### EMPLOYEE







//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################


//########### LOGIN




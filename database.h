#ifndef DATABASE_H
#define DATABASE_H

#include "category.h"

#include "ui_mainwindow.h"

#include <QMainWindow>
#include <QStringList>
#include <QSqlQuery>
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QStandardItemModel>
#include <QStandardItem>
#include <QObject>
#include <QtSql>
#include <QMessageBox>


class database : public QObject
{

    Q_OBJECT


public:
    explicit database(Ui::MainWindow* ui, QObject *parent = nullptr);
        ~database();
        bool connectToDatabase();
        bool product_insertData(const QString &code, const QString &supplier, const QString &type, const QString &soustype,
                        const QString &name, const QString &price, const QString &description, const QString &quantite);

        bool supplier_insertData(const QString &id, const QString &nom_de_la_societe, const QString &numero, const QString &email,
                                 const QString &adress, const QString &pays, const QString &ville, const QString &code_postal);



        QList<QMap<QString, QString>> retrieveAllDataAsList(const QString& tableName);

        QList<QMap<QString, QString>> searchData(const QString& tableName, const QString& column, const QString& searchTerm);

// Add a public function to fetch data from the database and populate the table
public slots:

    QStringList retrieveClientCin();

    QStringList retrieveLivreurCin();

    QStringList retrieveDistinctLivreurIds();


    void product_insert_supplier();
    void product_insert_edit_supplier();

    void product_readDbandDisplayTable();
    void product_insert();
    int product_countRows();

    void product_update();
    void product_delete_p();
    void product_read();

//######################################################################################
//######################################################################################

    bool client_verifyClientData(const QString &cin, const QString &nom, const QString &prenom, const QString &email, const QString &num, const QString &region, const QString &ville);

    bool client_insertClientData(const QString &cin, const QString &nom, const QString &prenom, const QString &email, const QString &num, const QString &region, const QString &ville);

    bool client_updateClientData(const QString &cin, const QString &newNom, const QString &newPrenom, const QString &newEmail, const QString &newNum, const QString &newRegion, const QString &newVille);

    bool client_delete_p();


//######################################################################################
//######################################################################################


    bool supplier_verifySupplierData( const QString &id, const QString &nom, const QString &numero, const QString &email, const QString &adress, const QString &region, const QString &ville, const QString &postal);

    bool supplier_insertSupplierData( const QString &id, const QString &nom, const QString &numero, const QString &email, const QString &adress, const QString &region, const QString &ville, const QString &postal);

    bool supplier_delete_p();

    bool supplier_updateSupplierData(const QString &id, const QString &nom, const QString &numero, const QString &email, const QString &adress, const QString &pays, const QString &ville, const QString &postal);


//######################################################################################
//######################################################################################

    QMap<QString, QList<int>> retrieveReclamationsData(const QString &tableName);
    QStringList retrieveAllReclamationsTypes(const QString &tableName);
    QStringList retrieveAllClientsCin(const QString &tableName);

    QString retrievePhoneNumberById(const QString &tableName, const QString &id);



//######################################################################################
//######################################################################################

    bool delivery_Ajouter(const int &ID, const QString &Nom, const QString &Prenom, const QString &CIN, const QString &Adresse_Email, const QString &Numero_de_telephone, const QString &Adresse, const QString &Nombre_des_livraisons, const QString &Salaire);

    QMap<QString, QList<int>> retrieveDeliveryData(const QString &tableName);

    QStringList retrieveAllLivreurIds(const QString &tableName);

    bool delivery_Supprimer(int ID );

    bool delivery_Modifier( const int &ID, const QString &Nom, const QString &Prenom, const QString &CIN, const QString &Adresse_Email, const QString &Numero_de_telephone, const QString &Adresse, const QString &Nombre_des_livraisons, const QString &Salaire);

private:
        QSqlDatabase db;
        Ui::MainWindow* ui;  // Add the ui pointer as a private member variable


};

#endif // DATABASE_H

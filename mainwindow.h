#ifndef MAINWINDOW_H
#define MAINWINDOW_H


#include <QPushButton>
#include <QList>
#include <QMainWindow>
#include <QPushButton>
#include <QStackedWidget>
#include <QDebug>
#include <QtCharts>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QChartView>
#include <QPieSeries>
#include <QPieSlice>
#include <QMap>
#include <QtSql>
#include <QSqlDatabase>
#include <QMessageBox>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QByteArray>
#include <QIODevice>
#include <QZXing>
#include <QPixmap>
#include <QImage>
#include <cstdlib>
#include <ctime>
#include <QStandardPaths>
#include <QPdfWriter>
#include <QPainter>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QFile>
#include <QTextStream>
#include <QHBoxLayout>
#include <iostream>
#include <QStandardItemModel>
#include <QStandardItem>
#include <QStringList>
#include <QPrinter>
#include <QTextDocument>
#include <QTextTable>
#include <QFileDialog>
#include <QDesktopServices>
#include <QUrl>
#include <QFileInfo>
#include <Qt>
#include <QVariant>
#include <QtGlobal>
#include <QSet>
#include <QSqlRecord>
#include <QSortFilterProxyModel>
#include <QIcon>
#include <QComboBox>
#include <QPrintDialog>
#include <QGraphicsScene>
#include <QDesktopServices>
#include <QDir>
#include <QTextTableFormat>
#include <QTextCursor>
#include <QFileDialog>
#include <QLayout>
#include <QFrame>
#include <QSqlError>
#include <QQuickWidget>
#include <QVariant>
#include <QQuickItem>
#include <QIntValidator>
#include <QPair>



#include "database.h"
#include "category.h"
#include "adresse.h"
#include "code128item.h"
#include "smsing.h"
#include "mailing.h"
#include "arduino.h"



QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();


    void login();
    void DisableAllButtons();

public slots:
    void reclamation_loadChart(const QString &chartType);

private slots:
    void on_search_btn_clicked();

    void on_stackedWidget_menu_currentChanged(int index);

    void on_login_btn_1_toggled();
    void on_login_btn_2_toggled();

    void on_employee_btn_1_toggled();
    void on_employee_btn_2_toggled();

    void on_supplier_btn_1_toggled();
    void on_supplier_btn_2_toggled();

    void on_supplier_btn_1_clicked();
    void on_supplier_btn_2_clicked();

    void on_product_btn_1_toggled();
    void on_product_btn_2_toggled();

    void on_product_btn_1_clicked();
    void on_product_btn_2_clicked();

    void on_client_btn_1_toggled();
    void on_client_btn_2_toggled();

    void on_delivery_btn_1_toggled();
    void on_delivery_btn_2_toggled();

    void on_delivery_btn_1_clicked();
    void on_delivery_btn_2_clicked();

    void on_reclamation_btn_1_toggled();
    void on_reclamation_btn_2_toggled();

    void on_reclamation_btn_1_clicked();
    void on_reclamation_btn_2_clicked();

//########################################################
//########################################################


//############ PRODUCT MENU

    void on_add_product_menu_clicked();
    void on_modify_product_menu_clicked();
    void on_stats_product_menu_clicked();

    void on_add_modify_clicked();
    void on_add_stats_clicked();

    void on_modify_add_clicked();
    void on_modify_stats_clicked();

    void on_stats_add_clicked();
    void on_stats_modify_clicked();



//####################################################################
//############ CLIENT MENU

    void on_add_client_menu_clicked();
    void on_modify_client_menu_clicked();
    void on_stats_client_menu_clicked();
    void on_facturation_client_menu_clicked();

    void on_client_btn_2_clicked();
    void on_client_btn_1_clicked();

    void on_add_modify_client_clicked();
    void on_add_facturation_client_clicked();
    void on_add_stats_client_clicked();

    void on_modify_add_client_clicked();
    void on_modify_facturation_client_clicked();
    void on_modify_stats_client_clicked();

    void on_stats_add_client_clicked();
    void on_stats_facturation_client_clicked();
    void on_stats_modify_client_clicked();

    void on_fact_add_client_clicked();
    void on_fact_modify_client_clicked();
    void on_fact_stats_client_clicked();

    void on_sousfact_client_menu_clicked();
    void on_facture_client_menu_clicked();

    void on_soufact_fact_menu_clicked();
    void on_soufact_facture_clicked();
    void on_sousfact_add_client_clicked();
    void on_sousfact_modify_client_clicked();
    void on_sousfact_stats_client_clicked();

    void on_facture_fact_client_clicked();
    void on_facture_sousfact_client_clicked();
    void on_facture_add_client_clicked();
    void on_facture_modify_client_clicked();
    void on_facture_stats_client_clicked();



//####################################################################
//############ SUPPLIER MENU

    void on_add_supplier_menu_clicked();

    void on_modify_supplier_menu_clicked();

    void on_stats_supplier_menu_clicked();

    void on_edit_supplier_info_menu_clicked();

    void on_add_modify_supplier_clicked();

    void on_add_edit_info_supplier_clicked();

    void on_add_stats_supplier_clicked();

    void on_modify_add_supplier_clicked();

    void on_modify_edit_info_supplier_clicked();

    void on_modify_stats_supplier_clicked();

    void on_stats_add_supplier_clicked();

    void on_stats_editinfo_supplier_clicked();

    void on_stats_modify_supplier_clicked();

    void on_editinfo_add_supplier_clicked();

    void on_editinfo_modify_supplier_clicked();

    void on_editinfo_stats_supplier_clicked();





    void on_add_reclamation_menu_clicked();
    void on_modify_reclamation_menu_clicked();
    void on_reclamation_stats_menu_clicked();


    void on_add_modify_reclamation_clicked();
    void on_add_stats_reclamation_clicked();

    void on_modify_add_reclamation_clicked();
    void on_modify_stats_reclamation_clicked();

    void on_stats_add_reclamation_clicked();
    void on_stats_modify_reclamation_clicked();

    void on_nbre_stats_reclamation_clicked();
    void on_nbre_modify_reclamation_clicked();
    void on_nbre_add_reclamation_clicked();

    void on_stats_nbre_reclamation_clicked();
    void on_modify_nbre_reclamation_clicked();
    void on_add_nbre_reclamation_clicked();






    void on_add_delivery_menu_clicked();
    void on_modify_delivery_menu_clicked();
    void on_delivery_stats_menu_clicked();
    void on_delivery_mailing_menu_clicked();
    void on_delivery_map_menu_clicked();


    void on_add_modify_delivery_clicked();
    void on_add_stats_delivery_clicked();
    void on_add_mailing_delivery_clicked();
    void on_add_map_delivery_clicked();


    void on_modify_add_delivery_clicked();
    void on_modify_stats_delivery_clicked();
    void on_modify_map_delivery_clicked();
    void on_modify_mailing_delivery_clicked();

    void on_stats_add_delivery_clicked();
    void on_stats_modify_delivery_clicked();
    void on_stats_mailing_delivery_clicked();
    void on_stats_map_delivery_clicked();


    void on_mailing_add_delivery_clicked();
    void on_mailing_modify_delivery_clicked();
    void on_mailing_stats_delivery_clicked();
    void on_mailing_map_delivery_clicked();


    void on_map_add_delivery_clicked();
    void on_map_modify_delivery_clicked();
    void on_map_stats_delivery_clicked();
    void on_map_mailing_delivery_clicked();




    void toggleTheme();

    void setLightTheme();

    void setDarkTheme();


//###################################################################################
//###################################################################################
//###################################################################################
//###################################################################################
//###################################################################################


    bool verif();

    bool verif_edits();

    void on_product_submit_btn_clicked();

    void on_product_reset_btn_clicked();

    void on_product_update_btn_clicked();

    void on_product_delete_btn_clicked();

    void on_product_reset_btn_2_clicked();

    void on_tableWidget_products_clicked(const QModelIndex &index);

    void populateEditTypeComboBox(const QString& categoryFromDB);

    void populateEditSoustypeComboBox(const QString& categoryFromDB, const QString& subcategoryFromDB);

    void onEditCategorySelected(int index);

    void setupCategories();

    void populateMainCategoryComboBox();

    void onMainCategorySelected(int index);

    void populateDonutChart();

    void on_tableWidget_products_cellDoubleClicked(int row, int column);

    void populateSupplierComboBox();

    void on_product_search_textChanged(const QString &arg1);

    void searchProducts(const QString &searchTerm);

    void on_product_stats_pdf_clicked();

    void generateDonutChartPDF();

    void on_product_sort_btn_clicked();

    QString generateRandomProductCode();

    void on_product_qrcode_clicked();

//###################################################################################
//###################################################################################
//###################################################################################
//###################################################################################

    void on_client_submit_clicked();

    void client_logClientChange(const QString& cinClient, const QString& action);

    void client_setupAdresse();

    void client_populateMainAdresseComboBox();

    void client_onMainAdresseSelected(int index);

    void client_addDataToTableView(const QList<QMap<QString, QString>>& dataList);

    void on_client_delete_clicked();

    void on_client_update_clicked();

    void on_client_reset_clicked();

    void on_client_reset_2_clicked();

    void client_insert_modify(const QString &cin, const QString &nom, const QString &prenom, const QString &email, const QString &phone, const QString &region, const QString &ville);

    void client_populateEditRegionComboBox(const QString& regionFromDB);

    void client_populateEditVilleComboBox(const QString& regionFromDB, const QString& villeFromDB);

    void client_onModifyAdresseSelected(int index);

    void on_clientTab_activated(const QModelIndex &index);

    void on_client_search_textChanged(const QString &searchItem);

    void client_generateSuiviPDF();

    void client_populateDonutChart();

    void client_populateClientComboBox();

    void client_populateProductComboBox();

    void client_populateCINComboBox();

    void client_populateDateComboBox(const QString& clientCIN);

    void on_comboBox_cin_client_currentIndexChanged(int index);

    QString client_generateRandomFactureID();

    bool client_isFactureIDExists(const QString& factureID);

    bool client_livraison_gratuit(int nb_livraison);

    void client_ajout_facture(QString clientCIN, QString orderDate, double total_price);

    void on_ajout_sousfacture_clicked();

    void on_client_facture_clicked();

    double client_calculateTotalPriceWithTVA(const QString& cinClient, const QString& dateAchat);

    double client_calculateProductPrice(const QString& product, int quantity);

    double client_calculatePriceForProduct(const QString& product);

    void on_client_stats_pdf_clicked();

    void on_client_sort_btn_clicked();


//###################################################################################
//###################################################################################
//###################################################################################
//###################################################################################



    void supplier_addDataToTableView(const QList<QMap<QString, QString>>& dataList);

    void on_supplier_submit_clicked();

    void supplier_populateMainPaysComboBox();

    void supplier_populateEditPaysComboBox(const QString& regionFromDB);

    void on_supplier_reset_clicked();

    void on_supplier_delete_btn_clicked();

    void on_supplier_update_btn_clicked();

    void on_tableView_supplier_activated(const QModelIndex &index);

    void supplier_insert_modify(const QString &id, const QString &nom, const QString &numero, const QString &email, const QString &adress, const QString &pays, const QString &ville, const QString &postal);

    void on_supplier_reset_btn_2_clicked();

    void on_supplier_search_textChanged(const QString &arg1);

    void on_supplier_sort_btn_clicked();

    void on_supplier_info_btn_clicked();

    void supplier_pays_stats();


//###################################################################################
//###################################################################################
//###################################################################################
//###################################################################################


    void on_reclamation_submit_clicked();

    void reclamation_addDataToTableView(const QList<QMap<QString, QString>>& dataList);

    void reclamation_generate_barcode(QString name,QString text);

    void reclamation_sendSms(QString phone, QString rec_ref, QString sms_type);

    void reclamation_createPieChartPost(QFrame *frame, const QString &title, QStringList postCategories, const QMap<QString, QList<int>> &data);

    void on_reclamation_update_clicked();

    void on_reclamation_delete_clicked();

    void reclamation_fillRecClientCin(const QString &tableName, QComboBox *comboBox);

    bool reclamation_exportDataToPDF(const QString& filePath);

    QString reclamation_getSaveFilePath(QWidget *parent, QString file_type);

    void on_exporter_en_pdf_clicked();

    void reclamation_calculateStatistics();

    void on_reclamation_sort_clicked();

    void reclamation_populateMainDescriptionComboBox();

    void reclamation_populateEditDescriptionComboBox(const QString& regionFromDB);

    void reclamation_populateMainTypeComboBox();

    void reclamation_populateEditTypeComboBox(const QString& regionFromDB);

    void reclamation_populateEditClinetComboBox(const QString& regionFromDB);





//###################################################################################
//###################################################################################
//###################################################################################
//###################################################################################



    void delivery_addDataToTableView(const QList<QMap<QString, QString>>& dataList);

    void on_delivery_submit_clicked();

    void delivery_loadChart(QString chartType);

    void delivery_createPieChartPost(QFrame *frame, const QString &title, QStringList postCategories, const QMap<QString, QList<int>> &data);




    void on_delivery_delete_clicked();

    void on_delivery_update_clicked();

    void on_delivery_locate_clicked();

    void on_delivery_send_clicked();

    bool delivery_verifMail();

    bool delivery_exportDataToPDF(const QString& filePath);

    QString delivery_getSaveFilePath(QWidget *parent, QString file_type);

    void on_delivery_export_clicked();

    void on_delivery_sort_clicked();



    void on_delivery_search_textChanged(const QString &arg1);

    void on_reclamation_nbre_menu_clicked();

    void on_reclamation_count_btn_clicked();

    void reclamation_populateMainLivreurComboBox();

    void reclamation_populateEditLivreurComboBox(const QString& regionFromDB);

    void populateReclamationDeliveryComboBox();

    void delivery_populateMainLocationComboBox();


//#####################################################################################
//#################### ARDUINO SCENARIOS

    //void reclamation_delivery_recherche(int id);

    //void reclamation_delivery_Read_Data();


    void client_produit_readData();


    bool client_produit_processFirstMenu(const QStringList& lines);

    bool client_produit_processSecondMenu(const QStringList& lines);

    bool client_produit_processThirdMenu(const QStringList& lines);

    bool client_produit_processForthMenu(const QStringList& lines);




    bool client_produit_checkIfCINExists(const QString& cinClient);

    bool client_produit_checkIfProductExists(const QString& productCode);

    bool client_produit_checkIfDateExists(const QDate& orderDate);

    void client_produit_fetchBillingInformation(const QString& cinClient, const QDate& orderDate);

    void client_produit_fetchClientProducts(QString cinClient);

    void client_produit_updateOrderClient(QString cinClient, int orderNumber);

    void client_produit_updateProductQuantity(const QString& productCode, int quantity, int sous_menu);


//#############################################################################################
//#############################################################################################

    void on_stats_add_employee_clicked();

    void on_stats_modify_employee_clicked();

    void on_modify_stats_employee_clicked();

    void on_modify_add_employee_clicked();

    void on_add_modify_employee_clicked();

    void on_add_stats_employee_clicked();

    void on_add_employee_menu_clicked();

    void on_modify_employee_menu_clicked();

    void on_stats_employee_menu_clicked();

    void on_login_password_eye_clicked();


    void employee_populateMainFunctionComboBox();
    void employee_populateEditFunctionComboBox(const QString& regionFromDB);


    void on_login_login_btn_clicked();

    void on_logout_btn_clicked();


    void on_tableView_delivery_clicked(const QModelIndex &index);

    void on_tableView_reclamation_clicked(const QModelIndex &index);





private:
    Ui::MainWindow *ui;
    database *db;  // Declare the database object

    arduino ard;

    QList<Category> categories;

    QtCharts::QChartView* donutChartView;

    QList <adresse> adresses;

    Code128Item * m_Barcode;
    QString selectedRef;
    Smsing smser;
    QMessageBox msgBox;
    QGraphicsScene m_Scene;


    Mailing mailer;
    QMap<QString, QPair<double, double>> coordinateMap;


    bool isDarkTheme; // Flag to track the current theme state


signals:
    void setCenterPostion(QVariant, QVariant);
    void setLocationMarking(QVariant, QVariant);


};
#endif // MAINWINDOW_H

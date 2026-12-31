#include "mainwindow.h"
#include "ui_mainwindow.h"

QSqlQueryModel *model;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowIcon(QIcon("://icons/fly_box.ico"));

    ///arduino

    int ret = ard.connect_arduino(); // lancer la connexion à arduino

    switch(ret)
    {
        case(0):qDebug()<< "arduino is available and connected to : "<< ard.getarduino_port_name();
            break;

        case(1):qDebug() << "arduino is available but not connected to :" <<ard.getarduino_port_name();
            break;

        case(-1):qDebug() << "arduino is not available";
    }


    ///App Theme
    isDarkTheme = true; // Start with the dark theme
    setDarkTheme(); // Apply the initial dark theme

    connect(ui->toggleThemeButton, SIGNAL(clicked()), this, SLOT(toggleTheme()));

    ui->icon_only_widget->hide();
    ui->stackedWidget_menu->setCurrentIndex(0);
    ui->login_btn_2->setChecked(true);

    connect(ui->search_btn, SIGNAL(clicked()), this, SLOT(on_search_btn_clicked()));
    connect(ui->stackedWidget_menu, SIGNAL(currentChanged(int)), this, SLOT(on_stackedWidget_menu_currentChanged(int)));
    connect(ui->login_btn_1, SIGNAL(toggled(bool)), this, SLOT(on_login_btn_1_toggled()));
    connect(ui->login_btn_2, SIGNAL(toggled(bool)), this, SLOT(on_login_btn_2_toggled()));
    connect(ui->employee_btn_1, SIGNAL(toggled(bool)), this, SLOT(on_employee_btn_1_toggled()));
    connect(ui->employee_btn_2, SIGNAL(toggled(bool)), this, SLOT(on_employee_btn_2_toggled()));
    connect(ui->supplier_btn_1, SIGNAL(toggled(bool)), this, SLOT(on_supplier_btn_1_toggled()));
    connect(ui->supplier_btn_2, SIGNAL(toggled(bool)), this, SLOT(on_supplier_btn_2_toggled()));
    connect(ui->product_btn_1, SIGNAL(toggled(bool)), this, SLOT(on_product_btn_1_toggled()));
    connect(ui->product_btn_2, SIGNAL(toggled(bool)), this, SLOT(on_product_btn_2_toggled()));
    connect(ui->client_btn_1, SIGNAL(toggled(bool)), this, SLOT(on_client_btn_1_toggled()));
    connect(ui->client_btn_2, SIGNAL(toggled(bool)), this, SLOT(on_client_btn_2_toggled()));
    connect(ui->delivery_btn_1, SIGNAL(toggled(bool)), this, SLOT(on_delivery_btn_1_toggled()));
    connect(ui->delivery_btn_2, SIGNAL(toggled(bool)), this, SLOT(on_delivery_btn_2_toggled()));
    connect(ui->reclamation_btn_1, SIGNAL(toggled(bool)), this, SLOT(on_reclamation_btn_1_toggled()));
    connect(ui->reclamation_btn_2, SIGNAL(toggled(bool)), this, SLOT(on_reclamation_btn_2_toggled()));


    // Create the data_base object and pass the ui pointer
    db = new database(ui, this);


    db->connectToDatabase();

    db->product_readDbandDisplayTable();

    setupCategories();
    populateMainCategoryComboBox();
    connect(ui->product_type, SIGNAL(currentIndexChanged(int)), this, SLOT(onMainCategorySelected(int)));

    populateEditTypeComboBox("DEFAULT");
    connect(ui->edit_type, SIGNAL(currentIndexChanged(int)), this, SLOT(onEditCategorySelected(int)));

    populateSupplierComboBox();
    populateDonutChart();

    connect(ui->tableWidget_products, SIGNAL(cellDoubleClicked(int, int)), this, SLOT(on_tableWidget_products_cellDoubleClicked(int, int)));

    connect(ui->product_search, SIGNAL(textChanged(const QString &)), this, SLOT(on_product_search_textChanged(const QString &)));



    connect(ui->client_search, SIGNAL(textChanged(const QString &)), this, SLOT(on_client_search_textChanged(const QString &)));

    client_setupAdresse();
    client_populateMainAdresseComboBox();
    connect(ui->client_region, SIGNAL(currentIndexChanged(int)), this, SLOT(client_onMainAdresseSelected(int)));

    connect(ui->edit_region_client, SIGNAL(currentIndexChanged(int)), this, SLOT(client_onModifyAdresseSelected(int)));

    client_populateEditRegionComboBox("DEFAULT");

    ui->client_phone->setInputMask("+216 99 999 999;_");
    ui->client_cin->setPlaceholderText("enter cin");
    ui->client_nom->setPlaceholderText("enter name");
    ui->client_email->setPlaceholderText("enter email");
    ui->client_prenom->setPlaceholderText("enter familly name");

    ui->edit_cin_client->setPlaceholderText("enter cin");
    ui->edit_nom_client->setPlaceholderText("enter name");
    ui->edit_prenom_client->setPlaceholderText("enter familly name");
    ui->edit_email_client->setPlaceholderText("enter email");
    ui->edit_numero_client->setInputMask("+216 99 999 999;_");
    ui->client_search->setPlaceholderText(" Search...");

    connect(ui->clientTab, SIGNAL(activated(const QModelIndex &)), this, SLOT(on_clientTab_activated(const QModelIndex &)));

    client_populateDonutChart();

    client_addDataToTableView(db->retrieveAllDataAsList("client"));

    connect(ui->client_detect, &QPushButton::clicked, this, &MainWindow::client_generateSuiviPDF);

    client_populateClientComboBox();

    client_populateProductComboBox();

    client_populateCINComboBox();

    connect(ui->comboBox_cin_client, SIGNAL(currentIndexChanged(int)), this, SLOT(on_comboBox_cin_client_currentIndexChanged(int)));


    supplier_populateMainPaysComboBox();

    supplier_addDataToTableView(db->retrieveAllDataAsList("FOURNISSEUR"));

    supplier_populateEditPaysComboBox("DEFAULT");


    supplier_pays_stats();



    reclamation_addDataToTableView(db->retrieveAllDataAsList("RECLAMATIONS"));

    reclamation_loadChart("reclamations");

    reclamation_populateEditClinetComboBox("DEFAULT");
    reclamation_fillRecClientCin("client", ui->reclamation_client);

    reclamation_populateMainDescriptionComboBox();
    reclamation_populateEditDescriptionComboBox("DEFAULT");

    reclamation_populateMainTypeComboBox();
    reclamation_populateEditTypeComboBox("DEFAULT");

    reclamation_populateMainLivreurComboBox();
    reclamation_populateEditLivreurComboBox("DEFAULT");

    populateReclamationDeliveryComboBox();




    ui->delivery_id->setValidator(new QIntValidator(0,9999999,this));


    delivery_addDataToTableView(db->retrieveAllDataAsList("livreur"));

    coordinateMap["Tunis"]= QPair<double, double>(36.792700, 10.110000);
    coordinateMap["Sousse"]= QPair<double, double>(35.828188, 10.629040);
    coordinateMap["Mahdia"]= QPair<double, double>(35.511613, 11.044436);

    ui->quickWidget_MapView->setSource(QUrl(QStringLiteral("qrc:/qml/QmlMap.qml")));
    ui->quickWidget_MapView->show();

    auto Obje = ui->quickWidget_MapView->rootObject();

    connect(this, SIGNAL(setCenterPostion(QVariant, QVariant)), Obje, SLOT(setCenterPosition(QVariant, QVariant)));
    connect(this, SIGNAL(setLocationMarking(QVariant, QVariant)), Obje, SLOT(setLocationMarking(QVariant, QVariant)));

    double x = coordinateMap["Tunis"].first;
    double y = coordinateMap["Tunis"].second;
    emit setCenterPostion(x, y);
    emit setLocationMarking(x, y);

    delivery_populateMainLocationComboBox();

    delivery_loadChart("DeliveryDistribution");



    DisableAllButtons();



    employee_populateMainFunctionComboBox();
    employee_populateEditFunctionComboBox("DEFAULT");




    connect(ard.getserial(), &QSerialPort::readyRead, this, &MainWindow::client_produit_readData);


}


MainWindow::~MainWindow()
{
    delete ui;
}



void MainWindow::on_search_btn_clicked() {

    ui->stackedWidget_menu->setCurrentIndex(7);
    QString search_text = ui->search_input->text().trimmed();
    if (!search_text.isEmpty())
    {
        ui->label_9->setText(search_text);
    }
}


void MainWindow::on_stackedWidget_menu_currentChanged(int index) {

    QList<QPushButton*> btn_list = ui->icon_only_widget->findChildren<QPushButton*>() +
                                    ui->full_menu_widget->findChildren<QPushButton*>();

    for (auto btn : btn_list)
    {
        if (index == 7 || index == 8)
        {
            btn->setAutoExclusive(false);
            btn->setChecked(false);
        }
        else
        {
            btn->setAutoExclusive(true);
        }
    }
}


//____________LOGIN
void MainWindow::on_login_btn_1_toggled() {
    ui->stackedWidget_menu->setCurrentIndex(0);
}

void MainWindow::on_login_btn_2_toggled() {
    ui->stackedWidget_menu->setCurrentIndex(0);
}


//____________EMPLOYEE
void MainWindow::on_employee_btn_1_toggled() {
    ui->stackedWidget_menu->setCurrentIndex(1);
}

void MainWindow::on_employee_btn_2_toggled() {
    ui->stackedWidget_menu->setCurrentIndex(1);
}


//____________SUPPLIER
void MainWindow::on_supplier_btn_1_toggled() {
    ui->stackedWidget_menu->setCurrentIndex(2);
}

void MainWindow::on_supplier_btn_2_toggled() {
    ui->stackedWidget_menu->setCurrentIndex(2);
}


//____________PRODUCT
void MainWindow::on_product_btn_1_toggled() {
    ui->stackedWidget_menu->setCurrentIndex(3);
}

void MainWindow::on_product_btn_2_toggled() {
    ui->stackedWidget_menu->setCurrentIndex(3);
}


//____________CLIENT
void MainWindow::on_client_btn_1_toggled() {
    ui->stackedWidget_menu->setCurrentIndex(4);
}

void MainWindow::on_client_btn_2_toggled() {
    ui->stackedWidget_menu->setCurrentIndex(4);
}


//____________DELIVERY
void MainWindow::on_delivery_btn_1_toggled() {
    ui->stackedWidget_menu->setCurrentIndex(5);
}

void MainWindow::on_delivery_btn_2_toggled() {
    ui->stackedWidget_menu->setCurrentIndex(5);
}


//____________RECLAMATION
void MainWindow::on_reclamation_btn_1_toggled()
{
    ui->stackedWidget_menu->setCurrentIndex(6);
}

void MainWindow::on_reclamation_btn_2_toggled()
{
    ui->stackedWidget_menu->setCurrentIndex(6);
}






//____________PRODUCT MENU
void MainWindow::on_add_product_menu_clicked()
{
    ui->stackedWidget_product->setCurrentIndex(1);
}

void MainWindow::on_modify_product_menu_clicked()
{
    ui->stackedWidget_product->setCurrentIndex(2);
}

void MainWindow::on_stats_product_menu_clicked()
{
    ui->stackedWidget_product->setCurrentIndex(3);
}



void MainWindow::on_product_btn_2_clicked()
{
    ui->stackedWidget_product->setCurrentIndex(0);
}

void MainWindow::on_product_btn_1_clicked()
{
    ui->stackedWidget_product->setCurrentIndex(0);
}




//____________PRODUCT ADD
void MainWindow::on_add_modify_clicked()
{
    ui->stackedWidget_product->setCurrentIndex(2);
}

void MainWindow::on_add_stats_clicked()
{
    ui->stackedWidget_product->setCurrentIndex(3);
}


//____________PRODUCT MODIFY
void MainWindow::on_modify_add_clicked()
{
    ui->stackedWidget_product->setCurrentIndex(1);
}

void MainWindow::on_modify_stats_clicked()
{
    ui->stackedWidget_product->setCurrentIndex(3);
}



//____________PRODUCT STATS
void MainWindow::on_stats_add_clicked()
{
    ui->stackedWidget_product->setCurrentIndex(1);
}

void MainWindow::on_stats_modify_clicked()
{
    ui->stackedWidget_product->setCurrentIndex(2);
}




//____________CLIENT MENU
void MainWindow::on_add_client_menu_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(1);
}

void MainWindow::on_modify_client_menu_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(2);
}

void MainWindow::on_stats_client_menu_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(3);
}

void MainWindow::on_facturation_client_menu_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(4);
    ui->stackedWidget_facturation->setCurrentIndex(0);
}



void MainWindow::on_client_btn_2_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(0);
}

void MainWindow::on_client_btn_1_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(0);
}




void MainWindow::on_add_modify_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(2);
}

void MainWindow::on_add_facturation_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(4);
    ui->stackedWidget_facturation->setCurrentIndex(0);
}

void MainWindow::on_add_stats_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(3);
}




void MainWindow::on_modify_add_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(1);
}

void MainWindow::on_modify_facturation_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(4);
    ui->stackedWidget_facturation->setCurrentIndex(0);
}

void MainWindow::on_modify_stats_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(3);
}



void MainWindow::on_stats_add_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(1);
}

void MainWindow::on_stats_facturation_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(4);
    ui->stackedWidget_facturation->setCurrentIndex(0);
}

void MainWindow::on_stats_modify_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(2);
}





void MainWindow::on_fact_add_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(1);
}

void MainWindow::on_fact_modify_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(2);
}

void MainWindow::on_fact_stats_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(3);
}

void MainWindow::on_sousfact_client_menu_clicked()
{
    ui->stackedWidget_facturation->setCurrentIndex(1);
}

void MainWindow::on_facture_client_menu_clicked()
{
    ui->stackedWidget_facturation->setCurrentIndex(2);
}

void MainWindow::on_soufact_fact_menu_clicked()
{
    ui->stackedWidget_facturation->setCurrentIndex(0);
}

void MainWindow::on_soufact_facture_clicked()
{
    ui->stackedWidget_facturation->setCurrentIndex(2);
}


void MainWindow::on_sousfact_add_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(1);
}

void MainWindow::on_sousfact_modify_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(2);
}

void MainWindow::on_sousfact_stats_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(3);
}





void MainWindow::on_facture_fact_client_clicked()
{
    ui->stackedWidget_facturation->setCurrentIndex(0);
}

void MainWindow::on_facture_sousfact_client_clicked()
{
    ui->stackedWidget_facturation->setCurrentIndex(1);
}

void MainWindow::on_facture_add_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(1);
}

void MainWindow::on_facture_modify_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(2);
}

void MainWindow::on_facture_stats_client_clicked()
{
    ui->stackedWidget_client->setCurrentIndex(3);
}




//____________SUPPLIER MENU
void MainWindow::on_add_supplier_menu_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(1);
}

void MainWindow::on_modify_supplier_menu_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(2);
}

void MainWindow::on_stats_supplier_menu_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(3);
}

void MainWindow::on_edit_supplier_info_menu_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(4);
}


void MainWindow::on_supplier_btn_2_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(0);
}

void MainWindow::on_supplier_btn_1_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(0);
}



void MainWindow::on_add_modify_supplier_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(2);
}

void MainWindow::on_add_edit_info_supplier_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(4);
}

void MainWindow::on_add_stats_supplier_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(3);
}




void MainWindow::on_modify_add_supplier_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(1);
}

void MainWindow::on_modify_edit_info_supplier_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(4);
}

void MainWindow::on_modify_stats_supplier_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(3);
}



void MainWindow::on_stats_add_supplier_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(1);
}

void MainWindow::on_stats_editinfo_supplier_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(4);
}

void MainWindow::on_stats_modify_supplier_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(2);
}





void MainWindow::on_editinfo_add_supplier_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(1);
}

void MainWindow::on_editinfo_modify_supplier_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(2);
}

void MainWindow::on_editinfo_stats_supplier_clicked()
{
    ui->stackedWidget_supplier->setCurrentIndex(3);
}








//____________RECLAMATION MENU
void MainWindow::on_add_reclamation_menu_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(1);
}

void MainWindow::on_modify_reclamation_menu_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(2);
}

void MainWindow::on_reclamation_stats_menu_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(3);
}

void MainWindow::on_reclamation_nbre_menu_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(4);
}


void MainWindow::on_reclamation_btn_2_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(0);
}

void MainWindow::on_reclamation_btn_1_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(0);
}


//____________RECLAMATION ADD
void MainWindow::on_add_modify_reclamation_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(2);
}

void MainWindow::on_add_stats_reclamation_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(3);
}

void MainWindow::on_add_nbre_reclamation_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(4);
}


//____________RECLAMATION MODIFY
void MainWindow::on_modify_add_reclamation_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(1);
}

void MainWindow::on_modify_stats_reclamation_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(3);
}

void MainWindow::on_modify_nbre_reclamation_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(4);
}


//____________RECLAMATION STATS
void MainWindow::on_stats_add_reclamation_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(1);
}

void MainWindow::on_stats_modify_reclamation_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(2);
}

void MainWindow::on_stats_nbre_reclamation_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(4);
}


//____________RECLAMATION NBRE
void MainWindow::on_nbre_add_reclamation_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(1);
}

void MainWindow::on_nbre_modify_reclamation_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(2);
}

void MainWindow::on_nbre_stats_reclamation_clicked()
{
    ui->stackedWidget_reclamation->setCurrentIndex(3);
}







//____________DELIVERY MENU
void MainWindow::on_add_delivery_menu_clicked()
{
    ui->stackedWidget_delivery->setCurrentIndex(1);
}

void MainWindow::on_modify_delivery_menu_clicked()
{
    ui->stackedWidget_delivery->setCurrentIndex(2);
}

void MainWindow::on_delivery_stats_menu_clicked()
{
    ui->stackedWidget_delivery->setCurrentIndex(3);
}

void MainWindow::on_delivery_mailing_menu_clicked()
{
    ui->stackedWidget_delivery->setCurrentIndex(4);
}

void MainWindow::on_delivery_map_menu_clicked()
{
    ui->stackedWidget_delivery->setCurrentIndex(5);
}





void MainWindow::on_delivery_btn_1_clicked()
{
    ui->stackedWidget_delivery->setCurrentIndex(0);
}

void MainWindow::on_delivery_btn_2_clicked()
{
    ui->stackedWidget_delivery->setCurrentIndex(0);
}







void MainWindow::on_add_modify_delivery_clicked()
{
    ui->stackedWidget_delivery->setCurrentIndex(2);
}

void MainWindow::on_add_stats_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(3);
}

void MainWindow::on_add_mailing_delivery_clicked()
{
    ui->stackedWidget_delivery->setCurrentIndex(4);
}

void MainWindow::on_add_map_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(5);
}







void MainWindow::on_modify_add_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(1);
}

void MainWindow::on_modify_stats_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(3);
}

void MainWindow::on_modify_mailing_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(4);
}

void MainWindow::on_modify_map_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(5);
}




void MainWindow::on_stats_add_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(1);
}
void MainWindow::on_stats_modify_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(2);
}
void MainWindow::on_stats_mailing_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(4);
}
void MainWindow::on_stats_map_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(5);
}




void MainWindow::on_mailing_add_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(1);
}

void MainWindow::on_mailing_modify_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(2);
}

void MainWindow::on_mailing_stats_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(3);
}

void MainWindow::on_mailing_map_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(5);
}




void MainWindow::on_map_add_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(1);
}

void MainWindow::on_map_modify_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(2);
}

void MainWindow::on_map_stats_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(3);
}

void MainWindow::on_map_mailing_delivery_clicked(){
    ui->stackedWidget_delivery->setCurrentIndex(4);
}




//____________ EMPLOYEE
void MainWindow::on_add_employee_menu_clicked()
{
    ui->stackedWidget_employee->setCurrentIndex(1);
}

void MainWindow::on_modify_employee_menu_clicked()
{
    ui->stackedWidget_employee->setCurrentIndex(2);
}

void MainWindow::on_stats_employee_menu_clicked()
{
    ui->stackedWidget_employee->setCurrentIndex(3);
}




//____________ EMPLOYEE ADD
void MainWindow::on_add_modify_employee_clicked()
{
    ui->stackedWidget_employee->setCurrentIndex(2);
}

void MainWindow::on_add_stats_employee_clicked()
{
    ui->stackedWidget_employee->setCurrentIndex(3);
}



//____________ EMPLOYEE MODIFY
void MainWindow::on_modify_stats_employee_clicked()
{
    ui->stackedWidget_employee->setCurrentIndex(3);
}

void MainWindow::on_modify_add_employee_clicked()
{
    ui->stackedWidget_employee->setCurrentIndex(1);
}



//____________ EMPLOYEE STATS
void MainWindow::on_stats_add_employee_clicked()
{
    ui->stackedWidget_employee->setCurrentIndex(1);
}

void MainWindow::on_stats_modify_employee_clicked()
{
    ui->stackedWidget_employee->setCurrentIndex(2);
}








void MainWindow::toggleTheme()
{
    if (isDarkTheme)
    {
        setLightTheme();
    }
    else
    {
        setDarkTheme();
    }
    isDarkTheme = !isDarkTheme; // Toggle theme state
}

void MainWindow::setDarkTheme()
{
    //ui->toggleThemeButton->setIcon(QIcon(":/icons/styles/dark.ico"));

    // Apply Dark Theme
    QFile file(":/styles/dark_mode.qss"); // Path to your dark theme stylesheet
    file.open(QFile::ReadOnly | QFile::Text);
    QTextStream stream(&file);
    qApp->setStyleSheet(stream.readAll());
    file.close();
}

void MainWindow::setLightTheme()
{
    //ui->toggleThemeButton->setIcon(QIcon(":/icons/styles/white.ico"));

    // Apply Light Theme
    QFile file(":/styles/light_mode.qss"); // Path to your light theme stylesheet
    file.open(QFile::ReadOnly | QFile::Text);
    QTextStream stream(&file);
    qApp->setStyleSheet(stream.readAll());
    file.close();
}









//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################



bool MainWindow::verif()
{
    QString to_verify, to_verify_p, to_verify_d, to_verify_s, to_verify_t, to_verify_st, error_txt, to_verify_c, to_verify_q;


    QRegExp rxRule, rxRule_p, regExp;

    to_verify_c = ui->product_code->text();
    to_verify_s = ui->product_supplier->currentText();
    to_verify_t = ui->product_type->currentText();
    to_verify_st = ui->product_soustype->currentText();
    to_verify = ui->product_name->text();
    to_verify_p = ui->product_price->text();
    to_verify_d = ui->product_description->toPlainText(); // Retrieve text from QTextEdit
    to_verify_q = ui->product_quantity->text();



    // Regular expression pattern to match alphabets only
    rxRule = QRegExp("^[a-zA-Z]{2,}$");

    // Regular expression pattern to match numeric characters and spaces
    rxRule_p = QRegExp("^[0-9 ]+$");

    // Create a regular expression pattern for the input format
    regExp = QRegExp("^[a-zA-Z0-9]{4}-[a-zA-Z0-9]{4}-[a-zA-Z0-9]{4}$");

    // Set the regular expression as the validator for the lineEdit_code
    //QRegExpValidator *validator = new QRegExpValidator(regExp, this);
    //ui->lineEdit_code->setValidator(validator);




    if (to_verify_c.isEmpty() || !regExp.exactMatch(to_verify_c)) {
        //QMessageBox::warning(this, "Invalid Code", "Invalid Product Code. Please enter a valid code in the format 'AB12-34CD-E5F6'.");
        //ui->lineEdit_code->setFocus(); // Set focus back to lineEdit_code for correction
        error_txt = "Invalid Product Code. Please enter the Product Code again.";
        ui->error_lb->setText(error_txt);
        return false;
    }
    else if (to_verify_s.isEmpty()) {
        error_txt = "Invalid Product Supplier. Please enter the Product Supplier again.";
        ui->error_lb->setText(error_txt);
        return false;
    }
    else if (to_verify_s == "Choose Supplier") {
        error_txt = "Please select a valid product supplier.";
        ui->error_lb->setText(error_txt);
        return false;
    }
    else if (to_verify_t == "Choose Category") {
        error_txt =  "Invalid Category, Please select a valid Product category.";
        ui->error_lb->setText(error_txt);
        return false;
    }
    else if (to_verify_t.trimmed().isEmpty()) {
        error_txt = "Invalid Product Category. Please enter the Product Category again.";
        ui->error_lb->setText(error_txt);
        return false;
    }
    else if (to_verify_st.isEmpty()) {
        error_txt =  "Invalid Sous-Category, Please enter the Product Sous-Category.";
        ui->error_lb->setText(error_txt);
        return false;
    }
    else if (!rxRule.exactMatch(to_verify)) {
        error_txt = "Invalid Product Name. Please enter at least 2 alphabet characters.";
        ui->error_lb->setText(error_txt);
        return false;
    }
    else if (!rxRule_p.exactMatch(to_verify_p)) {
        error_txt = "Invalid Product Price. Please enter numeric characters only.";
        ui->error_lb->setText(error_txt);
        return false;
    }
    else if (to_verify_d.trimmed().length() < 5 || to_verify_d.trimmed().length() > 255) {
        error_txt = "Invalid Product Description. Please enter a description with 5 to 255 characters.";
        ui->error_lb->setText(error_txt);
        return false;
    }
    else if (to_verify_d.trimmed().length() < 5 || to_verify_d.trimmed().length() > 255) {
        error_txt = "Invalid Product Quantity. Please enter a valid Quantity ( > 0 ).";
        ui->error_lb->setText(error_txt);
        return false;
    }





    ui->error_lb->setText(error_txt);
    return true;

}


bool MainWindow::verif_edits()
{
    QString to_verify, to_verify_p, to_verify_d, to_verify_s, to_verify_t, to_verify_st, to_verify_q ;


    QRegExp rxRule, rxRule_p ;
    qDebug() << "alert";


    to_verify_s = ui->edit_supplier->currentText();
    to_verify_t = ui->edit_type->currentText();
    to_verify_st = ui->edit_soustype->currentText();
    to_verify = ui->edit_name->text();
    to_verify_p = ui->edit_price->text();
    to_verify_d = ui->edit_description->toPlainText();
    to_verify_q = ui->edit_quantite->text();



    // Regular expression pattern to match alphabets only
    rxRule = QRegExp("^[a-zA-Z]{2,}$");

    // Regular expression pattern to match numeric characters and spaces
    rxRule_p = QRegExp("^[0-9 ]+$");


    if (to_verify_s.isEmpty()) {
        QMessageBox::warning(this, "Invalid Supplier", "Please enter the Product Supplier again.");
        return false;
    }
    else if (to_verify_s == "Choose Supplier") {
        QMessageBox::warning(this, "Invalid Supplier", "Please select a valid Product supplier.");
        return false;
    }
    else if (to_verify_t == "Choose Category") {
        QMessageBox::warning(this, "Invalid Category", "Please select a valid Product category.");
        return false;
    }
    else if (to_verify_st.isEmpty()) {
        QMessageBox::warning(this, "Invalid Sous-Category", "Please enter the Product Sous-Category.");
        return false;
    }
    else if (to_verify_t.trimmed().isEmpty()) {
        QMessageBox::warning(this, "Invalid Product Type", "Please enter the Product Type again.");
        return false;
    }
    else if (!rxRule.exactMatch(to_verify)) {
        QMessageBox::warning(this, "Invalid Product Name", "Please enter at least 2 alphabet characters.");
        return false;
    }
    else if (!rxRule_p.exactMatch(to_verify_p)) {
        QMessageBox::warning(this, "Invalid Product Price", "Please enter numeric characters only.");
        return false;
    }
    else if (to_verify_d.trimmed().length() < 5 || to_verify_d.trimmed().length() > 255) {
        QMessageBox::warning(this, "Invalid Product Description", "Please enter a description with 5 to 255 characters.");
        return false;
    }
    else if (to_verify_q == "0") {
        QMessageBox::warning(this, "Invalid Product Quantity", "Please enter a valid Quantity ( > 0 ).");
        return false;
    }


    return true;

}




void MainWindow::on_product_submit_btn_clicked()
{

    if(verif()){

        db->product_insert();

        ui->product_code->clear();
        ui->product_name->clear();
        ui->product_price->clear();
        ui->product_description->clear();
        ui->product_supplier->setCurrentIndex(0);

        ui->product_type->setCurrentIndex(0);

        ui->product_soustype->setCurrentIndex(0);

        ui->error_lb->clear();

        ui->qrCodeImageLabel->clear();


    }
    else
    {
        QMessageBox::warning(this, "Error", "Verify your inputs!");
    }


}


void MainWindow::on_product_reset_btn_clicked()
{
    ui->product_code->clear();
    ui->product_name->clear();
    ui->product_price->clear();
    ui->product_description->clear();
    ui->product_supplier->setCurrentIndex(0);

    ui->product_type->setCurrentIndex(0);

    ui->product_soustype->setCurrentIndex(0);

    ui->error_lb->clear();

    ui->qrCodeImageLabel->clear();
}



void MainWindow::on_product_update_btn_clicked()
{

    if(verif_edits()){

        db->product_update();
    }
    else
    {
        QMessageBox::warning(this, "Error", "Verify your new inputs!");
    }

    ui->edit_code->clear();
    ui->edit_name->clear();
    ui->edit_price->clear();
    ui->edit_description->clear();

    ui->edit_supplier->setCurrentIndex(0);

    ui->edit_type->setCurrentIndex(0);

    ui->edit_soustype->setCurrentIndex(0);

    db -> product_insert_edit_supplier();

}


void MainWindow::on_product_delete_btn_clicked()
{
    db->product_delete_p();

    ui->edit_code->clear();
    ui->edit_name->clear();
    ui->edit_price->clear();
    ui->edit_description->clear();

    ui->edit_supplier->setCurrentIndex(0);

    ui->edit_type->setCurrentIndex(0);

    ui->edit_soustype->setCurrentIndex(0);

    db -> product_insert_edit_supplier();
}


void MainWindow::on_product_reset_btn_2_clicked()
{
    ui->edit_code->clear();
    ui->edit_name->clear();
    ui->edit_price->clear();
    ui->edit_description->clear();

    ui->edit_supplier->setCurrentIndex(0);

    ui->edit_type->setCurrentIndex(0);

    ui->edit_soustype->setCurrentIndex(0);

    db -> product_insert_edit_supplier();
}


void MainWindow::on_tableWidget_products_clicked(const QModelIndex &index)
{
    // Retrieve the values from the selected row in the table
    QString code = ui->tableWidget_products->model()->data(ui->tableWidget_products->model()->index(index.row(), 0)).toString(); // Assuming CODE is in the first column
    QString supplier = ui->tableWidget_products->model()->data(ui->tableWidget_products->model()->index(index.row(), 1)).toString(); // Assuming SUPPLIER is in the second column
    QString type = ui->tableWidget_products->model()->data(ui->tableWidget_products->model()->index(index.row(), 2)).toString(); // Assuming TYPE is in the third column
    QString sousType = ui->tableWidget_products->model()->data(ui->tableWidget_products->model()->index(index.row(), 3)).toString(); // Assuming SOUSTYPE is in the fourth column
    QString name = ui->tableWidget_products->model()->data(ui->tableWidget_products->model()->index(index.row(), 4)).toString(); // Assuming NAME is in the fifth column
    QString price = ui->tableWidget_products->model()->data(ui->tableWidget_products->model()->index(index.row(), 5)).toString(); // Assuming PRICE is in the sixth column
    QString description = ui->tableWidget_products->model()->data(ui->tableWidget_products->model()->index(index.row(), 6)).toString(); // Assuming DESCRIPTION is in the seventh column
    QString quantite = ui->tableWidget_products->model()->data(ui->tableWidget_products->model()->index(index.row(), 7)).toString(); // Assuming QUANTITY is in the eighth column

    QSqlQuery query;

    // Use a prepared statement to prevent SQL injection
    query.prepare("SELECT * FROM PRODUCTS WHERE CODE = :code AND SUPPLIER = :supplier AND TYPE = :type AND SOUSTYPE = :sousType AND NAME = :name AND PRICE = :price AND DESCRIPTION = :description AND QUANTITE = :quantite");
    query.bindValue(":code", code);
    query.bindValue(":supplier", supplier);
    query.bindValue(":type", type);
    query.bindValue(":sousType", sousType);
    query.bindValue(":name", name);
    query.bindValue(":price", price);
    query.bindValue(":description", description);
    query.bindValue(":quantite", quantite);

    if (query.exec())
    {

        QString supplierName;
        QString categoryFromDB;
        QString subcategoryFromDB;

        if (query.next())
        {
            // Clear the QLineEdit fields before setting new values
            ui->edit_code->clear();
            ui->edit_supplier->clear();
            ui->edit_type->clear();
            ui->edit_name->clear();
            ui->edit_price->clear();
            ui->edit_description->clear();

            ui->edit_code->setText(query.value(0).toString());

            supplierName = query.value(1).toString();

            // Assume query.value(2) contains category and query.value(3) contains subcategory
            categoryFromDB = query.value(2).toString();
            subcategoryFromDB = query.value(3).toString();

            // Set the default text of ui->edit_type and ui->edit_soustype


            ui->edit_name->setText(query.value(4).toString());
            ui->edit_price->setText(query.value(5).toString());
            ui->edit_description->setText(query.value(6).toString());
            ui->edit_quantite->setValue(query.value(7).toInt());
        }


        // Populate the edit_type and edit_soustype combo boxes
        populateEditTypeComboBox(categoryFromDB);
        populateEditSoustypeComboBox(categoryFromDB, subcategoryFromDB);


        //update the supplier names
        query.prepare("SELECT DISTINCT SUPPLIER AS NOM_DE_LA_SOCIETE FROM PRODUCTS UNION SELECT DISTINCT NOM_DE_LA_SOCIETE FROM FOURNISSEUR");

        if (query.exec())
        {
            ui->edit_supplier->clear(); // Clear existing items in the combobox

            while (query.next())
            {
                // Retrieve supplier names from the query and add them to the combobox
                ui->edit_supplier->addItem(query.value("NOM_DE_LA_SOCIETE").toString());
            }
        }

        ui->edit_supplier->setCurrentText(supplierName);

     }
     else
     {
         qDebug() << "Failed to execute query:" << query.lastError().text();
     }

}


void MainWindow::populateEditTypeComboBox(const QString& categoryFromDB)
{
    if(categoryFromDB == "DEFAULT")
    {
        ui->edit_type->clear(); // Clear existing items in the combobox

        // Create a standard item model
        QStandardItemModel *model = new QStandardItemModel(this);

        // Add default item ("Choose Supplier") without making it selectable
        QStandardItem *item = new QStandardItem("Choose Category");
        item->setSelectable(false);
        item->setEditable(false);
        model->appendRow(item);

        for (const Category &category : categories)
        {
            // Retrieve supplier names from the query and add them to the model
            item = new QStandardItem(category.getName());
            model->appendRow(item);
        }


        // Set the custom model as the combobox model
        ui->edit_type->setModel(model);
        ui->edit_type->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item
    }
    else
    {
        // Clear the existing items in the combobox
        ui->edit_type->clear();

        // Create a set to store unique category names
        QSet<QString> uniqueCategories;


        // Create a standard item model
        QStandardItemModel *model = new QStandardItemModel(this);

        // Add default item ("Choose Supplier") without making it selectable
        QStandardItem *item = new QStandardItem("Choose Category");
        item->setSelectable(false);
        item->setEditable(false);
        model->appendRow(item);

        // Add default item ("Choose Type") without making it selectable
        ui->edit_type->setModel(model);

        // Iterate through categories and add unique category names to the combobox
        for (const Category& category : categories) {
            QString categoryName = category.getName();
            if (!uniqueCategories.contains(categoryName)) {
                uniqueCategories.insert(categoryName);
                ui->edit_type->addItem(categoryName);
            }
        }



        // Set the current text based on the value from the database
        ui->edit_type->setCurrentText(categoryFromDB);
    }

}


void MainWindow::populateEditSoustypeComboBox(const QString& categoryFromDB, const QString& subcategoryFromDB)
{
    // Clear the existing items in the combobox
    ui->edit_soustype->clear();

    // Find the selected category in the categories vector
    auto categoryIt = std::find_if(categories.begin(), categories.end(), [&categoryFromDB](const Category& category) { return category.getName() == categoryFromDB; });

    // If the category is found, populate the subcategories in the combobox
    if (categoryIt != categories.end())
    {
        const QStringList& subcategories = categoryIt->getSubcategories();

        // Add default item ("Choose Subcategory") without making it selectable
        ui->edit_soustype->addItem("Choose Subcategory");

        // Iterate through subcategories and add them to the combobox
        for (const QString& subcategory : subcategories)
        {
            ui->edit_soustype->addItem(subcategory);
        }

        // Set the current text based on the value from the database
        ui->edit_soustype->setCurrentText(subcategoryFromDB);
    }
    else
    {
        // Handle the case when the selected category is not found
        qDebug() << "Selected category not found in the categories vector!";
    }
}


void MainWindow::onEditCategorySelected(int )
{
    QString selectedCategory = ui->edit_type->currentText();

    for (const Category &category : categories)
    {
        if (category.getName() == selectedCategory)
        {
            ui->edit_soustype->clear();

            // Create a standard item model
            QStandardItemModel *model = new QStandardItemModel(this);

            // Add default item ("Choose Sub-Category") without making it selectable
            QStandardItem *item = new QStandardItem("Choose Subcategory");
            item->setSelectable(false);
            item->setEditable(false);
            model->appendRow(item);

            // Retrieve and add all subcategories to the model
            for (const QString &subcategory : category.getSubcategories())
            {
                QStandardItem *item = new QStandardItem(subcategory);
                model->appendRow(item);
            }

            // Set the custom model as the combobox model
            ui->edit_soustype->setModel(model);
            ui->edit_soustype->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item

            break;
        }
    }
}


void MainWindow::setupCategories()
{
    QStringList electronicsSubcategories = {"Smartphones", "Laptops", "Accessories"};
    Category electronicsCategory("Electronics", electronicsSubcategories);
    categories.append(electronicsCategory);

    QStringList clothingSubcategories = {"T-shirts", "Shoes", "Accessories"};
    Category clothingCategory("Clothing", clothingSubcategories);
    categories.append(clothingCategory);

    QStringList beautySubcategories = {"Skincare", "Makeup", "Fragrances"};
    Category beautyCategory("Beauty", beautySubcategories);
    categories.append(beautyCategory);

    QStringList homeSubcategories = {"Furniture", "Appliances", "Decor"};
    Category homeCategory("Home", homeSubcategories);
    categories.append(homeCategory);

    // Add more categories as needed
}


void MainWindow::populateMainCategoryComboBox()
{
    ui->product_type->clear(); // Clear existing items in the combobox

    // Create a standard item model
    QStandardItemModel *model = new QStandardItemModel(this);

    // Add default item ("Choose Supplier") without making it selectable
    QStandardItem *item = new QStandardItem("Choose Category");
    item->setSelectable(false);
    item->setEditable(false);
    model->appendRow(item);

    for (const Category &category : categories)
    {
        // Retrieve supplier names from the query and add them to the model
        item = new QStandardItem(category.getName());
        model->appendRow(item);
    }


    // Set the custom model as the combobox model
    ui->product_type->setModel(model);
    ui->product_type->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item

}


void MainWindow::onMainCategorySelected(int )
{
    QString selectedCategory = ui->product_type->currentText();

    for (const Category &category : categories)
    {
        if (category.getName() == selectedCategory)
        {
            ui->product_soustype->clear();

            // Create a standard item model
            QStandardItemModel *model = new QStandardItemModel(this);

            // Add default item ("Choose Sub-Category") without making it selectable
            QStandardItem *item = new QStandardItem("Choose Subcategory");
            item->setSelectable(false);
            item->setEditable(false);
            model->appendRow(item);

            // Retrieve and add all subcategories to the model
            for (const QString &subcategory : category.getSubcategories())
            {
                QStandardItem *item = new QStandardItem(subcategory);
                model->appendRow(item);
            }

            // Set the custom model as the combobox model
            ui->product_soustype->setModel(model);
            ui->product_soustype->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item

            break;
        }
    }
}


void MainWindow::populateDonutChart()
{
    // Assuming you have an active database connection named "db"
    QSqlQuery query("SELECT type, COUNT(*) FROM products GROUP BY type");

    QMap <QString, int> categoryCounts;
    int totalProducts = 0;

    // Retrieve data from the database and calculate total products and count per category
    while (query.next())
    {
        QString categoryName = query.value(0).toString();
        int categoryCount = query.value(1).toInt();
        categoryCounts.insert(categoryName, categoryCount);
        totalProducts += categoryCount;
    }

    // Create a QPieSeries for the donut chart
    QPieSeries *series = new QPieSeries();

    // Iterate through the category counts and add slices to the series
    for (const QString &category : categoryCounts.keys())
    {
        int categoryCount = categoryCounts.value(category);

        // Calculate percentage
        double percentage = (static_cast<double>(categoryCount) / totalProducts) * 100;

        // Create a pie slice with the category name and percentage
        QPieSlice *slice = new QPieSlice(category, percentage);

        // Add the slice to the series
        series->append(slice);
    }

    // Create a QChart and set the series
    QChart *chart = new QChart();
    chart->addSeries(series);

    // Set the chart type to Donut
    chart->setTheme(QChart::ChartThemeDark);
    chart->setAnimationOptions(QChart::AllAnimations);
    chart->setTitle("Product Category Distribution");

    // Create a QChartView and set the chart
    donutChartView = new QChartView(chart);

    // Set the chart as the layout of the "donut_stats" QFrame
    ui->product_donut_stats->setLayout(new QHBoxLayout());
    ui->product_donut_stats->layout()->addWidget(donutChartView);
}


void MainWindow::on_tableWidget_products_cellDoubleClicked(int , int )
{
    // Set edit_code to read-only when any cell in any column is double-clicked
    ui->edit_code->setReadOnly(true);
}


void MainWindow::populateSupplierComboBox()
{
    db -> product_insert_supplier();
    db -> product_insert_edit_supplier();
}


void MainWindow::on_product_search_textChanged(const QString &searchTerm)
{
    // Call the searchProducts function with the updated search term
    searchProducts(searchTerm);
}


void MainWindow::searchProducts(const QString &searchTerm)
{
    // Validate input to prevent SQL injection (use QSqlQuery::bindValue)
    QSqlQuery query;
    query.prepare("SELECT * FROM products WHERE NAME LIKE :searchTerm OR "
                  "SUPPLIER LIKE :searchTerm OR TYPE LIKE :searchTerm OR "
                  "SOUSTYPE LIKE :searchTerm OR DESCRIPTION LIKE :searchTerm");
    query.bindValue(":searchTerm", "%" + searchTerm + "%");

    if (query.exec())
    {
        // Clear existing items in the table view
        ui->tableWidget_products->clearContents();
        ui->tableWidget_products->setRowCount(0);

        // Populate the table view with the filtered results
        int row = 0;
        while (query.next())
        {
            // Retrieve data from the query
            QString code = query.value(0).toString();
            QString supplier = query.value(1).toString();
            QString category = query.value(2).toString();
            QString subcategory = query.value(3).toString();
            QString name = query.value(4).toString();
            QString price = query.value(5).toString();
            QString description = query.value(6).toString();
            QString quantite = query.value(7).toString();

            // Insert data into the table view
            ui->tableWidget_products->insertRow(row);
            ui->tableWidget_products->setItem(row, 0, new QTableWidgetItem(code));
            ui->tableWidget_products->setItem(row, 1, new QTableWidgetItem(supplier));
            ui->tableWidget_products->setItem(row, 2, new QTableWidgetItem(category));
            ui->tableWidget_products->setItem(row, 3, new QTableWidgetItem(subcategory));
            ui->tableWidget_products->setItem(row, 4, new QTableWidgetItem(name));
            ui->tableWidget_products->setItem(row, 5, new QTableWidgetItem(price));
            ui->tableWidget_products->setItem(row, 6, new QTableWidgetItem(description));
            ui->tableWidget_products->setItem(row, 7, new QTableWidgetItem(quantite));

            ++row;
        }
    }
    else
    {
        qDebug() << "Failed to execute query:" << query.lastError().text();
    }
}


void MainWindow::generateDonutChartPDF()
{

    // Get the user's Downloads directory
    QString downloadsPath = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);

        // Create the full path for the PDF file in the Downloads folder
    QString pdfFilePath = downloadsPath + "/stats.pdf";

    // Create a PDF document
    QPdfWriter pdfWriter(pdfFilePath);
    QPainter painter(&pdfWriter);
    painter.setRenderHint(QPainter::Antialiasing);

    // Render the donut chart onto the PDF
    donutChartView->render(&painter);
    painter.end();

    // Notify the user or open the PDF file for viewing
    QMessageBox::information(this, "PDF Generated", "PDF file has been created on your download folder: stats.pdf");

}


void MainWindow::on_product_stats_pdf_clicked()
{
    generateDonutChartPDF();
}


void MainWindow::on_product_sort_btn_clicked()
{
    QString columnName;

    // Check which radio button is selected for sorting
    if (ui->radioButton_sortName->isChecked())
        columnName = "NAME";
    else if (ui->radioButton_sortSupplier->isChecked())
        columnName = "SUPPLIER";
    else if (ui->radioButton_sortType->isChecked())
        columnName = "TYPE";
    else if (ui->radioButton_sortSousType->isChecked())
        columnName = "SOUSTYPE";
    else if (ui->radioButton_sortPriceHighLow->isChecked())
        columnName = "PRICE DESC";  // Sort by price from high to low
    else if (ui->radioButton_sortPriceLowHigh->isChecked())
        columnName = "PRICE";  // Sort by price from low to high
    else if (ui->radioButton_sortQuantityHighLow->isChecked())
        columnName = "QUANTITE DESC";  // Sort by quantity from high to low
    else if (ui->radioButton_sortQuantityLowHigh->isChecked())
        columnName = "QUANTITE";  // Sort by quantity from low to high

    QSqlQuery query;
    query.prepare("SELECT * FROM PRODUCTS ORDER BY " + columnName);

    if (query.exec())
    {
        // Clear existing items in the table widget
        ui->tableWidget_products->clearContents();
        ui->tableWidget_products->setRowCount(0);

        int row = 0;

        while (query.next())
        {
            // Assuming the columns are ordered as CODE, SUPPLIER, TYPE, SOUSTYPE, NAME, PRICE, DESCRIPTION, QUANTITE
            // Update the table widget with the sorted results            
            ui->tableWidget_products->insertRow(row);
            for (int col = 0; col < 8; ++col)
            {
                QTableWidgetItem* item = new QTableWidgetItem(query.value(col).toString());
                ui->tableWidget_products->setItem(row, col, item);
            }
            ++row;
        }

    }
    else
    {
        qDebug() << "Failed to execute query:" << query.lastError().text();
    }
}


void MainWindow::on_product_qrcode_clicked()
{
    QString productCode = generateRandomProductCode();

    // Set the generated QR code data to the lineEdit_code
    ui->product_code->setText(productCode);

    // Generate QR code image using QZXing
    QZXing qrCodeGenerator;
    QString qrCodeData = "Product Code: " + productCode;

    // Get the message text from the QMessageBox
    QString messageText = "Product Code: " + productCode; // Replace this with the actual message

    // Send the message to Arduino


    QImage qrCodeImage = qrCodeGenerator.encodeData(qrCodeData).scaled(175, 175); // Scale the QR code image

    // Display the generated QR code image in qrCodeImageLabel
    ui->qrCodeImageLabel->setPixmap(QPixmap::fromImage(qrCodeImage));
}


QString MainWindow::generateRandomProductCode()
{
    QString productCode;

    // Seed the random number generator with current time
    std::srand(std::time(0));

    // Generate random digits for the product code
    for (int i = 0; i < 12; ++i)
    {
        int randomDigit = std::rand() % 10; // Generate random digit (0-9)
        productCode.append(QString::number(randomDigit));

        if ((i + 1) % 4 == 0 && i < 11)
        {
            // Add dash "-" after every 4 digits except for the last group
            productCode.append("-");
        }
    }

    return productCode;
}


//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################


void MainWindow::on_client_submit_clicked()
{

    QString nom = ui->client_nom->text();
    QString prenom = ui->client_prenom->text();
    QString num = ui->client_phone->text();
    QString email = ui->client_email->text();
    QString cin = ui->client_cin->text();
    QString region = ui->client_region->currentText();
    QString ville = ui->client_ville->currentText();

    if (db->client_verifyClientData( cin, nom, prenom, email, num, region, ville))
    {
        if (db->client_insertClientData(cin, nom, prenom, email, num, region, ville))
        {
            QMessageBox::warning(nullptr, "Insertion réussie", "Les données du client ont été insérées avec succès.");

            // Réinitialisez les champs de formulaire
            ui->client_nom->clear();
            ui->client_prenom->clear();
            ui->client_phone->clear();
            ui->client_email->clear();
            ui->client_cin->clear();
            ui->client_region->clear();
            ui->client_ville->clear();

            client_setupAdresse();
            client_populateMainAdresseComboBox();

            client_logClientChange(cin, "Ajout");

            // Rafraîchissez le tableau après l'insertion
            client_addDataToTableView(db->retrieveAllDataAsList("CLIENT"));

        }
        else
        {
            QMessageBox::warning(nullptr, "Erreur d'insertion", "Les données du client n'ont pas pu être insérées.");

        }

    }


}


void MainWindow::client_setupAdresse()
{
    QStringList Ariana_ville = {"Kalaat Andalous", "Raoued", "La Soukra", "Sidi Thabet", "Mnihla", "Ariana Ville", "Cite Ettadhamen"};
    adresse Ariana_region("Ariana", Ariana_ville);
    adresses.append(Ariana_region);

    QStringList Beja_ville = {"Nefza", "Amdoun", "Beja Nord", "Beja Sud", "Thibar", "Teboursouk", "Testour", "Mjaz el bab", "Goubellat"};
    adresse Beja_region("Beja", Beja_ville);
    adresses.append(Beja_region);

    QStringList BenArous_ville = {""};
    adresse BenArous_region("Ben Arous", BenArous_ville);
    adresses.append(BenArous_region);

    QStringList Bizerte_ville = {"Bizerte Nord", "Bizerte Sud", "Sejnane", "Ghazala", "Joumine", "Mateur", "Utique", "Manzel Bourguiba", "Tinja", "Manzel jemil", "Ras el jebel", "Ghar el melh", "El alia"};
    adresse Bizerte_region("Bizerte", Bizerte_ville);
    adresses.append(Bizerte_region);

    QStringList gabes_ville = {"Menzel el habib", "El metouia", "El hamma", "Gabes ouest", "Ghannouche", "Gabes ville", "Gabes sud", "Nouvelle matmata", "Matmata", "Mareth"};
    adresse gabes_region("Gabes", gabes_ville);
    adresses.append(gabes_region);

    QStringList homeSubcategories = {"Redayef", "Om el araies", "Metlaoui", "Mdhilla", "El ksar", "Gafsa sud", "Sidi aiech", "Gafsa nord", "Le sned", "El guetar", "Belkhir"};
    adresse homeCategory("Gafsa", homeSubcategories);
    adresses.append(homeCategory);

    QStringList jendouba_ville = {"Tabarka", "Ain draham", "Balta Bouawene", "Fernana", "Bousalem", "Jendouba nord", "Jendouba", "Oued meliz", "Ghardimaou"};
    adresse jendouba_region("Jendouba", jendouba_ville);
    adresses.append(jendouba_region);

    QStringList kairaouan_ville = {"Sbikha", "Oueslatia", "Ain Jeloula", "Kairaouan nord", "Kairaouan sud", "Chebika", "Haffouz", "Elalaa", "Hajeb Ayoun", "Menzel El Mhiri", "Bouhajla", "Nasrallah", "Chrarda"};
    adresse kairaouan_region("Kairouan", kairaouan_ville);
    adresses.append(kairaouan_region);

    QStringList kasserine_ville = {"Kasserine nord", "Kasserine sud", "Ezzouhour", "Mejel bel abbes", "Feriana", "Hassi ferid", "Sbeitla", "Foussana", "Hidra", "Thala", "El ayoun", "Sbiba", "Jedliane"};
    adresse kasserine_region("Kasserine", kasserine_ville);
    adresses.append(kasserine_region);

    QStringList kebili_ville = {"Souk el ahed", "Kebili nord", "Kebili sud", "Douz nord", "Douz sud", "Faouar"};
    adresse kebili_region("Kebili", kebili_ville);
    adresses.append(kebili_region);

    QStringList kef_ville = {"Kef ouest", "Kef est", "Nabeur", "Sakiet sidi youssef", "Es-sers", "Dahmani", "Tajerouine", "Ksour", "Jerissa", "Kalaat khasbet", "Kalaat senane"};
    adresse kef_region("Kef", kef_ville);
    adresses.append(kef_region);

    QStringList mahdia_ville = {"Ouled chamekh", "Hbira", "Essouassi", "Chorbane", "Boumerdes", "El jem", "Mahdia", "Ksour essaf", "Sidi alouane", "Chebba", "Melloulech"};
    adresse mahdia_region("Mahdia", mahdia_ville);
    adresses.append(mahdia_region);

    QStringList manouba_ville = {"Manouba", "Douar hicher", "Oued ellil", "El mornaguia", "Borj el amri", "Djedaida", "El battan", "Tebourba"};
    adresse manouba_region("Manouba", manouba_ville);
    adresses.append(manouba_region);

    QStringList mednine_ville = {"Mednine nord", "Mednine sud", "Sidi makhlouf", "Zarzis", "Beni khadech", "Ben guerdane", "Jerba ajim", "Jerba houmt souk", "Jerba midoun"};
    adresse mednine_region("Medenine", mednine_ville);
    adresses.append(mednine_region);

    QStringList monastir_ville = {"Monastir", "Sahline", "Ouerdanine", "Bembla", "Ksibet el mediouni", "Ksar hellal", "Sayada lamta bouhjar", "Teboulba", "Bekalta", "Moknine", "Beni hassen", "Zeramdine", "Jammel"};
    adresse monastir_region("Monastir", monastir_ville);
    adresses.append(monastir_region);

    QStringList nabeul_ville = {"Haouaria", "Hammam laghzaz", "Kelibia", "Menzel Temime", "Takelsa", "El mida", "Korba", "Menzel Bouzelfa", "Beni khalled", "Beni khiar", "Dar chaabane", "Soliman", "Bou argoub", "Nabeul", "Hammamet", "Grombalia"};
    adresse nabeul_region("Nabeul", nabeul_ville);
    adresses.append(nabeul_region);

    QStringList sfax_ville = {"Sfax Ville", "Sfax ouest", "Sfax sud", "Sakiet eddaier", "Sakiet ezzit", "Kerkennah", "El amra", "Jebeniana", "El hencha", "Menzel chaker", "Agareb", "Mahres", "Bir ali ben khelifa", "Ghraiba", "Skhira"};
    adresse sfax_region("Sfax", sfax_ville);
    adresses.append(sfax_region);

    QStringList sidiBouzid_ville = {"Sidi bouzid est", "Sidi bouzid ouest", "Jelma", "Cebelat ouled askar", "Ouled haffouz", "Regueb", "Soouk jedid", "Bir el haffey", "Ben oun", "Menzel bouzaiane", "Meknassy", "Mezzouna"};
    adresse sidiBouzid_region("Sidi Bouzid", sidiBouzid_ville);
    adresses.append(sidiBouzid_region);

    QStringList siliana_ville = {"El krib", "El-aroussa", "Gaafour", "Bou arada", "Bou rouis", "Siliana nord", "Siliana sud", "Bargou", "Makthar", "Kesra", "Rouhia"};
    adresse siliana_region("Siliana", siliana_ville);
    adresses.append(siliana_region);

    QStringList sousse_ville = {"Bouficha", "Ennfidha", "Hergla", "Kondar", "Sidi bou ali", "Akouda", "Hammam Sousse", "Sousse ville", "Sousse jawhara", "Sidi abdelhamid", "Zaouia ksiba et thraya", "Kalaa kebira", "Kalaa sghira", "Sidi el heni", "Msaken"};
    adresse sousse_region("Sousse", sousse_ville);
    adresses.append(sousse_region);

    QStringList tataouine_ville = {"Tataouine nord", "Tataouine sud", "Bir lahmar", "Ghomrassen", "Sammar", "Dhehiba", "Remada"};
    adresse tataouine_region("Tataouine", tataouine_ville);
    adresses.append(tataouine_region);

    QStringList tozeur_ville = {"Tozeur", "Tamaghza", "Dagach", "Nefta", "Hazoua"};
    adresse tozeur_region("Tozeur", tozeur_ville);
    adresses.append(tozeur_region);

    QStringList tunis_ville = {"La marsa", "Carthage", "El bouhaira", "La goulette", "Lac de Tunis", "Cite el khadra", "El menzah", "El omrane", "Bab bhar", "Bab souika", "Medina", "Sidi el bechir", "Kabaria", "El ouardia", "El omrane superieur", "Cite ettahrir", "Le bardo", "Ezzouhour", "Sijoumi", "Sidi hassine", "El hararia"};
    adresse tunis_region("Tunis", tunis_ville);
    adresses.append(tunis_region);

    QStringList zaghouane_ville = {"Zaghouan", "Bir M'Chergua", "Ez-zeriba", "Saouaf", "En-nadhour", "El fahs"};
    adresse zaghouane_region("Zaghouan", zaghouane_ville);
    adresses.append(zaghouane_region);

    // Add more region-ville as needed
}


void MainWindow::client_populateMainAdresseComboBox()
{
    ui->client_region->clear(); // Clear existing items in the combobox

    // Create a standard item model
    QStandardItemModel *model = new QStandardItemModel(this);

    // Add default item ("Choose Region") without making it selectable
    QStandardItem *item = new QStandardItem("Choisir Region");
    item->setSelectable(false);
    item->setEditable(false);
    model->appendRow(item);

    for (const adresse &adress : adresses)
    {
        // Retrieve supplier names from the query and add them to the model
        item = new QStandardItem(adress.getRegion());
        model->appendRow(item);
    }


    // Set the custom model as the combobox model
    ui->client_region->setModel(model);
    ui->client_region->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item

}


void MainWindow::client_onMainAdresseSelected(int )
{
    QString selectedCategory = ui->client_region->currentText();

    for (const adresse &adress : adresses)
    {
        if (adress.getRegion() == selectedCategory)
        {
            ui->client_ville->clear();

            // Create a standard item model
            QStandardItemModel *model = new QStandardItemModel(this);

            // Add default item ("Choose Sub-Category") without making it selectable
            QStandardItem *item = new QStandardItem("Choisir Ville");
            item->setSelectable(false);
            item->setEditable(false);
            model->appendRow(item);

            // Retrieve and add all subcategories to the model
            for (const QString &ville : adress.getVille())
            {
                QStandardItem *item = new QStandardItem(ville);
                model->appendRow(item);
            }

            // Set the custom model as the combobox model
            ui->client_ville->setModel(model);
            ui->client_ville->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item

            break;
        }
    }
}


void MainWindow::client_addDataToTableView(const QList<QMap<QString, QString>>& dataList)
{
    QStandardItemModel* model = new QStandardItemModel(this);

    // Define the column order and headers
    QStringList columnOrder = {"cin", "nom", "prenom", "email", "numero", "region", "ville"};
    QStringList headers = {"CIN", "Name", "Family Name", "E-mail", "Phone Number", "Region", "Ville"};

    model->setHorizontalHeaderLabels(headers);

    for (const auto& rowData : dataList) {
        QList<QStandardItem*> rowItems;

        for (const QString& columnName : columnOrder) {
            QString value = rowData.value(columnName);

            QStandardItem* item = new QStandardItem(value);
            rowItems.append(item);
        }

        model->appendRow(rowItems);
    }

    ui->clientTab->setModel(model);

}


void MainWindow::on_client_delete_clicked()
{
    QString cinToDelete = ui->edit_cin_client->text();

    db->client_delete_p();

    client_logClientChange(cinToDelete, "Supprimer");

    client_addDataToTableView(db->retrieveAllDataAsList("CLIENT"));

    // Clear the QLineEdit fields before setting new values
    ui->edit_cin_client->clear();
    ui->edit_nom_client->clear();
    ui->edit_prenom_client->clear();
    ui->edit_email_client->clear();
    ui->edit_numero_client->clear();
    ui->edit_region_client->clear();
    ui->edit_ville_client->clear();
}


void MainWindow::on_client_update_clicked()
{
    if(db->client_updateClientData( ui->edit_cin_client->text(), ui->edit_nom_client->text(), ui->edit_prenom_client->text(), ui->edit_email_client->text(), ui->edit_numero_client->text(), ui->edit_region_client->currentText(), ui->edit_ville_client->currentText()) )
    {
        QString cinEdited = ui->edit_cin_client->text();

        client_logClientChange(cinEdited, "Modifier");


        QMessageBox::warning(nullptr, "modification réussie", "Les données du client a été modifiées avec succès.");

        client_addDataToTableView(db->retrieveAllDataAsList("CLIENT"));

        // Clear the QLineEdit fields before setting new values
        ui->edit_cin_client->clear();
        ui->edit_nom_client->clear();
        ui->edit_prenom_client->clear();
        ui->edit_email_client->clear();
        ui->edit_numero_client->clear();
    }

}


void MainWindow::on_client_reset_clicked()
{
    ui->client_nom->clear();
    ui->client_prenom->clear();
    ui->client_phone->clear();
    ui->client_email->clear();
    ui->client_cin->clear();
    ui->client_region->clear();
    ui->client_ville->clear();
}


void MainWindow::on_client_reset_2_clicked()
{
    //reset modification data
    ui->edit_cin_client->clear();
    ui->edit_nom_client->clear();
    ui->edit_prenom_client->clear();
    ui->edit_email_client->clear();
    ui->edit_numero_client->clear();
}


void MainWindow::client_insert_modify(const QString &cin, const QString &nom, const QString &prenom, const QString &email, const QString &phone, const QString &region, const QString &ville)
{
    QSqlQuery query;

    query.prepare("SELECT * FROM client WHERE cin = :cin AND nom = :nom AND prenom = :prenom AND email = :email AND numero = :phone AND region = :region AND ville = :ville");
    query.bindValue(":cin", cin);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":email", email);
    query.bindValue(":phone", phone);
    query.bindValue(":region", region);
    query.bindValue(":ville", ville);


    if (query.exec())
    {
        if (query.next())
        {
            // Clear the QLineEdit fields before setting new values
            ui->edit_cin_client->clear();
            ui->edit_nom_client->clear();
            ui->edit_prenom_client->clear();
            ui->edit_email_client->clear();
            ui->edit_numero_client->clear();
            ui->edit_region_client->clear();
            ui->edit_ville_client->clear();

            ui->edit_cin_client->setText(query.value(0).toString());
            ui->edit_nom_client->setText(query.value(1).toString());
            ui->edit_prenom_client->setText(query.value(2).toString());
            ui->edit_email_client->setText(query.value(3).toString());
            ui->edit_numero_client->setText(query.value(4).toString());
            QString region = query.value(5).toString();
            QString ville = query.value(6).toString();

            client_populateEditRegionComboBox(region);
            client_populateEditVilleComboBox(region, ville);
        }
    }
    else
    {
        qDebug() << "Failed to execute query:" << query.lastError().text();
    }
}


void MainWindow::client_populateEditRegionComboBox(const QString& regionFromDB)
{
    if(regionFromDB == "DEFAULT")
    {
        ui->edit_region_client->clear(); // Clear existing items in the combobox

        // Create a standard item model
        QStandardItemModel *model = new QStandardItemModel(this);

        // Add default item ("Choose Supplier") without making it selectable
        QStandardItem *item = new QStandardItem("Choisir Region");
        item->setSelectable(false);
        item->setEditable(false);
        model->appendRow(item);

        for (const adresse &adress : adresses)
        {
            // Retrieve supplier names from the query and add them to the model
            item = new QStandardItem(adress.getRegion());
            model->appendRow(item);
        }


        // Set the custom model as the combobox model
        ui->edit_region_client->setModel(model);
        ui->edit_region_client->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item
    }
    else
    {
        // Clear the existing items in the combobox
        ui->edit_region_client->clear();

        // Create a set to store unique category names
        QSet <QString> uniqueregion;

        // Add default item ("Choose Type") without making it selectable
        ui->edit_region_client->addItem("Choisir Region");


        // Iterate through categories and add unique category names to the combobox
        for (const adresse& adress : adresses)
        {
            QString AdresseRegion = adress.getRegion();
            if (!uniqueregion.contains(AdresseRegion))
            {
                uniqueregion.insert(AdresseRegion);
                ui->edit_region_client->addItem(AdresseRegion);
            }
        }

        // Set the current text based on the value from the database
        ui->edit_region_client->setCurrentText(regionFromDB);
    }
}


void MainWindow::client_populateEditVilleComboBox(const QString& regionFromDB, const QString& villeFromDB)
{
    // Clear the existing items in the combobox
    ui->edit_ville_client->clear();

    // Find the selected category in the categories vector
    auto adresseIt = std::find_if(adresses.begin(), adresses.end(), [&regionFromDB](const adresse& adress)
    {
        return adress.getRegion() == regionFromDB;
    });

    // If the category is found, populate the subcategories in the combobox
    if (adresseIt != adresses.end())
    {
        const QStringList& villes = adresseIt->getVille();

        // Add default item ("Choose Sub-Type") without making it selectable
        ui->edit_ville_client->addItem("Choisir Ville");

        // Iterate through subcategories and add them to the combobox
        for (const QString& city : villes)
        {
            ui->edit_ville_client->addItem(city);
        }

        // Set the current text based on the value from the database
        ui->edit_ville_client->setCurrentText(villeFromDB);
    }
    else
    {
        // Handle the case when the selected category is not found
        qDebug() << "Selected city not found in the region vector!";
    }

}


void MainWindow::client_onModifyAdresseSelected(int )
{
    QString selectedRegion = ui->edit_region_client->currentText();

    for (const adresse &adress : adresses)
    {
        if (adress.getRegion() == selectedRegion)
        {
            ui->edit_ville_client->clear();

            // Create a standard item model
            QStandardItemModel *model = new QStandardItemModel(this);

            // Add default item ("Choisir Ville") without making it selectable
            QStandardItem *item = new QStandardItem("Choisir Ville");
            item->setSelectable(false);
            item->setEditable(false);
            model->appendRow(item);

            // Retrieve and add all villes to the model
            for (const QString &ville : adress.getVille())
            {
                QStandardItem *item = new QStandardItem(ville);
                model->appendRow(item);
            }

            // Set the custom model as the combobox model
            ui->edit_ville_client->setModel(model);
            ui->edit_ville_client->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item

            break;
        }
    }
}


void MainWindow::on_clientTab_activated(const QModelIndex &index)
{
    // Retrieve the values from the selected row in the table
    QString cin = ui->clientTab->model()->data(ui->clientTab->model()->index(index.row(), 0)).toString();
    QString nom = ui->clientTab->model()->data(ui->clientTab->model()->index(index.row(), 1)).toString();
    QString prenom = ui->clientTab->model()->data(ui->clientTab->model()->index(index.row(), 2)).toString();
    QString email = ui->clientTab->model()->data(ui->clientTab->model()->index(index.row(), 3)).toString();
    QString phone = ui->clientTab->model()->data(ui->clientTab->model()->index(index.row(), 4)).toString();
    QString region = ui->clientTab->model()->data(ui->clientTab->model()->index(index.row(), 5)).toString();
    QString ville = ui->clientTab->model()->data(ui->clientTab->model()->index(index.row(), 6)).toString();

    client_insert_modify(cin, nom, prenom, email, phone, region, ville);
}


void MainWindow::on_client_search_textChanged(const QString &searchItem)
{
    QSqlQueryModel *model = new QSqlQueryModel(this);

    // Prepare the SQL query to search for clients based on searchItem
    QSqlQuery query;
    query.prepare("SELECT cin, nom, prenom, email, numero, region, ville FROM client WHERE nom LIKE :search OR prenom LIKE :search OR email LIKE :search  OR region LIKE :search ");
    query.bindValue(":search", "%" + searchItem + "%"); // Use "%" for SQL pattern matching

    // Execute the query and set the model for the table view
    if (query.exec())
    {
        model->setQuery(query);
        ui->clientTab->setModel(model);

        // Optional: Resize the columns to fit the content after filtering
        ui->clientTab->resizeColumnsToContents();
    }
    else
    {
        qDebug() << "Failed to execute search query:" << query.lastError().text();
    }
}


void MainWindow::client_logClientChange(const QString& cinClient, const QString& action)
{
    QSqlQuery query;
    query.prepare("INSERT INTO suivi (cin_client, action, date_time) VALUES (:cinClient, :action, TO_DATE(:datetime, 'YYYY-MM-DD HH24:MI:SS'))");
    query.bindValue(":cinClient", cinClient);
    query.bindValue(":action", action);
    query.bindValue(":datetime", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));

    if (!query.exec()) {
        qDebug() << "Error logging client change:" << query.lastError().text();
    }
}


void MainWindow::client_generateSuiviPDF()
{
    // Create a QTextDocument
    QTextDocument doc;

    // Set the document title
    doc.setHtml("<h1 style='text-align:center;'>Modification pour la gestion des clients :</h1>");

    // Create an HTML-like string for the table
    QString tableHtml = "<table border='1' cellspacing='0' cellpadding='10' style='width:100%; margin:auto; border-collapse:collapse;  align: center; '>";
    tableHtml += "<tr><th style='border:1px solid #ddd; padding:20px; background-color:#f2f2f2;'>CIN Client</th><th style='border:1px solid #ddd; padding:20px; background-color:#f2f2f2;'>Action</th><th style='border:1px solid #ddd; padding:20px; background-color:#f2f2f2;'>Date Time</th></tr>";

    // Fetch suivi data and populate the table
    QSqlQuery query("SELECT * FROM suivi");
    while (query.next()) {
        tableHtml += "<tr>";
        tableHtml += "<td style='border:1px solid #ddd; padding:20px;'>" + query.value(0).toString() + "</td>";
        tableHtml += "<td style='border:1px solid #ddd; padding:20px;'>" + query.value(1).toString() + "</td>";
        tableHtml += "<td style='border:1px solid #ddd; padding:20px;'>" + query.value(2).toString() + "</td>";
        tableHtml += "</tr>";
    }

    tableHtml += "</table>";

    // Insert the table HTML into the document
    QTextCursor cursor(&doc);
    cursor.movePosition(QTextCursor::End);
    cursor.insertHtml(tableHtml);

    // Get the user's download directory path
    QString downloadPath = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);

    // Prompt the user for the save location
    QString filePath = QFileDialog::getSaveFileName(this, "Save PDF", QDir(downloadPath).filePath("suivi_client.pdf"), "PDF Files (*.pdf)");

    // Check if the user canceled the save operation
    if (filePath.isEmpty()) {
        return;
    }

    // Create a QPrinter
    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);

    // Print the document to the PDF file
    doc.print(&printer);
}


void MainWindow::client_populateDonutChart()
{
    // Assuming you have an active database connection named "db"
    QSqlQuery query("SELECT region, COUNT(*) FROM client GROUP BY region");

    QMap <QString, int> regionCounts;
    int totalClients = 0;

    // Retrieve data from the database and calculate total clients and count per region
    while (query.next())
    {
        QString regionName = query.value(0).toString();
        int regionCount = query.value(1).toInt();
        regionCounts.insert(regionName, regionCount);
        totalClients += regionCount;
    }

    // Create a QPieSeries for the donut chart
    QPieSeries *series = new QPieSeries();

    // Iterate through the region counts and add slices to the series
    for (const QString &region : regionCounts.keys())
    {
        int regionCount = regionCounts.value(region);

        // Calculate percentage
        double percentage = (static_cast<double>(regionCount) / totalClients) * 100;

        // Create a pie slice with the region name and percentage
        QPieSlice *slice = new QPieSlice(region, percentage);
        // Set custom label with the region name and percentage
        slice->setLabel(QString("%1: %2%").arg(region).arg(percentage, 0, 'f', 2));
        // Set the label visible on the slice
        slice->setLabelVisible(true);
        // Add the slice to the series
        series->append(slice);
    }

    // Create a QChart and set the series
    QChart *chart = new QChart();
    chart->addSeries(series);

    // Set the chart type to Donut
    chart->setTheme(QChart::ChartThemeLight);  // or ChartThemeBlueCerulean
    chart->setAnimationOptions(QChart::AllAnimations);
    chart->setTitle("Percentage Region");

    // Set the chart as the layout of the "donut_stats" QFrame
    // Create a QChartView and set the chart
    donutChartView = new QChartView(chart);

    // Set the chart as the layout of the "donut_stats" QFrame
    ui->client_donut_stats->setLayout(new QHBoxLayout());
    ui->client_donut_stats->layout()->addWidget(donutChartView);

}


void MainWindow::client_populateCINComboBox()
{
    QSqlQuery query("SELECT DISTINCT client FROM sousfact");

    // Clear existing items in the comboBox_client
    ui->comboBox_cin_client->clear();

    // Add default item ("Choose Client") without making it selectable
    ui->comboBox_cin_client->addItem("Choisir Client");
    ui->comboBox_cin_client->setItemData(0, QVariant(), Qt::ItemDataRole::UserRole - 1); // Make it read-only
    ui->comboBox_cin_client->setItemData(0, QVariant(Qt::ItemIsEnabled), Qt::UserRole); // Make it not selectable

    // Iterate through client CIN and add them to the comboBox_client
    while (query.next())
    {
        QString cinClient = query.value(0).toString();
        ui->comboBox_cin_client->addItem(cinClient);
    }
}


void MainWindow::client_populateProductComboBox()
{
    QSqlQuery query("SELECT code FROM products");

    // Clear existing items in the comboBox_product
    ui->client_produit->clear();

    // Add default item ("Choose Product") without making it selectable
    ui->client_produit->addItem("Choose Product");
    ui->client_produit->setItemData(0, QVariant(), Qt::UserRole - 1); // Make it read-only and not selectable

    // Iterate through product names and add them to the comboBox_product
    while (query.next())
    {
        QString productName = query.value(0).toString();
        ui->client_produit->addItem(productName);
    }
}


void MainWindow::client_populateClientComboBox()
{
    QSqlQuery query("SELECT CIN FROM client");

    // Clear existing items in the comboBox_client
    ui->comboBox_client_cin->clear();

    // Add default item ("Choose Client") without making it selectable
    ui->comboBox_client_cin->addItem("Choose Client");
    ui->comboBox_client_cin->setItemData(0, QVariant(), Qt::ItemDataRole::UserRole - 1); // Make it read-only
    ui->comboBox_client_cin->setItemData(0, QVariant(Qt::ItemIsEnabled), Qt::UserRole); // Make it not selectable

    // Iterate through client CIN and add them to the comboBox_client
    while (query.next())
    {
        QString cinClient = query.value(0).toString();
        ui->comboBox_client_cin->addItem(cinClient);
    }
}


void MainWindow::client_populateDateComboBox(const QString& clientCIN)
{
    // Clear existing items in the comboBox_date
    ui->client_order_date->clear();

    // Add default item ("Choose Date") without making it selectable
    ui->client_order_date->addItem("Choose Date");
    ui->client_order_date->setItemData(0, QVariant(), Qt::UserRole - 1); // Make it read-only and not selectable

    // Query to get unique date values for the selected client
    QSqlQuery query;
    query.prepare("SELECT DISTINCT date_achat FROM sousfact WHERE client = :client");
    query.bindValue(":client", clientCIN);

    if (query.exec())
    {
        // Iterate through dates and add them to the comboBox_date
        while (query.next())
        {
            QString dateAchat = query.value(0).toDate().toString("yyyy-MM-dd");
            ui->client_order_date->addItem(dateAchat);
        }
    }
    else {
        qDebug() << "Error populating date comboBox:" << query.lastError().text();
    }
}


void MainWindow::on_comboBox_cin_client_currentIndexChanged(int index)
{
    if (index > 0)
    {
        // Get the selected client CIN
        QString clientCIN = ui->comboBox_cin_client->currentText();

        // Populate the comboBox_date based on the selected client
        client_populateDateComboBox(clientCIN);
    }
}


QString MainWindow::client_generateRandomFactureID()
{
    // Define the length of the random ID
    const int idLength = 8;

    // Set of characters to use in the random ID
    const QString characters = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    // Initialize a random seed
    qsrand(static_cast<uint>(QDateTime::currentMSecsSinceEpoch()));

    QString randomID;
    do {
        // Generate a random ID
        for (int i = 0; i < idLength; ++i) {
            int index = qrand() % characters.length();
            randomID.append(characters.at(index));
        }

        // Check if the ID already exists in the facture table
        if (!client_isFactureIDExists(randomID)) {
            break; // Exit the loop if the ID is unique
        }

        // Regenerate a new ID if it already exists
        randomID.clear();
    } while (true);

    return randomID;
}


bool MainWindow::client_isFactureIDExists(const QString& factureID)
{
    // Check if the given facture ID exists in the facture table
    QSqlQuery query;
    query.prepare("SELECT id_facture FROM facture WHERE id_facture = :factureID");
    query.bindValue(":factureID", factureID);

    if (query.exec() && query.next())
    {
        return true; // ID exists
    }

    return false; // ID does not exist
}


bool MainWindow::client_livraison_gratuit(int nb_livraison) {
    if (nb_livraison >= 0 && nb_livraison % 10 == 0) {
        // Check if nb_livraison is a multiple of 10
        return true;
    } else {
        return false;
    }
}


void MainWindow::client_ajout_facture(QString clientCIN, QString orderDate, double total_price)
{
    QSqlQuery query0;
    query0.prepare("SELECT produit FROM sousfact WHERE client = :client AND date_achat = TO_DATE(:orderDate, 'YYYY-MM-DD')");
    query0.bindValue(":client", clientCIN);
    query0.bindValue(":orderDate", orderDate);

    QString idFact = client_generateRandomFactureID();

    // Query to get client details
    QSqlQuery query1;
    query1.prepare("SELECT nom FROM client WHERE cin = :cin");
    query1.bindValue(":cin", clientCIN);

    if (query1.exec() && query1.next())
    {
        QString clientName = query1.value("nom").toString();

        if (query0.exec())
        {
            QString fullName;

            while (query0.next())
            {
                QString codeProducts = query0.value("produit").toString();

                // Query to get product details
                QSqlQuery query2;
                query2.prepare("SELECT name FROM products WHERE code = :code");
                query2.bindValue(":code", codeProducts);

                if (query2.exec() && query2.next())
                {
                    QString nameProducts = query2.value("name").toString();
                    fullName = fullName + " " + nameProducts;
                }
                else
                {
                    qDebug() << "Error fetching product details:" << query2.lastError().text();
                }
            }

            // Insert data into the "facture" table
            QSqlQuery query;
            query.prepare("INSERT INTO facture (id_facture, cin_client, order_date, name_client, name_products, total_price) VALUES (:id_facture, :cin_client, TO_DATE(:order_date, 'YYYY-MM-DD'), :name_client, :name_products, :total_price)");
            query.bindValue(":id_facture", idFact);
            query.bindValue(":cin_client", clientCIN);
            query.bindValue(":order_date", orderDate);
            query.bindValue(":name_client", clientName);
            query.bindValue(":name_products", fullName);
            query.bindValue(":total_price", total_price);

            if (!query.exec())
            {
                qDebug() << "Error inserting data into facture table:" << query.lastError().text();
            }
        }
    }
    else
    {
        qDebug() << "Error fetching client details:" << query1.lastError().text();
    }
}


void MainWindow::on_client_facture_clicked()
{

    // Get the selected client CIN and product name from the combo boxes
    QString clientCIN = ui->comboBox_cin_client->currentText();

    // Get the selected client CIN and order date from the combo boxes
    QString orderDate = ui->client_order_date->currentText();

    // Calculate the total price with TVA for the selected client
    double totalPriceWithTVA = client_calculateTotalPriceWithTVA(clientCIN, orderDate);

    // Query to get product details for the selected client and order date
    QSqlQuery query;
    query.prepare("SELECT produit, quantite FROM sousfact WHERE client = :client AND date_achat = TO_DATE(:orderDate, 'YYYY-MM-DD')");
    query.bindValue(":client", clientCIN);
    query.bindValue(":orderDate", orderDate);


    client_ajout_facture(clientCIN, orderDate, totalPriceWithTVA);


    // Check if the query executed successfully and if it has data
    if (query.exec())
    {
        // Query to get client details
        QSqlQuery query1;
        query1.prepare("SELECT NOM, REGION, VILLE, ORDER_NUMBER FROM CLIENT WHERE CIN = :cin");
        query1.bindValue(":cin", clientCIN);


        // Check if the second query executed successfully and if it has data
        if (query1.exec() && query1.next())
        {
            QString clientName = query1.value("NOM").toString();
            QString region = query1.value("REGION").toString();
            QString ville = query1.value("VILLE").toString();
            QString nb_liv = query1.value("ORDER_NUMBER").toString();

            int nb_livraison = nb_liv.toInt();

            // Create HTML content for the billing
            QString htmlContent = R"(
                <html>
                <head>
                    <style>
                        body {
                            font-family: Arial, sans-serif;
                        }


                        #logo {
                                  width: 10px;
                                  height: 10px; /* Set the maximum height of the image */
                                  margin-left: 20px;
                                  margin-top: 20px;
                         }
                         #clientInfo {
                            margin-top: 20px;
                            margin-left: 20px;
                            border: 1px solid black; /* Add border to #clientInfo */
                            padding: 10px; /* Add padding for better spacing */
                         }

                         #billingTable {
                           margin-top: 20px;
                           width : auto;
                           border-collapse: collapse;
                           margin-left: auto; /* Center the table horizontally */
                           margin-right: auto;
                        }

                        #billingTable th,
                        #billingTable td {
                           border: 1px solid #dddddd;
                           padding: 12px;
                           text-align: left;
                       }

                       #billingTable th {
                          background-color: #f2f2f2;
                        }


                #h1{
                        background-color: #f2f2f2;
                    }
                    </style>
                </head>
                <body>

                    <div id="header">

                                  <table>
                                                <tr>
                                                       <td class="logo-container">
                                                           <img id="logo" src=":/icons/fly_box.ico" alt="Logo">
                                                       </td>
                                                       <td class="h1-container">
                                                           <h1>FLY</h1>
                                                          <h1>                 BOX</h1>
                                                       </td>
                                                   </tr>
                                  </table>
                    <center>
                     <h1 id="h1">Facture</h1>
                       </center>
                    </div>


                    <div id="clientInfo">
                        <p><strong>Client CIN:</strong> %1</p>
                        <p><strong>Client Name:</strong> %2</p>
                        <p><strong>Region:</strong> %3</p>
                        <p><strong>Ville:</strong> %4</p>
                    </div>
                    <center>
                    <table id="billingTable">
                        <thead>
                            <tr>
                                <th>Produit</th>
                                <th>Quantité</th>
                                <th>Prix</th>
                                <th>tva</th>
                                <th>Total</th>
                            </tr>
                        </thead>
                        <tbody>

            )";

            htmlContent = htmlContent.arg(clientCIN, clientName, region, ville);

            // Iterate through products and add them to the HTML table
            while (query.next()) {
                QString product = query.value("produit").toString();
                int quantity = query.value("quantite").toInt();
                double unitPrice = client_calculatePriceForProduct(product);
                //double totalPrice = unitPrice * quantity;

                // Append a row to the HTML table for each product
                htmlContent += R"(

                    <tr>
                        <td>%1</td>
                        <td>%2</td>
                        <td>%3 DT</td>
                        <td> </td>
                        <td> </td>
                    </tr>

                )";
                htmlContent = htmlContent.arg(product, QString::number(quantity), QString::number(unitPrice));
            }


            if(client_livraison_gratuit(nb_livraison))
            {
                htmlContent += R"(
                    <tr>
                        <td>%2 </td>
                        <td> </td>
                        <td> </td>
                        <td>0,18%</td>
                        <td>%1 DT</td>
                    </tr>
                )";

                htmlContent = htmlContent.arg(QString::number(totalPriceWithTVA), "Livraison Gratuit");
            }
            else
            {
                htmlContent += R"(
                    <tr>
                        <td> </td>
                        <td> </td>
                        <td> </td>
                        <td>0,18%</td>
                        <td>%1 DT</td>
                    </tr>
                )";

                htmlContent = htmlContent.arg(QString::number(totalPriceWithTVA));
            }



            // Complete the HTML content
            htmlContent += R"(
                        </tbody>

                    </table>
                    </center>
                </body>
                </html>
            )";

            // Set the output file path to the Downloads folder with the filename "facture.pdf"
            QString filePath = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation) + "/facture.pdf";
                // Convert HTML to PDF and save the file
                QTextDocument document;
                document.setHtml(htmlContent);

                QPrinter printer(QPrinter::PrinterResolution);
                printer.setOutputFormat(QPrinter::PdfFormat);
                printer.setOutputFileName(filePath);

                document.print(&printer);

                // Open the PDF file with the default application
                QDesktopServices::openUrl(QUrl::fromLocalFile(filePath));

        } else {
            qDebug() << "Error fetching client details:" << query1.lastError().text();
        }
    } else {
        qDebug() << "Error fetching product details for billing:" << query.lastError().text();
    }


}

void MainWindow::on_ajout_sousfacture_clicked()
{
    // Get the selected values from the UI components
    QString codeSousFacture = ui->lineEdit_codefacture->text();
    QString cinClient = ui->comboBox_client_cin->currentText();
    QString product = ui->client_produit->currentText();

    int quantity = ui->client_produit_quantite->value();

    QDate date = ui->client_date_achat->date();
    QString dateAchat = date.toString("yyyy-MM-dd"); // Convertir la date en QString au format de votre choix

    // Check if the selected values are valid
    if (cinClient.isEmpty() || product.isEmpty() || quantity <= 0 || codeSousFacture.isEmpty() || dateAchat.isEmpty())
    {
        qDebug() << "Invalid input values.";
        return;
    }

    // Insert data into the "sousfact" table
    QSqlQuery query;

    // Assuming you have a price column in your "sousfact" table
    double productPrice = client_calculateProductPrice(product, quantity);

    query.prepare("INSERT INTO sousfact (code, client, produit, quantite, date_achat, prix) VALUES (:code, :client, :produit, :quantite, TO_DATE(:date_achat, 'YYYY-MM-DD'), :prix)");
    query.bindValue(":code", codeSousFacture);
    query.bindValue(":client", cinClient);
    query.bindValue(":produit", product);
    query.bindValue(":quantite", quantity);
    query.bindValue(":date_achat", dateAchat);
    query.bindValue(":prix", productPrice);

    if (query.exec())
    {
        qDebug() << "Sousfacture inserted successfully.";
        // You can add additional logic or signals here as needed.

        ui->lineEdit_codefacture->clear();
        ui->comboBox_client_cin->setItemText(0, "Choisir Client");
        ui->client_produit->setItemText(0, "Choisir Produit");
        ui->client_produit_quantite->setValue(0);
        ui->client_date_achat->setDate(QDate::currentDate());

        client_populateCINComboBox();

        QMessageBox::information(this, "Sous Facture valide", "Sous Facture inserer avec succes");
    }
    else
    {
        qDebug() << "Error inserting sousfacture:" << query.lastError().text();
        QMessageBox::warning(this, "Sous Facture non valide!", "Erreur d'insertion du Sous Facture!");
    }
}



double MainWindow::client_calculateTotalPriceWithTVA(const QString& cinClient, const QString& dateAchat)
{
    QSqlQuery query;

    // Calculate the sum of prices for all products of the specified client
    query.prepare("SELECT SUM(prix) FROM sousfact WHERE client = :cin AND date_achat = TO_DATE(:date_achat, 'YYYY-MM-DD') GROUP BY client");
    query.bindValue(":cin", cinClient);
    query.bindValue(":date_achat", dateAchat);

    if (query.exec() && query.next())
    {
        double totalPriceBeforeTVA = query.value(0).toDouble();
        double TVARate = 0.18; // Assuming TVA is 18%
        qDebug() << "prix avant : " << totalPriceBeforeTVA;

        // Calculate the total price with TVA
        double totalPriceWithTVA = totalPriceBeforeTVA * (1 + TVARate);

        qDebug() << "prix apres : " << totalPriceBeforeTVA;

        return totalPriceWithTVA;
    }
    else
    {
        qDebug() << "Error calculating total price with TVA:" << query.lastError().text();
        return 0.0; // Return 0 in case of an error
    }
}


double MainWindow::client_calculatePriceForProduct(const QString& product)
{
    QSqlQuery query;
    query.prepare("SELECT price FROM products WHERE code = :product");
    query.bindValue(":product", product);

    if (query.exec() && query.next()) {
        return query.value("price").toDouble();
    } else {
        qDebug() << "Error fetching product price:" << query.lastError().text();
        return 0.0;  // Default price if an error occurs
    }
}


double MainWindow::client_calculateProductPrice(const QString& product, int quantity)
{
    QSqlQuery query;

    // Assuming you have a price column in your "product" table
    query.prepare("SELECT price FROM products WHERE code = :code");
    query.bindValue(":code", product);

    if (query.exec() && query.next())
    {
        double unitPrice = query.value(0).toDouble();

        // Calculate the total price for the given quantity
        return unitPrice * quantity;
    }
    else
    {
        qDebug() << "Error calculating product price:" << query.lastError().text();
        return 0.0; // Return 0 in case of an error
    }
}


void MainWindow::on_client_stats_pdf_clicked()
{
    // Get the user's Downloads directory
    QString downloadsPath = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);

    // Create the full path for the PDF file in the Downloads folder
    QString pdfFilePath = downloadsPath + "/donut_chart.pdf";

    // Create a PDF document
    QPdfWriter pdfWriter(pdfFilePath);
    QPainter painter(&pdfWriter);
    painter.setRenderHint(QPainter::Antialiasing);

    // Render the donut chart onto the PDF
    donutChartView->render(&painter);
    painter.end();
    QMessageBox::information(this, "PDF Generated", "PDF file has been created on your download folder: donut_chart.pdf");
}


void MainWindow::on_client_sort_btn_clicked()
{
    QString columnName;

    // Check which radio button is selected for sorting
    if (ui->radioButton_sortClientName->isChecked())
        columnName = "NOM";
    else if (ui->radioButton_sortClientFamilyName->isChecked())
        columnName = "PRENOM";
    else if (ui->radioButton_sortClientRegion->isChecked())
        columnName = "REGION";
    else if (ui->radioButton_sortClientVille->isChecked())
        columnName = "VILLE";


    QSqlQuery query;
    query.prepare("SELECT * FROM CLIENT ORDER BY " + columnName);

    if (query.exec())
    {
        // Assuming ui->clientTab is a QTableView, we need to set the model
        QStandardItemModel *model = new QStandardItemModel();
        model->setColumnCount(7);

        // Set header labels
        QStringList headers = {"cin", "nom", "prenom", "email", "numero", "region", "ville"}; // "CIN", "Name", "Family Name", "Email", "Phone Number", "Region", "Ville"

        QStringList column = {"CIN", "Name", "Family Name", "Email", "Phone Number", "Region", "Ville"};

        model->setHorizontalHeaderLabels(column);

        while (query.next())
        {
            QList<QStandardItem*> items;
            for (int col = 0; col < 7; ++col)
            {
                items.append(new QStandardItem(query.value(col).toString()));
            }
            model->appendRow(items);
        }

        ui->clientTab->setModel(model);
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



void MainWindow::on_supplier_submit_clicked()
{

    QString id = ui->supplier_id->text();
    QString nom = ui->supplier_nom->text();
    QString numero = ui->supplier_numero->text();
    QString email = ui->supplier_email->text();
    QString adress = ui->supplier_adresse->text();
    QString region = ui->supplier_pays->currentText();
    QString ville = ui->supplier_ville->text();
    QString postal = ui->supplier_postal->text();

    if (db->supplier_verifySupplierData( id, nom, numero, email, adress, region, ville, postal))
    {
        if (db->supplier_insertSupplierData(id, nom, numero, email, adress, region, ville, postal))
        {
            QMessageBox::warning(nullptr, "Insertion réussie", "Les données du client ont été insérées avec succès.");

            // Réinitialisez les champs de formulaire
            ui->supplier_id->clear();
            ui->supplier_nom->clear();
            ui->supplier_numero->clear();
            ui->supplier_email->clear();
            ui->supplier_adresse->clear();
            ui->supplier_pays->clear();
            ui->supplier_ville->clear();

            // Rafraîchissez le tableau après l'insertion
            supplier_addDataToTableView(db->retrieveAllDataAsList("FOURNISSEUR"));

            supplier_populateMainPaysComboBox();

        }
        else
        {
            QMessageBox::warning(nullptr, "Erreur d'insertion", "Les données du client n'ont pas pu être insérées.");
        }

    }
}



void MainWindow::supplier_addDataToTableView(const QList<QMap<QString, QString>>& dataList)
{
    QStandardItemModel* model = new QStandardItemModel(this);

    // Define the column order and headers
    QStringList columnOrder = {"id_f", "nom_de_la_societe", "numero_de_telephone_f", "adresse_email_f", "adresse_du_siege_social", "pays", "ville", "code_postal"};
    QStringList headers = {"ID", "Name", "Phone Number", "E-mail", "Adress", "Region", "Ville", "Postal Code"};

    model->setHorizontalHeaderLabels(headers);

    for (const auto& rowData : dataList) {
        QList <QStandardItem*> rowItems;

        for (const QString& columnName : columnOrder) {
            QString value = rowData.value(columnName);

            QStandardItem* item = new QStandardItem(value);
            rowItems.append(item);
        }

        model->appendRow(rowItems);
    }

    ui->tableView_supplier->setModel(model);

}



void MainWindow::on_supplier_reset_clicked()
{
    ui->supplier_id->clear();
    ui->supplier_nom->clear();
    ui->supplier_numero->clear();
    ui->supplier_email->clear();
    ui->supplier_adresse->clear();
    ui->supplier_ville->clear();
    ui->supplier_postal->clear();
    ui->supplier_error_lb->clear();

    supplier_populateMainPaysComboBox();
}



void MainWindow::supplier_populateMainPaysComboBox()
{
    ui->supplier_pays->clear(); // Clear existing items in the combobox

    // Create a standard item model
    QStandardItemModel *model = new QStandardItemModel(this);

    // Add default item ("Choose Region") without making it selectable
    QStandardItem *item = new QStandardItem("Choose Pays");
    item->setSelectable(false);
    item->setEditable(false);
    model->appendRow(item);

    // Retrieve supplier pays from supplier_setupPays() and add them to the model
    QStringList pays = {"Tunis", "Algerie", "Morocco", "Lybia", "Egypt", "Mauritanie"};
    foreach (const QString &pay, pays) {
        QStandardItem *payItem = new QStandardItem(pay);
        model->appendRow(payItem);
    }

    // Set the custom model as the combobox model
    ui->supplier_pays->setModel(model);
    ui->supplier_pays->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item
}



void MainWindow::supplier_populateEditPaysComboBox(const QString& regionFromDB)
{
    ui->edit_pays_supplier->clear(); // Clear existing items in the combobox

    // Create a standard item model
    QStandardItemModel *model = new QStandardItemModel(this);

    // Add default item ("Choose Region") without making it selectable
    QStandardItem *defaultItem = new QStandardItem("Choose Pays");
    defaultItem->setSelectable(false);
    defaultItem->setEditable(false);
    model->appendRow(defaultItem);

    // Retrieve supplier pays from supplier_setupPays() and add them to the model
    QStringList pays = {"Tunis", "Algerie", "Morocco", "Lybia", "Egypt"};
    foreach (const QString &pay, pays) {
        QStandardItem *payItem = new QStandardItem(pay);
        model->appendRow(payItem);
    }

    // Find the index of the regionFromDB in the pays list
    int index = pays.indexOf(regionFromDB);

    // Set the custom model as the combobox model
    ui->edit_pays_supplier->setModel(model);

    // If regionFromDB is not "DEFAULT," set it as the view default item
    if (index != -1 && regionFromDB != "DEFAULT") {
        ui->edit_pays_supplier->view()->setCurrentIndex(model->index(index + 1, 0)); // +1 to account for the default item
    } else {
        ui->edit_pays_supplier->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item
    }
}



void MainWindow::on_supplier_delete_btn_clicked()
{
    QString idToDelete = ui->edit_id_supplier->text();

    db->supplier_delete_p();

    supplier_addDataToTableView(db->retrieveAllDataAsList("FOURNISSEUR"));

    // Clear the QLineEdit fields before setting new values
    ui->edit_id_supplier->clear();
    ui->edit_nom_supplier->clear();
    ui->edit_numero_supplier->clear();
    ui->edit_email_supplier->clear();
    ui->edit_adress_supplier->clear();
    ui->edit_pays_supplier->clear();
    ui->edit_ville_supplier->clear();
    ui->edit_postal_supplier->clear();

    supplier_populateEditPaysComboBox("DEFAULT");
}



void MainWindow::on_supplier_update_btn_clicked()
{
    if(db->supplier_updateSupplierData( ui->edit_id_supplier->text(), ui->edit_nom_supplier->text(), ui->edit_numero_supplier->text(), ui->edit_email_supplier->text(), ui->edit_adress_supplier->text(), ui->edit_pays_supplier->currentText(), ui->edit_ville_supplier->text(), ui->edit_postal_supplier->text()) )
    {

        QMessageBox::warning(nullptr, "modification réussie", "Les données du supplier a été modifiées avec succès.");

        supplier_addDataToTableView(db->retrieveAllDataAsList("FOURNISSEUR"));

        // Clear the QLineEdit fields before setting new values
        ui->edit_id_supplier->clear();
        ui->edit_nom_supplier->clear();
        ui->edit_numero_supplier->clear();
        ui->edit_email_supplier->clear();
        ui->edit_adress_supplier->clear();
        ui->edit_pays_supplier->clear();
        ui->edit_ville_supplier->clear();
        ui->edit_postal_supplier->clear();

        supplier_populateEditPaysComboBox("DEFAULT");
    }

}



void MainWindow::on_tableView_supplier_activated(const QModelIndex &index)
{
    // Retrieve the values from the selected row in the table
    QString id = ui->tableView_supplier->model()->data(ui->tableView_supplier->model()->index(index.row(), 0)).toString();
    QString nom = ui->tableView_supplier->model()->data(ui->tableView_supplier->model()->index(index.row(), 1)).toString();
    QString numero = ui->tableView_supplier->model()->data(ui->tableView_supplier->model()->index(index.row(), 2)).toString();
    QString email = ui->tableView_supplier->model()->data(ui->tableView_supplier->model()->index(index.row(), 3)).toString();
    QString adress = ui->tableView_supplier->model()->data(ui->tableView_supplier->model()->index(index.row(), 4)).toString();
    QString pays = ui->tableView_supplier->model()->data(ui->tableView_supplier->model()->index(index.row(), 5)).toString();
    QString ville = ui->tableView_supplier->model()->data(ui->tableView_supplier->model()->index(index.row(), 6)).toString();
    QString postal = ui->tableView_supplier->model()->data(ui->tableView_supplier->model()->index(index.row(), 7)).toString();

    QString infos = (" Id : \t" + id + "\n Nom de la societe : \t" + nom +"\n N°Tel : \t"+ numero + "\n Adresse email : \t" + email + "\n Adresse du sciége social : \t" + adress + "\n Ville : \t"+ ville + "\n Code Postal : \t"+ postal);
    ui->supplier_info->setText(infos);

    supplier_insert_modify(id, nom, numero, email, adress, pays, ville, postal);
}



void MainWindow::supplier_insert_modify(const QString &id, const QString &nom, const QString &numero, const QString &email, const QString &adress, const QString &pays, const QString &ville, const QString &postal)
{
    QSqlQuery query;

    query.prepare("SELECT * FROM fournisseur WHERE ID_F = :id AND NOM_DE_LA_SOCIETE = :nom AND NUMERO_DE_TELEPHONE_F = :numero AND ADRESSE_EMAIL_F = :email AND ADRESSE_DU_SIEGE_SOCIAL = :adress AND PAYS = :pays AND VILLE = :ville AND CODE_POSTAL = :postal");
    query.bindValue(":id", id);
    query.bindValue(":nom", nom);
    query.bindValue(":numero", numero);
    query.bindValue(":email", email);
    query.bindValue(":adress", adress);
    query.bindValue(":pays", pays);
    query.bindValue(":ville", ville);
    query.bindValue(":postal", postal);


    if (query.exec())
    {
        if (query.next())
        {
            // Clear the QLineEdit fields before setting new values
            ui->edit_id_supplier->clear();
            ui->edit_nom_supplier->clear();
            ui->edit_numero_supplier->clear();
            ui->edit_email_supplier->clear();
            ui->edit_adress_supplier->clear();
            ui->edit_pays_supplier->clear();
            ui->edit_ville_supplier->clear();
            ui->edit_postal_supplier->clear();

            ui->edit_id_supplier->setText(query.value(0).toString());
            ui->edit_nom_supplier->setText(query.value(1).toString());
            ui->edit_numero_supplier->setText(query.value(2).toString());
            ui->edit_email_supplier->setText(query.value(3).toString());
            ui->edit_adress_supplier->setText(query.value(4).toString());
            QString region = query.value(5).toString();
            ui->edit_ville_supplier->setText(query.value(6).toString());
            ui->edit_postal_supplier->setText(query.value(7).toString());

            supplier_populateEditPaysComboBox(region);
        }
    }
    else
    {
        qDebug() << "Failed to execute query:" << query.lastError().text();
    }
}



void MainWindow::on_supplier_reset_btn_2_clicked()
{
    // Clear the QLineEdit fields before setting new values
    ui->edit_id_supplier->clear();
    ui->edit_nom_supplier->clear();
    ui->edit_numero_supplier->clear();
    ui->edit_email_supplier->clear();
    ui->edit_adress_supplier->clear();
    ui->edit_pays_supplier->clear();
    ui->edit_ville_supplier->clear();
    ui->edit_postal_supplier->clear();

    supplier_populateEditPaysComboBox("DEFAULT");
}


void MainWindow::on_supplier_search_textChanged(const QString &searchItem)
{
    QSqlQueryModel *model = new QSqlQueryModel(this);

    // Prepare the SQL query to search for clients based on searchItem
    QSqlQuery query;
    query.prepare("SELECT * FROM FOURNISSEUR WHERE NOM_DE_LA_SOCIETE LIKE :search OR PAYS LIKE :search OR ADRESSE_EMAIL_F LIKE :search  OR ADRESSE_DU_SIEGE_SOCIAL LIKE :search OR VILLE LIKE :search OR NUMERO_DE_TELEPHONE_F LIKE :search OR ID_F LIKE :search");
    query.bindValue(":search", "%" + searchItem + "%"); // Use "%" for SQL pattern matching

    // Execute the query and set the model for the table view
    if (query.exec())
    {
        model->setQuery(query);
        ui->tableView_supplier->setModel(model);

        // Optional: Resize the columns to fit the content after filtering
        ui->tableView_supplier->resizeColumnsToContents();
    }
    else
    {
        qDebug() << "Failed to execute search query:" << query.lastError().text();
    }
}


void MainWindow::on_supplier_sort_btn_clicked()
{
    QString columnName;

    // Check which radio button is selected for sorting
    if (ui->radioButton_sortNameLowHigh->isChecked())
        columnName = "NOM_DE_LA_SOCIETE";
    else if (ui->radioButton_sortNameHighLow->isChecked())
        columnName = "NOM_DE_LA_SOCIETE DESC";
    else if (ui->radioButton_sortAdressLowHigh->isChecked())
        columnName = "ADRESSE_DU_SIEGE_SOCIAL";
    else if (ui->radioButton_sortAdressHighLow->isChecked())
        columnName = "ADRESSE_DU_SIEGE_SOCIAL DESC";
    else if (ui->radioButton_sortPaysLowHigh->isChecked())
        columnName = "NOM_DE_LA_SOCIETE";
    else if (ui->radioButton_sortPaysHighLow->isChecked())
        columnName = "NOM_DE_LA_SOCIETE DESC";
    else if (ui->radioButton_sortVilleLowHigh->isChecked())
        columnName = "ADRESSE_DU_SIEGE_SOCIAL";
    else if (ui->radioButton_sortVilleHighLow->isChecked())
        columnName = "ADRESSE_DU_SIEGE_SOCIAL DESC";


    QSqlQuery query;
    query.prepare("SELECT * FROM FOURNISSEUR ORDER BY " + columnName);

    if (query.exec())
    {
        // Assuming ui->clientTab is a QTableView, we need to set the model
        QStandardItemModel *model = new QStandardItemModel();
        model->setColumnCount(8);

        // Set header labels
        QStringList headers = {"id_f", "nom_de_la_societe", "numero_de_telephone_f", "adresse_email_f", "adresse_du_siege_social", "pays", "ville", "code_postal"};
        QStringList columnOrder = {"ID", "Name", "Phone Number", "E-mail", "Adress", "Region", "Ville", "Postal Code"};
        model->setHorizontalHeaderLabels(columnOrder);

        while (query.next())
        {
            QList<QStandardItem*> items;
            for (int col = 0; col < 8; ++col)
            {
                items.append(new QStandardItem(query.value(col).toString()));
            }
            model->appendRow(items);
        }

        ui->tableView_supplier->setModel(model);
    }
    else
    {
        qDebug() << "Failed to execute query:" << query.lastError().text();
    }
}


void MainWindow::on_supplier_info_btn_clicked()
{
    QPrinter printer;
    printer.setPrinterName("FOURNISSEUR");
    QPrintDialog dialog(&printer,this);
    if (dialog.exec() == QDialog::Rejected) return;
    ui->supplier_info->print(&printer);
}


void MainWindow::supplier_pays_stats()
{
     QSqlQuery q1, q2, q3, q4, q5, q6, q7;

     qreal total = 0, c1 = 0, c2 = 0, c3 = 0, c4 = 0, c5 = 0, c6 = 0;

     q1.prepare("Select * from FOURNISSEUR");

     if(q1.exec())
     {
         while (q1.next())
         {
             total++;
         }
     }

     q2.prepare("Select * from FOURNISSEUR where PAYS ='Tunis'");

     if(q2.exec())
     {
         while (q2.next())
         {
             c1++;
         }
     }

     q3.prepare("Select * from FOURNISSEUR where PAYS ='Algerie'");

     if(q3.exec())
     {
         while (q3.next())
         {
             c2++;
         }
     }

     q4.prepare("Select * from FOURNISSEUR where PAYS ='Lybia'");

     if(q4.exec())
     {
         while (q4.next())
         {
             c3++;
         }
     }

     q5.prepare("Select * from FOURNISSEUR where PAYS ='Morocco'");

     if(q5.exec())
     {
         while (q5.next())
         {
             c4++;
         }
     }

     q6.prepare("Select * from FOURNISSEUR where PAYS ='Egypt'");

     if(q6.exec())
     {
         while (q6.next())
         {
             c5++;
         }
     }

     q7.prepare("Select * from FOURNISSEUR where PAYS ='Mauritanie'");

     if(q7.exec())
     {
         while (q7.next())
         {
             c6++;
         }
     }

     c1=(c1/total)*100;
     c2=(c2/total)*100;
     c3=(c3/total)*100;
     c4=(c4/total)*100;
     c5=(c5/total)*100;
     c6=(c6/total)*100;

     QString c1_string = QString::number(c1);
     QString c2_string = QString::number(c2);
     QString c3_string = QString::number(c3);
     QString c4_string = QString::number(c4);
     QString c5_string = QString::number(c5);
     QString c6_string = QString::number(c6);

     QString info ("Tunis = " + c1_string + "%\n" + "Algerie = " + c2_string + "%\n" + "Lybia = " + c3_string + "%\n" + "Morocco = " + c4_string + "%\n" + "Egypt = " + c5_string + "%\n" + "Mauritanie " + c6_string + "%");

     QPieSeries *series = new QPieSeries();
     series->setHoleSize(0.3);
     series->append("Tunis",c1);
     series->append("Algerie",c2);
     series->append("Lybia",c3);
     series->append("Morocco",c4);
     series->append("Egypt",c5);
     series->append("Mauritanie",c6);

     QPieSlice *slice0 = series->slices().at(0);
     slice0->setExploded();
     slice0->setLabelVisible();

     QPieSlice *slice1 = series->slices().at(1);
     slice1->setExploded();
     slice1->setLabelVisible();

     QPieSlice *slice2 = series->slices().at(2);
     slice2->setExploded();
     slice2->setLabelVisible();

     QPieSlice *slice3 = series->slices().at(3);
     slice3->setExploded();
     slice3->setLabelVisible();

     QPieSlice *slice4 = series->slices().at(4);
     slice4->setExploded();
     slice4->setLabelVisible();

     QPieSlice *slice5 = series->slices().at(5);
     slice5->setExploded();
     slice5->setLabelVisible();

     QChart *chart = new QChart();
     chart->addSeries(series);
     chart->setTitle("lES PAYS AVEC LES PLUS DE FOURNISSEURS");
     chart->setTheme(QChart::ChartThemeDark);
     chart->setAnimationOptions(QChart::AllAnimations);
     chart->legend()->hide();

     QChartView *chartView = new QChartView(chart);
     chartView->setRenderHint(QPainter::Antialiasing);

     QGridLayout *layout = new QGridLayout();
     layout->addWidget(chartView);

     ui->stat->setLayout(layout);
     ui->stat_2->setText(info);
}



//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################




void MainWindow::on_reclamation_submit_clicked()
{
    QString ref, date_recl, type_rec, desc, rec_client_cin, rec_liv;

    ref = ui->reclamation_reference->text();

    if (ref.isEmpty())
    {
        QMessageBox::warning(this, "Erreur", "La référence est obligatoire. Veuillez la saisir.");
    }
    else
    {
        date_recl = ui->reclamation_date->date().toString("yyyy-MM-dd");
        type_rec = ui->reclamation_type->currentText();
        desc = ui->reclamation_description->currentText();
        rec_client_cin = ui->reclamation_client->currentText();
        rec_liv = ui->reclamation_livreur->currentText();

        QSqlQuery insertQuery;

        if(rec_liv == "Choose Delivery Man")
        {
            insertQuery.prepare("INSERT INTO RECLAMATIONS VALUES (?, ?, ?, ?, ?)");
            insertQuery.bindValue(0, ref);
            insertQuery.bindValue(1, date_recl);
            insertQuery.bindValue(2, type_rec);
            insertQuery.bindValue(3, desc);
            insertQuery.bindValue(4, rec_client_cin);
        }
        else
        {
            insertQuery.prepare("INSERT INTO RECLAMATIONS VALUES (?, ?, ?, ?, ?, ?)");
            insertQuery.bindValue(0, ref);
            insertQuery.bindValue(1, date_recl);
            insertQuery.bindValue(2, type_rec);
            insertQuery.bindValue(3, desc);
            insertQuery.bindValue(4, rec_client_cin);
            insertQuery.bindValue(5, rec_liv);
        }

        if (insertQuery.exec())
        {
            qDebug() << "Data inserted successfully!";
            reclamation_addDataToTableView(db->retrieveAllDataAsList("RECLAMATIONS"));

            reclamation_loadChart("reclamations");

            reclamation_generate_barcode(ref, "ref : " + ref + " id client : " + rec_client_cin);

            reclamation_sendSms(rec_client_cin, ref, "add");

            ui->reclamation_reference->setText("");

            ui->reclamation_type->setCurrentIndex(0);
            ui->reclamation_description->setCurrentIndex(0);
       }
       else
       {
            qDebug() << "Query error:" << insertQuery.lastError().text();
       }

    }
}




void MainWindow::reclamation_addDataToTableView(const QList<QMap<QString, QString>>& dataList)
{
    QStandardItemModel* model = new QStandardItemModel(this);

        // Define the desired column order
        QStringList columnOrder = {"reference", "date_reclamation", "type_reclamation", "description", "rec_cin_id"};
        QStringList column = {"Reference", "Date", "Type", "Description", "Client"};

        // Set the column headers based on the defined order
        QStringList headers;
        for (const QString& columnName : columnOrder) {
            headers << columnName;
        }
        model->setHorizontalHeaderLabels(column);

        for (const auto& rowData : dataList) {
            QList<QStandardItem*> rowItems;

            // Populate the row in the specified order
            for (const QString& columnName : columnOrder) {
                QStandardItem* item = new QStandardItem(rowData.value(columnName));
                rowItems.append(item);
            }
            model->appendRow(rowItems);
        }

        ui->tableView_reclamation->setModel(model);
}




void MainWindow::reclamation_loadChart(const QString &chartType) {
    if (chartType.toLower() == "reclamations") {
        QMap<QString, QList<int>> sourceData = db->retrieveReclamationsData("reclamations");

        QStringList sourceCategories = db->retrieveAllReclamationsTypes("reclamations");

        if (sourceCategories.isEmpty() || sourceData.isEmpty()) {
            qDebug() << "Error: No data or categories to create pie chart.";
            return;
        }

        if (ui->reclamation_chart_frame) {
            reclamation_createPieChartPost(ui->reclamation_chart_frame, "Claims Types Distribution", sourceCategories, sourceData);
        } else {
            qDebug() << "Error: Chart frame is null or not properly initialized.";
        }

    }
}





void MainWindow::reclamation_generate_barcode(QString name,QString text){

     m_Barcode = new Code128Item();
     m_Barcode->setWidth( 200 );
     m_Barcode->setHeight( 80 );
     m_Barcode->setPos(0,0);
     m_Barcode->setText(text);
     m_Barcode->setHighDPI(true);

     QPixmap pix(200, 80); // MUST match the setWidth, setHeight
     QPainter paint(&pix);
     pix.fill( Qt::white );
     m_Barcode->paint(&paint,nullptr, nullptr);

     // Use a file dialog to choose the directory
         QString directoryDialogCaption = "Select Directory to Save Barcode Image";
         QString selectedDirectory = QFileDialog::getExistingDirectory(nullptr, directoryDialogCaption);

         // Check if the user canceled the dialog
         if (selectedDirectory.isEmpty()) {
             return;
         }

         // Generate a filename based on the current timestamp
         QString barcodeFileName = QString("reclamation_ref_%1.jpg").arg(name);

         // Construct the full filepath by combining the directory and filename
         QString fullFilePath = QDir(selectedDirectory).filePath(barcodeFileName);

         // Save the barcode image to the chosen location
         pix.save(fullFilePath);

         // Open the folder containing the saved barcode image
         QDesktopServices::openUrl(QUrl::fromLocalFile(selectedDirectory));

         // Open the saved barcode image
         QDesktopServices::openUrl(QUrl::fromLocalFile(fullFilePath));


}




void MainWindow::reclamation_sendSms(QString rec_cin_client, QString rec_ref, QString sms_type){

    QString phone = db->retrievePhoneNumberById("client", rec_cin_client);

    QString phoneWithoutSpaces;

    for (QChar ch : phone) {
        if (!ch.isSpace()) {
            phoneWithoutSpaces.append(ch);
        }
    }

    qDebug() << phoneWithoutSpaces;

    QString sms_body;
    if (sms_type == "add"){
        sms_body = "Votre reclamation a ete enregistree sous la reference : " + rec_ref + " et sera traitee dans les plus brefs delais. Merci pour votre temps.";
        smser.sendSms(phoneWithoutSpaces, sms_body);
    }
    else if (sms_type == "edit"){
        sms_body = "Votre reclamation sous la reference : " + rec_ref + " a ete mise à jour. Merci pour votre temps.";
        smser.sendSms(phoneWithoutSpaces, sms_body);
    }

}




void MainWindow::reclamation_createPieChartPost(QFrame *frame, const QString &title, QStringList postCategories, const QMap<QString, QList<int>> &data) {
    QPieSeries *series = new QPieSeries();

    // Iterate through the post categories in the desired order
    for (const QString &postCategory : postCategories) {
        if (data.contains(postCategory)) {
            const QList<int> &categoryData = data[postCategory];
            int categorySum = 0;

            for (int value : categoryData) {
                categorySum += value;
            }

            // Create a label with the category name and the number of data points
            QString sliceLabel = QString("%1 (%2)").arg(postCategory).arg(categorySum);
            QPieSlice *slice = new QPieSlice(sliceLabel, categorySum);
            series->append(slice);
        }
    }

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle(title);
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    // Clear the existing contents of the frame
    QLayout *layout = frame->layout();
    if (layout) {
        QLayoutItem *item;
        while ((item = layout->takeAt(0))) {
            delete item->widget();
            delete item;
        }
    }

    frame->layout()->addWidget(chartView);
}



void MainWindow::on_tableView_reclamation_clicked(const QModelIndex &index)
{
    QStandardItemModel* model = dynamic_cast<QStandardItemModel*>(ui->tableView_reclamation->model());

    if (model && index.isValid()) {
        int row = index.row();
        int col;
        col = index.column(); // Get the clicked column index

        QMap<QString, QString> rowData; // Create a QMap to store the data
        int numColumns = model->columnCount();

        for (int col = 0; col < numColumns; ++col) {
            QStandardItem* item = model->item(row, col); // Corrected: use model->item()
            qDebug() << "waaaa 3";
            if (item) {
                QString columnName = model->horizontalHeaderItem(col)->text().toLower();
                rowData[columnName] = item->text();
            }
        }


        qDebug() << "=== New Map ===";
        for (auto it = rowData.constBegin(); it != rowData.constEnd(); ++it) {
            qDebug() << it.key() << ": " << it.value();
        }

        //fill the data fields
        ui->edit_reclamation_reference -> setText(rowData["reference"]);
        ui->edit_reclamation_date->setDate((QDate::fromString(rowData["date"], "yyyy-MM-dd")));
        ui->edit_reclamation_type->setCurrentText(rowData["type"]);
        ui->edit_reclamation_description->setCurrentText(rowData["description"]);
        ui->edit_reclamation_client->setCurrentText(rowData["client"]);
    }
}



void MainWindow::on_reclamation_update_clicked()
{
    QSqlQuery updateQuery;

    if(ui->edit_reclamation_livreur->currentText() == "Choose Delivery Man")
    {
        updateQuery.prepare("UPDATE RECLAMATIONS SET reference = ?, date_reclamation = ?, type_reclamation = ?, description = ?, rec_cin_id = ? WHERE reference = ?");

        // Make sure to check and provide values for each placeholder by index
        updateQuery.bindValue(0, ui->edit_reclamation_reference->text());
        updateQuery.bindValue(1, ui->edit_reclamation_date->date().toString("yyyy-MM-dd"));
        updateQuery.bindValue(2, ui->edit_reclamation_type->currentText());
        updateQuery.bindValue(3, ui->edit_reclamation_description->currentText());
        updateQuery.bindValue(4, ui->edit_reclamation_client->currentText());
        updateQuery.bindValue(5, selectedRef);
    }
    else
    {
        updateQuery.prepare("UPDATE RECLAMATIONS SET reference = ?, date_reclamation = ?, type_reclamation = ?, description = ?, rec_cin_id = ?, id_livreur = ? WHERE reference = ?");

        // Make sure to check and provide values for each placeholder by index
        updateQuery.bindValue(0, ui->edit_reclamation_reference->text());
        updateQuery.bindValue(1, ui->edit_reclamation_date->date().toString("yyyy-MM-dd"));
        updateQuery.bindValue(2, ui->edit_reclamation_type->currentText());
        updateQuery.bindValue(3, ui->edit_reclamation_description->currentText());
        updateQuery.bindValue(4, ui->edit_reclamation_client->currentText());
        updateQuery.bindValue(5, ui->edit_reclamation_livreur->currentText());
        updateQuery.bindValue(6, selectedRef);
    }


    if (updateQuery.exec()) {

        qDebug() << "Data updated successfully!";

        reclamation_addDataToTableView(db->retrieveAllDataAsList("RECLAMATIONS"));
        reclamation_loadChart("reclamations");

        QString ref, desc, client_id;

        ref = ui->edit_reclamation_reference->text();
        desc = ui->edit_reclamation_description->currentText();
        client_id = ui->edit_reclamation_client->currentText();

        reclamation_generate_barcode(ref,"ref : " + ref + " id client : " + desc);
        reclamation_sendSms(client_id, ref, "edit");

        ui->edit_reclamation_reference->setText("");
        ui->edit_reclamation_type->setCurrentIndex(0);
        ui->edit_reclamation_description->setCurrentIndex(0);

        populateReclamationDeliveryComboBox();

    } else {
        qDebug() << "Query error:" << updateQuery.lastError().text();
    }
}




void MainWindow::on_reclamation_delete_clicked()
{
    qDebug() << "Selected reference to delete: " << selectedRef;

    if (!selectedRef.isEmpty()) {
        QSqlQuery deleteQuery;

        QString tableName = "RECLAMATIONS";
        QString deleteSql = QString("DELETE FROM %1 WHERE reference = :ref").arg(tableName);

        // Préparez et exécutez la requête
        deleteQuery.prepare(deleteSql);
        deleteQuery.bindValue(":ref", selectedRef);

        qDebug() << "DELETE query: " << deleteSql;

        if (deleteQuery.exec()) {
            qDebug() << "Data deleted successfully!";
            reclamation_addDataToTableView(db->retrieveAllDataAsList("RECLAMATIONS"));
            reclamation_loadChart("reclamations");

            populateReclamationDeliveryComboBox();

        } else {
            qDebug() << "Query error:" << deleteQuery.lastError().text();
        }
    } else {
        qDebug() << "Selected reference is empty. Unable to delete.";
    }
}




void MainWindow::reclamation_fillRecClientCin(const QString &tableName, QComboBox *comboBox) {

    // Retrieve the client CINs
    QStringList clientCINs = db->retrieveAllClientsCin(tableName);

    // Clear the existing items in the combo box
    comboBox->clear();

    // Populate the combo box with the retrieved CINs
    comboBox->addItems(clientCINs);
}




bool MainWindow::reclamation_exportDataToPDF(const QString& filePath)
{
    QStandardItemModel* model = qobject_cast<QStandardItemModel*>(ui->tableView_reclamation->model());

    if (!model) {
        qDebug() << "No model found.";
        return false;
    }

    QPrinter printer;
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);

    QTextDocument doc;
    QTextCursor cursor(&doc);

    QTextTableFormat tableFormat;
    tableFormat.setBorder(1); // Set the border width for the table
    QTextTable* table = cursor.insertTable(model->rowCount() + 1, model->columnCount(), tableFormat);

    // Fill in table headers
    for (int col = 0; col < model->columnCount(); ++col) {
        QModelIndex index ;
        index = model->index(0, col);
        QTextTableCell headerCell = table->cellAt(0, col);
        headerCell.firstCursorPosition().insertText(model->headerData(col, Qt::Horizontal).toString());
    }

    // Fill in table data
    for (int row = 0; row < model->rowCount(); ++row) {
        for (int col = 0; col < model->columnCount(); ++col) {
            QModelIndex index = model->index(row, col);
            QTextTableCell dataCell = table->cellAt(row + 1, col);
            dataCell.firstCursorPosition().insertText(model->data(index).toString());
        }
    }

    doc.setPageSize(printer.pageRect().size());
    doc.print(&printer);

    return true;
}




QString MainWindow::reclamation_getSaveFilePath(QWidget *parent, QString file_type) {
    QString all_files_filter = "All Files (*)";
    QString selected_filter = file_type + ";;" + all_files_filter;

    QString filePath = QFileDialog::getSaveFileName(
        parent, "Save File", QDir::homePath(), selected_filter
    );

    if (!filePath.isEmpty()) {
        // The user selected a file path.
        // You can use 'filePath' to save your file.
        return filePath;
    } else {
        // The user canceled the save operation.
        return QString(); // Return an empty string to indicate no file was selected.
    }
}




void MainWindow::on_exporter_en_pdf_clicked()
{
    ///create the output folder

    // Get the current working directory
    //QString currentDir = QDir::currentPath();

    QString outputFileName = reclamation_getSaveFilePath(this, "PDF Files (*.pdf)");

    if (!outputFileName.isEmpty()) {

        qDebug() << outputFileName;

        if (reclamation_exportDataToPDF(outputFileName)){
            QString folderPath = outputFileName;
            QUrl folderUrl = QUrl::fromLocalFile(folderPath);

            //open the folder
            if (QDesktopServices::openUrl(folderUrl)) {
                qDebug() << "Folder opened successfully.";
            } else {
                qDebug() << "Failed to open folder.";
            }

            QFileInfo fileInfo(outputFileName);
            folderPath = fileInfo.absolutePath();
            folderUrl = QUrl::fromLocalFile(folderPath);

            //open the folder
            if (QDesktopServices::openUrl(folderUrl)) {
                qDebug() << "Folder opened successfully.";
            } else {
                qDebug() << "Failed to open folder.";
            }
        }
    }
}




void MainWindow::reclamation_calculateStatistics()
{
    QSqlQuery query;
    query.prepare("SELECT DISTINCT type_reclamation FROM RECLAMATIONS");

    qDebug() << "SQL Query: " << query.lastQuery();

    if (query.exec()) {
        qDebug() << "Query executed successfully.";

        QMessageBox msgBox;
        msgBox.setText("Statistiques des réclamations:");
        QString statsText = "Types de réclamation :";


        while (query.next()) {
            QString typeReclamation = query.value("type_reclamation").toString();
            statsText += "\n- " + typeReclamation;
        }

        msgBox.setInformativeText(statsText);
        msgBox.exec();
        qDebug() << "Statistics calculated successfully!";
    } else {
        qDebug() << "Erreur lors du calcul des statistiques : " << query.lastError().text();
    }
}




void MainWindow::on_reclamation_sort_clicked()
{
    QString columnName;

    // Check which radio button is selected for sorting
    if (ui->radioButton_sortTypeLowHigh->isChecked())
        columnName = "type_reclamation";
    else if (ui->radioButton_sortTypeHighLow->isChecked())
        columnName = "type_reclamation DESC";
    else if (ui->radioButton_sortDescriptionLowHigh->isChecked())
        columnName = "description";
    else if (ui->radioButton_sortDescriptionHighLow->isChecked())
        columnName = "description DESC";


    QSqlQuery query;
    query.prepare("SELECT * FROM RECLAMATIONS ORDER BY " + columnName);

    if (query.exec())
    {
        // Assuming ui->clientTab is a QTableView, we need to set the model
        QStandardItemModel *model = new QStandardItemModel();
        model->setColumnCount(5);

        // Set header labels
        QStringList headers = {"reference", "date_reclamation", "type_reclamation", "description", "rec_cin_id"};
        QStringList columnOrder = {"Reference", "Date", "Type", "Description", "Client"};
        model->setHorizontalHeaderLabels(columnOrder);

        while (query.next())
        {
            QList<QStandardItem*> items;
            for (int col = 0; col < 5; ++col)
            {
                items.append(new QStandardItem(query.value(col).toString()));
            }
            model->appendRow(items);
        }

        ui->tableView_reclamation->setModel(model);
    }
    else
    {
        qDebug() << "Failed to execute query:" << query.lastError().text();
    }
}



void MainWindow::reclamation_populateMainDescriptionComboBox()
{
    ui->reclamation_description->clear(); // Clear existing items in the combobox

    // Create a standard item model
    QStandardItemModel *model = new QStandardItemModel(this);

    // Add default item ("Choose description") without making it selectable
    QStandardItem *item = new QStandardItem("Choose Description");
    item->setSelectable(false);
    item->setEditable(false);
    model->appendRow(item);

    // Retrieve supplier pays from supplier_setupPays() and add them to the model
    QStringList description = {"Produit endommage", "Problemes de qualite", "Colis manquant", "Livraison a la mauvaise adresse", "Retard de livraison", "Autre"};
    foreach (const QString &desc, description) {
        QStandardItem *payItem = new QStandardItem(desc);
        model->appendRow(payItem);
    }

    // Set the custom model as the combobox model
    ui->reclamation_description->setModel(model);
    ui->reclamation_description->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item
}



void MainWindow::reclamation_populateEditDescriptionComboBox(const QString& regionFromDB)
{
    ui->edit_reclamation_description->clear(); // Clear existing items in the combobox

    // Create a standard item model
    QStandardItemModel *model = new QStandardItemModel(this);

    // Add default item ("Choose Region") without making it selectable
    QStandardItem *defaultItem = new QStandardItem("Choose Description");
    defaultItem->setSelectable(false);
    defaultItem->setEditable(false);
    model->appendRow(defaultItem);

    // Retrieve supplier pays from supplier_setupPays() and add them to the model
    QStringList description = {"Produit endommage", "Problemes de qualite", "Colis manquant", "Livraison a la mauvaise adresse", "Retard de livraison", "Autre"};
    foreach (const QString &desc, description) {
        QStandardItem *payItem = new QStandardItem(desc);
        model->appendRow(payItem);
    }

    // Find the index of the regionFromDB in the pays list
    int index = description.indexOf(regionFromDB);

    // Set the custom model as the combobox model
    ui->edit_reclamation_description->setModel(model);

    // If regionFromDB is not "DEFAULT," set it as the view default item
    if (index != -1 && regionFromDB != "DEFAULT") {
        ui->edit_reclamation_description->view()->setCurrentIndex(model->index(index + 1, 0)); // +1 to account for the default item
    } else {
        ui->edit_reclamation_description->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item
    }
}




void MainWindow::reclamation_populateMainTypeComboBox()
{
    ui->reclamation_type->clear(); // Clear existing items in the combobox

    // Create a standard item model
    QStandardItemModel *model = new QStandardItemModel(this);

    // Add default item ("Choose description") without making it selectable
    QStandardItem *item = new QStandardItem("Choose Type");
    item->setSelectable(false);
    item->setEditable(false);
    model->appendRow(item);

    // Retrieve supplier pays from supplier_setupPays() and add them to the model
    QStringList type = {"Justified", "Injustified"};
    foreach (const QString &tpp, type) {
        QStandardItem *payItem = new QStandardItem(tpp);
        model->appendRow(payItem);
    }

    // Set the custom model as the combobox model
    ui->reclamation_type->setModel(model);
    ui->reclamation_type->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item
}



void MainWindow::reclamation_populateEditTypeComboBox(const QString& regionFromDB)
{
    ui->edit_reclamation_type->clear(); // Clear existing items in the combobox

    // Create a standard item model
    QStandardItemModel *model = new QStandardItemModel(this);

    // Add default item ("Choose Region") without making it selectable
    QStandardItem *defaultItem = new QStandardItem("Choose Type");
    defaultItem->setSelectable(false);
    defaultItem->setEditable(false);
    model->appendRow(defaultItem);

    // Retrieve supplier pays from supplier_setupPays() and add them to the model
    QStringList type = {"Justified", "Injustified"};
    foreach (const QString &tp, type) {
        QStandardItem *payItem = new QStandardItem(tp);
        model->appendRow(payItem);
    }

    // Find the index of the regionFromDB in the pays list
    int index = type.indexOf(regionFromDB);

    // Set the custom model as the combobox model
    ui->edit_reclamation_type->setModel(model);

    // If regionFromDB is not "DEFAULT," set it as the view default item
    if (index != -1 && regionFromDB != "DEFAULT") {
        ui->edit_reclamation_type->view()->setCurrentIndex(model->index(index + 1, 0)); // +1 to account for the default item
    } else {
        ui->edit_reclamation_type->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item
    }
}



void MainWindow::reclamation_populateEditClinetComboBox(const QString& regionFromDB)
{
    ui->edit_reclamation_client->clear(); // Clear existing items in the combobox

    // Create a standard item model
    QStandardItemModel *model = new QStandardItemModel(this);

    // Add default item ("Choose Client") without making it selectable
    QStandardItem *defaultItem = new QStandardItem("Choose Client");
    defaultItem->setSelectable(false);
    defaultItem->setEditable(false);
    model->appendRow(defaultItem);

    // Retrieve client Cin from the client database table and add them to the model
    QStringList clientCin = db->retrieveClientCin(); // Replace 'db' with your actual database object

    foreach (const QString &cc, clientCin) {
        QStandardItem *cinItem = new QStandardItem(cc);
        model->appendRow(cinItem);
    }

    // Find the index of the regionFromDB in the pays list
    int index = clientCin.indexOf(regionFromDB);

    // Set the custom model as the combobox model
    ui->edit_reclamation_client->setModel(model);

    // If regionFromDB is not "DEFAULT," set it as the view default item
    if (index != -1 && regionFromDB != "DEFAULT") {
        ui->edit_reclamation_client->view()->setCurrentIndex(model->index(index + 1, 0)); // +1 to account for the default item
    } else {
        ui->edit_reclamation_client->view()->setCurrentIndex(model->index(0, 0)); // Set the default item as the view item
    }
}





void MainWindow::reclamation_populateMainLivreurComboBox()
{
    ui->reclamation_livreur->clear(); // Clear existing items in the combobox

    // Create a standard item model
    QStandardItemModel *model = new QStandardItemModel(this);

    // Add default item ("Choose description") without making it selectable
    QStandardItem *item = new QStandardItem("Choose Delivery Man");
    item->setSelectable(false);
    item->setEditable(false);
    model->appendRow(item);

    // Retrieve client Cin from the Livreur database table and add them to the model
    QStringList livreur = db->retrieveLivreurCin(); // Replace 'db' with your actual database object

    foreach (const QString &ll, livreur) {
        QStandardItem *livItem = new QStandardItem(ll);
        model->appendRow(livItem);
    }

    // Set the custom model as the combobox model
    ui->reclamation_livreur->setModel(model);
    ui->reclamation_livreur->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item
}





void MainWindow::reclamation_populateEditLivreurComboBox(const QString& regionFromDB)
{
    ui->edit_reclamation_livreur->clear(); // Clear existing items in the combobox

    // Create a standard item model
    QStandardItemModel *model = new QStandardItemModel(this);

    // Add default item ("Choose Client") without making it selectable
    QStandardItem *defaultItem = new QStandardItem("Choose Delivery Man");
    defaultItem->setSelectable(false);
    defaultItem->setEditable(false);
    model->appendRow(defaultItem);

    // Retrieve client Cin from the Livreur database table and add them to the model
    QStringList livreur = db->retrieveLivreurCin(); // Replace 'db' with your actual database object

    foreach (const QString &ll, livreur) {
        QStandardItem *livItem = new QStandardItem(ll);
        model->appendRow(livItem);
    }

    // Find the index of the regionFromDB in the pays list
    int index = livreur.indexOf(regionFromDB);

    // Set the custom model as the combobox model
    ui->edit_reclamation_livreur->setModel(model);

    // If regionFromDB is not "DEFAULT," set it as the view default item
    if (index != -1 && regionFromDB != "DEFAULT") {
        ui->edit_reclamation_livreur->view()->setCurrentIndex(model->index(index + 1, 0)); // +1 to account for the default item
    } else {
        ui->edit_reclamation_livreur->view()->setCurrentIndex(model->index(0, 0)); // Set the default item as the view item
    }
}







void MainWindow::on_reclamation_count_btn_clicked()
{
    QString id_livreur = ui->reclamation_delivery->currentText();
    QSqlQuery query;

    QString queryString = QString("SELECT COUNT(*) FROM reclamations WHERE id_livreur = :targetId");
    query.prepare(queryString);
    query.bindValue(":targetId", id_livreur);

    if (!query.exec()) {
        qDebug() << "Error: Unable to execute query";
    }

    int count;

    // Fetch the result
    if (query.next()) {
        count = query.value(0).toInt();
        ui->reclamation_browser->setText(QString::number(count));
    } else {
        qDebug() << "Error: Unable to fetch result";
    }
}



void MainWindow::populateReclamationDeliveryComboBox()
{
    ui->reclamation_delivery->clear(); // Clear existing items in the combobox

    // Create a standard item model
    QStandardItemModel *model = new QStandardItemModel(this);

    // Add default item ("Choose Delivery Person") without making it selectable
    QStandardItem *defaultItem = new QStandardItem("Choose Delivery Person");
    defaultItem->setSelectable(false);
    defaultItem->setEditable(false);
    model->appendRow(defaultItem);

    // Retrieve distinct livreur IDs from the reclamations table
    QStringList distinctLivreurIds = db->retrieveDistinctLivreurIds();

    // Add retrieved IDs to the model
    foreach (const QString &livreurId, distinctLivreurIds) {
        QStandardItem *livreurIdItem = new QStandardItem(livreurId);
        model->appendRow(livreurIdItem);
    }

    // Set the custom model as the combobox model
    ui->reclamation_delivery->setModel(model);

    // Set the default item as the view item
    ui->reclamation_delivery->view()->setCurrentIndex(model->index(0, 0));
}









//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################






void MainWindow::on_delivery_submit_clicked()
{
    int ID = ui->delivery_id->text().toInt();
    QString Nom = ui->delivery_nom->text();
    QString Prenom = ui->delivery_prenom->text();
    QString CIN = ui->delivery_cin->text();
    QString  Adresse_Email = ui->delivery_email->text();
    QString Numero_de_telephone = ui->delivery_numero->text();
    QString  Adresse = ui->delivery_adress->text();
    QString Nombre_des_livraisons = ui->delivery_nbre->text();
    QString Salaire = ui->delivery_salaire->text();

    if (db->delivery_Ajouter(ID, Nom, Prenom, CIN, Adresse_Email, Numero_de_telephone, Adresse, Nombre_des_livraisons, Salaire))
    {
        delivery_addDataToTableView(db->retrieveAllDataAsList("livreur"));
        delivery_loadChart("DeliveryDistribution");

        QMessageBox::information(nullptr,QObject::tr("ok"),QObject::tr("ajout effectué\n" "click cancel to exit."),QMessageBox::Cancel);

    }
    else
    {
        QMessageBox::critical(nullptr,QObject::tr("ok"),QObject::tr("ajout non effectué\n" "click cancel to exit."),QMessageBox::Cancel);

    }

}




void MainWindow::on_delivery_delete_clicked()
{
    int ID = ui->edit_delivery_id->text().toInt();

    if(db->delivery_Supprimer(ID))
    {
        delivery_addDataToTableView(db->retrieveAllDataAsList("livreur"));
        delivery_loadChart("DeliveryDistribution");
        QMessageBox::information(nullptr,QObject::tr("ok"),QObject::tr("supression effectuée.\n" "click cancel to exit."),QMessageBox::Cancel);
    }
    else
    {
         QMessageBox::critical(nullptr,QObject::tr("not ok"),QObject::tr("suppression non effectuée.\n" "clicked cancel to exit."),QMessageBox::Cancel);
    }
}




void MainWindow::on_delivery_update_clicked()
{
     // Récupérez les valeurs modifiées depuis les champs d'interface utilisateur
     int ID = ui->edit_delivery_id->text().toInt();
     QString Nom = ui->edit_delivery_nom->text();
     QString Prenom = ui->edit_delivery_prenom->text();
     QString CIN = ui->edit_delivery_cin->text();
     QString Adresse_Email = ui->edit_delivery_email->text();
     QString Numero_de_telephone = ui->edit_delivery_numero->text();
     QString Adresse = ui->edit_delivery_adress->text();
     QString Nombre_des_livraisons = ui->edit_delivery_nbre->text();
     QString Salaire = ui->edit_delivery_salaire->text();



     // Utilisez la fonction Modifier pour mettre à jour les données dans la base de données
     if (db->delivery_Modifier(ID, Nom, Prenom, CIN, Adresse_Email, Numero_de_telephone, Adresse, Nombre_des_livraisons, Salaire)){
        // Mise à jour réussie
        QMessageBox::information(nullptr, QObject::tr("Modification réussie"), QObject::tr("Le livreur a été modifié avec succès."), QMessageBox::Ok);

        delivery_addDataToTableView(db->retrieveAllDataAsList("livreur"));
        delivery_loadChart("DeliveryDistribution");
     } else {
        // Gérez l'erreur si la mise à jour échoue
        QMessageBox::critical(nullptr, QObject::tr("Erreur de modification"), QObject::tr("Erreur lors de la modification du livreur."), QMessageBox::Ok);
     }
}




void MainWindow::delivery_addDataToTableView(const QList<QMap<QString, QString>>& dataList)
{
    QStandardItemModel* model = new QStandardItemModel(this);

    // Define the desired column order
    QStringList columnOrder = {"id", "nom", "prenom", "cin", "adresse", "adresse_email", "nombre_des_livraisons", "salaire", "numero_de_telephone"};

    QStringList column = {"Id","Name","Family Name","CIN","Adresse","E-mail","Nombre des livraisons","Salaire","Numero de telephone"};

    // Set the column headers based on the defined order
    QStringList headers;
    for (const QString& columnName : columnOrder) {
            headers << columnName;
        }

    model->setHorizontalHeaderLabels(column);

    for (const auto& rowData : dataList) {
            QList<QStandardItem*> rowItems;

            // Populate the row in the specified order
            for (const QString& columnName : columnOrder) {
                QStandardItem* item = new QStandardItem(rowData.value(columnName));
                rowItems.append(item);
            }
            model->appendRow(rowItems);
        }

    ui->tableView_delivery->setModel(model);
}




void MainWindow::delivery_loadChart(QString chartType){

    if (chartType == "DeliveryDistribution") {
        QMap<QString, QList<int>> sourceData = db->retrieveDeliveryData("livreur");

        QStringList sourceCategories = db->retrieveAllLivreurIds("livreur");
        delivery_createPieChartPost(ui->delivery_chart_frame, "Delivery Distribution", sourceCategories, sourceData);
    }
}




void MainWindow::delivery_createPieChartPost(QFrame *frame, const QString &title, QStringList postCategories, const QMap<QString, QList<int>> &data)
{
    QPieSeries *series = new QPieSeries();

    // Iterate through the post categories in the desired order
    for (const QString &postCategory : postCategories) {
        if (data.contains(postCategory)) {
            const QList<int> &categoryData = data[postCategory];
            int categorySum = 0;

            for (int value : categoryData) {
                categorySum += value;
            }

            // Create a label with the category name and the number of data points
            QString sliceLabel = QString("%1 (%2)").arg(postCategory).arg(categorySum);
            QPieSlice *slice = new QPieSlice(sliceLabel, categorySum);
            series->append(slice);
        }
    }

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle(title);
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    // Clear the existing contents of the frame
    QLayout *layout = frame->layout();
    if (layout) {
        QLayoutItem *item;
        while ((item = layout->takeAt(0))) {
            delete item->widget();
            delete item;
        }
    }

    frame->layout()->addWidget(chartView);
}




bool MainWindow::delivery_verifMail()
{
    QString error_txt = "";
    QRegExp rxRule;

    /// Verify the email
    QString email = ui->delivery_mail->text();
    rxRule = QRegExp("^[A-Za-z0-9+_.-]+@[^@]+\\.[A-Za-z]{2,}$");

    if (!rxRule.exactMatch(email)) {
        error_txt = "Invalid email address. Please enter a valid email address.";
        ui->delivery_error_lb->setText(error_txt);
        return false;
    }

    /// Verify subject
    QString subject = ui->delivery_subject->text();
    if (subject.isEmpty()) {
        error_txt = "Invalid subject. Subject can't be empty.";
        ui->delivery_error_lb->setText(error_txt);
        return false;
    }

    /// Verify message
    QString message = ui->delivery_message->toPlainText();
    if (message.isEmpty()) {
        error_txt = "Invalid message. Message can't be empty.";
        ui->delivery_error_lb->setText(error_txt);
        return false;
    }

    // Clear the error label when all fields are valid
    ui->delivery_error_lb->clear();
    return true;
}




void MainWindow::on_delivery_send_clicked()
{
    if (delivery_verifMail()){
        bool res = mailer.sendMailNormal(ui->delivery_mail->text(), ui->delivery_subject->text(), ui->delivery_message->toPlainText());

        if (res){
            QMessageBox::information(nullptr, QObject::tr("mail sent successfully"),
                        QObject::tr("mail sent successfully.\n"
                                    "Click Cancel to exit."), QMessageBox::Cancel);
        }
        else{
            QMessageBox::critical(nullptr, QObject::tr("error sending the mail"),
                        QObject::tr("error sending the mail.\n"
                                    "Click Cancel to exit."), QMessageBox::Cancel);
        }
    }
}




void MainWindow::on_delivery_locate_clicked()
{
    QString mapPlace = ui->delivery_locations->currentText();
    double x = coordinateMap[mapPlace].first;
    double y = coordinateMap[mapPlace].second;
    emit setCenterPostion(x, y);
    emit setLocationMarking(x, y);


    delivery_populateMainLocationComboBox();
}




bool MainWindow::delivery_exportDataToPDF(const QString& filePath)
{
    QStandardItemModel* model = qobject_cast<QStandardItemModel*>(ui->tableView_delivery->model());

    if (!model) {
        qDebug() << "No model found.";
        return false;
    }

    QPrinter printer;
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);

    QTextDocument doc;
    QTextCursor cursor(&doc);

    QTextTableFormat tableFormat;
    tableFormat.setBorder(1);
    QTextTable* table = cursor.insertTable(model->rowCount() + 1, model->columnCount(), tableFormat);

    for (int col = 0; col < model->columnCount(); ++col) {
        QModelIndex index;
        index = model->index(0, col);
        QTextTableCell headerCell = table->cellAt(0, col);
        headerCell.firstCursorPosition().insertText(model->headerData(col, Qt::Horizontal).toString());
    }

    for (int row = 0; row < model->rowCount(); ++row) {
        for (int col = 0; col < model->columnCount(); ++col) {
            QModelIndex index = model->index(row, col);
            QTextTableCell dataCell = table->cellAt(row + 1, col);
            dataCell.firstCursorPosition().insertText(model->data(index).toString());
        }
    }

    doc.setPageSize(printer.pageRect().size());
    doc.print(&printer);

    return true;
}




QString MainWindow::delivery_getSaveFilePath(QWidget *parent, QString file_type)
{

    QString all_files_filter = "All Files (*)";
    QString selected_filter = file_type + ";;" + all_files_filter;

    QString filePath = QFileDialog::getSaveFileName(
        parent, "Save File", QDir::homePath(), selected_filter
    );

    if (!filePath.isEmpty()) {
        // The user selected a file path.
        // You can use 'filePath' to save your file.
        return filePath;
    } else {
        // The user canceled the save operation.
        return QString(); // Return an empty string to indicate no file was selected.
    }
}




void MainWindow::on_delivery_export_clicked()
{
    ///create the output folder
    QString outputFileName = delivery_getSaveFilePath(this, "PDF Files (*.pdf)");

    if (!outputFileName.isEmpty()) {

        qDebug() << outputFileName;

        if (delivery_exportDataToPDF(outputFileName)){

            QString folderPath = outputFileName;
            QUrl folderUrl = QUrl::fromLocalFile(folderPath);

            //open the folder
            if (QDesktopServices::openUrl(folderUrl)) {
                qDebug() << "Folder opened successfully.";
            }
            else {
                qDebug() << "Failed to open folder.";
            }

            QFileInfo fileInfo(outputFileName);
            folderPath = fileInfo.absolutePath();
            folderUrl = QUrl::fromLocalFile(folderPath);

            //open the folder
            if (QDesktopServices::openUrl(folderUrl)) {
                qDebug() << "Folder opened successfully.";
            }
            else {
                qDebug() << "Failed to open folder.";
            }
        }
    }
}



void MainWindow::on_delivery_sort_clicked()
{
    QString columnName;

    // Check which radio button is selected for sorting
    if (ui->radioButton_sortNomLowHigh->isChecked())
        columnName = "nom";
    else if (ui->radioButton_NomTypeHighLow->isChecked())
        columnName = "nom DESC";
    else if (ui->radioButton_sortPrenomionLowHigh->isChecked())
        columnName = "prenom";
    else if (ui->radioButton_sortPrenomHighLow->isChecked())
        columnName = "prenom DESC";
    else if (ui->radioButton_sortNbreLowHigh->isChecked())
        columnName = "NOMBRE_DES_LIVRAISONS";
    else if (ui->radioButton_sortNbreHighLow->isChecked())
        columnName = "NOMBRE_DES_LIVRAISONS DESC";
    else if (ui->radioButton_sortSalaireLowHigh->isChecked())
        columnName = "salaire";
    else if (ui->radioButton_sortSalaireHighLow->isChecked())
        columnName = "salaire DESC";


    QSqlQuery query;
    query.prepare("SELECT * FROM DELIVERY ORDER BY " + columnName);

    if (query.exec())
    {
        // Assuming ui->clientTab is a QTableView, we need to set the model
        QStandardItemModel *model = new QStandardItemModel();
        model->setColumnCount(9);

        // Set header labels
        QStringList headers = {"id", "nom", "prenom", "cin", "adresse_email", "numero_de_telephone", "adresse", "nombre_des_livraisons", "salaire"};
        QStringList columnOrder = {"ID", "Name", "Family Name", "CIN", "E-mail", "Phone Number", "Adress", "Order Number", "Salary"};
        model->setHorizontalHeaderLabels(columnOrder);

        while (query.next())
        {
            QList<QStandardItem*> items;
            for (int col = 0; col < 9; ++col)
            {
                items.append(new QStandardItem(query.value(col).toString()));
            }
            model->appendRow(items);
        }

        ui->tableView_delivery->setModel(model);
    }
    else
    {
        qDebug() << "Failed to execute query:" << query.lastError().text();
    }
}



void MainWindow::on_delivery_search_textChanged(const QString &searchItem)
{
    QSqlQueryModel *model = new QSqlQueryModel(this);

    // Prepare the SQL query to search for clients based on searchItem
    QSqlQuery query;
    query.prepare("SELECT id, nom, prenom, cin, adresse_email, numero_de_telephone, adresse, nombre_des_livraisons, salaire FROM livreur WHERE nom LIKE :search OR prenom LIKE :search OR adresse_email LIKE :search  OR adresse LIKE :search OR cin LIKE :search");
    query.bindValue(":search", "%" + searchItem + "%"); // Use "%" for SQL pattern matching

    // Execute the query and set the model for the table view
    if (query.exec())
    {
        model->setQuery(query);
        ui->tableView_delivery->setModel(model);

        // Optional: Resize the columns to fit the content after filtering
        ui->tableView_delivery->resizeColumnsToContents();
    }
    else
    {
        qDebug() << "Failed to execute search query:" << query.lastError().text();
    }
}



void MainWindow::delivery_populateMainLocationComboBox()
{
    ui->delivery_locations->clear(); // Clear existing items in the combobox

    // Create a standard item model
    QStandardItemModel *model = new QStandardItemModel(this);

    // Add default item ("Choose description") without making it selectable
    QStandardItem *item = new QStandardItem("Choose Location");
    item->setSelectable(false);
    item->setEditable(false);
    model->appendRow(item);

    // Retrieve supplier pays from supplier_setupPays() and add them to the model
    QStringList location = {"Tunis", "Sousse", "Mahdia"};
    foreach (const QString &loc, location) {
        QStandardItem *payItem = new QStandardItem(loc);
        model->appendRow(payItem);
    }

    // Set the custom model as the combobox model
    ui->delivery_locations->setModel(model);
    ui->delivery_locations->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item
}



void MainWindow::on_tableView_delivery_clicked(const QModelIndex &index)
{
    QStandardItemModel* model = dynamic_cast<QStandardItemModel*>(ui->tableView_delivery->model());

    qDebug() << "waaaa";

    if (model && index.isValid()) {
        int row = index.row();
        qDebug() << "waaaa 2";
        int col;
        col = index.column(); // Get the clicked column index

        QMap <QString, QString> rowData; // Create a QMap to store the data
        int numColumns = model->columnCount();

        for (int col = 0; col < numColumns; ++col) {
            QStandardItem* item = model->item(row, col); // Corrected: use model->item()
            qDebug() << "waaaa 3";
            if (item) {
                QString columnName = model->horizontalHeaderItem(col)->text().toLower();
                rowData[columnName] = item->text();
            }
        }

        qDebug() << "=== New Map ===";
        for (auto it = rowData.constBegin(); it != rowData.constEnd(); ++it) {
            qDebug() << it.key() << ": " << it.value();
        }

        // Fill the data fields
        ui->edit_delivery_id -> setText(rowData["id"]);
        ui->edit_delivery_nom->setText(rowData["name"]);
        ui->edit_delivery_prenom->setText(rowData["family name"]);
        ui->edit_delivery_cin->setText(rowData["cin"]);
        ui->edit_delivery_email->setText(rowData["e-mail"]);
        ui->edit_delivery_numero->setText(rowData["numero de telephone"]);
        ui->edit_delivery_nbre->setText(rowData["nombre des livraisons"]);
        ui->edit_delivery_salaire->setText(rowData["salaire"]);
        ui->edit_delivery_adress->setText(rowData["adresse"]);
    }
}




//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################


/// ARDUINO SCENARIOS

/*
void MainWindow::reclamation_delivery_recherche(int id){

    QSqlQuery query;
    QString queryString = QString("SELECT COUNT(*) FROM reclamations WHERE id_livreur = :targetId");
    query.prepare(queryString);
    query.bindValue(":targetId", id);

    if (!query.exec()) {
        qDebug() << "Error: Unable to execute query";
    }

    // Fetch the result
    if (query.next()) {
        int count = query.value(0).toInt();
        ui->rec_Count->setText(QString::number(count));
        COMPORT->write(QString::number(count).toUtf8());
        COMPORT->flush();
    } else {
        qDebug() << "Error: Unable to fetch result";
    }

}


void MainWindow::reclamation_delivery_Read_Data() {

    if (COMPORT->isOpen()) {

        while (COMPORT->bytesAvailable()) {
            Data_From_SerialPort += COMPORT->readAll();
            if (Data_From_SerialPort.at(Data_From_SerialPort.length() - 1) == char(10)) {
                qDebug() << "no errore 4";
                Is_Data_Recevied = true;
            }
        }
        if (Is_Data_Recevied) {
            ui->textBrowser->append(Data_From_SerialPort);
            ardid=Data_From_SerialPort.toInt();
            qDebug()<<ardid;
            recherche(ardid);
            qDebug() << "Data From Serial Port Data From SerialPort : " << Data_From_SerialPort;
            Data_From_SerialPort = "";
            Is_Data_Recevied = false;
        }
    }
}

*/



void MainWindow::client_produit_readData()
{
    static QByteArray receivedData;  // Static variable to store partial messages

    // Read data from Arduino
    receivedData += ard.getserial()->readAll();

    if (receivedData.endsWith("\r\n")) {
        QString receivedString = QString::fromUtf8(receivedData).trimmed();
        qDebug() << "Complete Line: " << receivedString;

        if (receivedString.startsWith("1")) {
            // Process first menu

            // Split the received data into lines
            QStringList lines = receivedString.split("\r\n", QString::SkipEmptyParts);

            bool processingComplete;

            processingComplete = client_produit_processFirstMenu(lines);

            qDebug() << "Processing First Menu";

            if (processingComplete)
            {
                receivedData.clear();
            }
        }
        else if (receivedString.startsWith("2")) {
            // Process second menu

            // Split the received data into lines
            QStringList lines = receivedString.split("\r\n", QString::SkipEmptyParts);

            bool processingComplete;

            processingComplete = client_produit_processSecondMenu(lines);

            qDebug() << "Processing Second Menu";


            if (processingComplete)
            {
                receivedData.clear();
            }

        }
        else if (receivedString.startsWith("3")) {
            // Process third menu

            // Split the received data into lines
            QStringList lines = receivedString.split("\r\n", QString::SkipEmptyParts);

            bool processingComplete;

            processingComplete = client_produit_processThirdMenu(lines);

            qDebug() << "Processing Third Menu";


            if (processingComplete)
            {
                receivedData.clear();
            }

        }
        else if (receivedString.startsWith("4")) {
            // Process third menu

            // Split the received data into lines
            QStringList lines = receivedString.split("\r\n", QString::SkipEmptyParts);

            bool processingComplete;

            processingComplete = client_produit_processForthMenu(lines);

            qDebug() << "Processing Forth Menu";


            if (processingComplete)
            {
                receivedData.clear();
            }

        }

    }
}



bool MainWindow::client_produit_processFirstMenu(const QStringList& lines)
{
    // Assuming the CIN is in the second line
    if (lines.size() >= 2)
    {
        // Extract CIN from the message
        QString cinClient = lines[1];

        qDebug() << "CIN 1 : " << cinClient;

        // Check if the CIN exists
        if (client_produit_checkIfCINExists(cinClient))
        {

            QString date;

            if (lines.size() >= 3)
            {

                date = lines[2];

                QDate orderDate = QDate::fromString(date, "yyyy-MM-dd");

                if (client_produit_checkIfDateExists(orderDate))
                {
                    // Fetch billing information
                    client_produit_fetchBillingInformation(cinClient, orderDate);

                    return true;
                }

            }

        }
        else
        {
            qDebug() << "Client not found!";
            // Handle case when client doesn't exist
        }
    }
    else
    {
        qDebug() << "Invalid data format";
        // Handle invalid data format
    }
    return false;
}

bool MainWindow::client_produit_processSecondMenu(const QStringList& lines)
{
    if (lines.size() >= 2)
    {
        // Extract CIN from the message
        QString cinClient = lines[1];

        qDebug() << "CIN 2 : " << cinClient;

        // Check if the CIN exists
        if (client_produit_checkIfCINExists(cinClient))
        {
            // Fetch client products information
            client_produit_fetchClientProducts(cinClient);

            return true;
        }
        else
        {
            qDebug() << "Client not found!";
            // Handle case when client doesn't exist
        }
    }
    else
    {
        qDebug() << "Invalid data format";
        // Handle invalid data format
    }

    return false;

}

bool MainWindow::client_produit_processThirdMenu(const QStringList& lines)
{
    // Assuming the CIN is in the second line
    if (lines.size() >= 2)
    {
        // Extract CIN from the message
        QString cinClient = lines[1];

        qDebug() << "CIN 3 : " << cinClient;

        // Check if the CIN exists
        if (client_produit_checkIfCINExists(cinClient))
        {
            int orderNumber = 0;

            // Check for sub-menu data
            if (lines.size() >= 3)
            {
                // Extract menu from the message
                QString menuNb = lines[2];

                qDebug() << "Received 3.1/3.2 : " << menuNb;

                if (menuNb == "1")
                {
                    orderNumber = 1;
                }
                else if (menuNb == "2")
                {
                    orderNumber = -1;
                }

                qDebug() << "order number : " << orderNumber;

                client_produit_updateOrderClient(cinClient, orderNumber);

                return true;
            }


        }
        else
        {
            qDebug() << "Client not found!";
            // Handle case when client doesn't exist
        }
    }
    else
    {
        qDebug() << "Invalid data format";
        // Handle invalid data format
    }
    return false;
}

bool MainWindow::client_produit_processForthMenu(const QStringList& lines)
{
    if (lines.size() >= 2)
    {
        // Extract product code from the message
        QString productCode = lines[1];

        qDebug() << "Product Code: " << productCode;

        // Check if the product code exists
        if (client_produit_checkIfProductExists(productCode))
        {

            // Check for sub-menu data
            if (lines.size() >= 3)
            {
                // Extract menu from the message
                QString menuNb = lines[2];

                qDebug() << "Received 4.1/4.2 : " << menuNb;

                if (menuNb == "1")
                {
                    if (lines.size() >= 4)
                    {
                        // Extract menu from the message
                        QString quantityLine = lines[3];

                        qDebug() << "quantity 0 : " << quantityLine;

                        int quantity = quantityLine.toInt();

                        int sous_menu = menuNb.toInt();

                        if (quantity >= 0)
                        {
                            // Update product quantity
                            client_produit_updateProductQuantity(productCode, quantity, sous_menu);
                        }
                        else
                        {
                            qDebug() << "invalid quantity!";
                        }

                        qDebug() << "quantity 1 : " << quantity;

                        return true;

                    }

                }
                else if (menuNb == "2")
                {
                    if (lines.size() >= 4)
                    {
                        // Extract menu from the message
                        QString quantityLine = lines[3];

                        qDebug() << "quantity 0 : " << quantityLine;

                        int quantity = quantityLine.toInt();

                        int sous_menu = menuNb.toInt();

                        if (quantity >= 0)
                        {
                            // Update product quantity
                            client_produit_updateProductQuantity(productCode, quantity, sous_menu);
                        }
                        else
                        {
                            qDebug() << "invalid quantity!";
                        }

                        qDebug() << "quantity 1 : " << quantity;

                        return true;

                    }

                }
            }
        }
        else
        {
            qDebug() << "Product not found!";
            // Handle case when product doesn't exist
        }
    }
    else
    {
        qDebug() << "Invalid data format";
        // Handle invalid data format
    }

    return false;

}




bool MainWindow::client_produit_checkIfDateExists(const QDate& orderDate)
{
    // Query to check if the given date exists in the database
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM facture WHERE order_date = :order_date");
    query.bindValue(":order_date", orderDate);

    if (query.exec() && query.next())
    {
        int count = query.value(0).toInt();
        return count > 0;
    }
    else
    {
        qDebug() << "Error checking date existence:" << query.lastError().text();
        return false;
    }
}


bool MainWindow::client_produit_checkIfCINExists(const QString& cinClient)
{
    // Query to check if the CIN exists in the database
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM client WHERE cin = :cin");
    query.bindValue(":cin", cinClient);

    if (query.exec() && query.next())
    {
        int count = query.value(0).toInt();
        return count > 0;
    }
    else
    {
        qDebug() << "Error checking CIN existence:" << query.lastError().text();
        return false;
    }
}


bool MainWindow::client_produit_checkIfProductExists(const QString& productCode)
{
    // Query to check if the product code exists in the database
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM products WHERE code = :code");
    query.bindValue(":code", productCode);

    if (query.exec() && query.next())
    {
        int count = query.value(0).toInt();
        return count > 0;
    }
    else
    {
        qDebug() << "Error checking product existence:" << query.lastError().text();
        return false;
    }
}


void MainWindow::client_produit_fetchBillingInformation(const QString& cinClient, const QDate& orderDate)
{
    // Query to get billing information from the database based on CIN and order date
    QSqlQuery query;
    query.prepare("SELECT name_client, name_products, total_price FROM facture WHERE cin_client = :cin_client AND order_date = :order_date");
    query.bindValue(":cin_client", cinClient);
    query.bindValue(":order_date", orderDate);

    if (query.exec() && query.next())
    {
        QString client = query.value("name_client").toString();
        QString products = query.value("name_products").toString();
        double totalPrice = query.value("total_price").toDouble();

        // Prepare billing information to send to Arduino
        QString billingInfo = QString("%1,%2,%3\n").arg(client, products, QString::number(totalPrice));

        // Send billing information to Arduino
        ard.write_to_arduino(billingInfo.toUtf8());
    }
    else
    {
        qDebug() << "Error fetching billing information:" << query.lastError().text();
    }
}

void MainWindow::client_produit_fetchClientProducts(QString cinClient)
{
    // Query to get billing information from the database
    QSqlQuery query;
    query.prepare("SELECT client, produit FROM sousfact where client = :client");
    query.bindValue(":client", cinClient);

    QString fullName;

    qDebug() << "*** jwk bhy ***";

    // Query to get client details
    QSqlQuery query1;
    query1.prepare("SELECT nom FROM client WHERE cin = :cin");
    query1.bindValue(":cin", cinClient);

    if (query1.exec() && query1.next())
    {
        QString clientName = query1.value("nom").toString();

        if (query.exec())
        {
            while(query.next())
            {
                QString codeProducts = query.value("produit").toString();

                // Query to get product details
                QSqlQuery query2;
                query2.prepare("SELECT name FROM products WHERE code = :code");
                query2.bindValue(":code", codeProducts);

                if (query2.exec() && query2.next())
                {
                    QString nameProducts = query2.value("name").toString();
                    fullName = fullName + " " + nameProducts;
                }
                else
                {
                    qDebug() << "Error fetching product details:" << query2.lastError().text();
                }
            }


        }
        else
        {
            qDebug() << "Error fetching billing information:" << query.lastError().text();
        }


        // Prepare billing information to send to Arduino
        QString clientProd = QString("%1,%2\n").arg(clientName, fullName);

        // Send billing information to Arduino
        ard.write_to_arduino(clientProd.toUtf8());

    }
    else
    {
        qDebug() << "Error fetching client details:" << query1.lastError().text();
    }
}


void MainWindow::client_produit_updateOrderClient(QString cinClient, int adjustment)
{
    // Query to get and update order number for the specified client
    QSqlQuery query;
    query.prepare("SELECT order_number FROM client WHERE cin = :cin");
    query.bindValue(":cin", cinClient);

    if (query.exec() && query.next())
    {
        int currentOrderNumber = query.value("order_number").toInt();
        int newOrderNumber = currentOrderNumber + adjustment;

        // Update order number in the database
        QSqlQuery updateQuery;
        updateQuery.prepare("UPDATE client SET order_number = :order_number WHERE cin = :cin");
        updateQuery.bindValue(":order_number", newOrderNumber);
        updateQuery.bindValue(":cin", cinClient);

        if (updateQuery.exec())
        {
            qDebug() << "Order number updated successfully!";

            QMessageBox::information(this, "client order number", "cin: " + cinClient + "\n" + "order number: " + QString::number(newOrderNumber));

            // Prepare billing information to send to Arduino
            QString clientUpdate = QString("%1,%2\n").arg(cinClient, QString::number(newOrderNumber));

            // Send billing information to Arduino
            ard.write_to_arduino(clientUpdate.toUtf8());

        }
        else
        {
            qDebug() << "Error updating order number:" << updateQuery.lastError().text();
        }
    }
    else
    {
        qDebug() << "Error fetching order number:" << query.lastError().text();
    }
}


void MainWindow::client_produit_updateProductQuantity(const QString& productCode, int quantity, int sous_menu)
{
    // Fetch the current quantity from the database
    QSqlQuery selectQuery;
    selectQuery.prepare("SELECT quantite FROM products WHERE code = :code");
    selectQuery.bindValue(":code", productCode);

    if (selectQuery.exec() && selectQuery.next())
    {
        int currentQuantity = selectQuery.value("quantite").toInt();

        int newQuantity = currentQuantity;

        // Check if the current quantity is sufficient
        if (currentQuantity >= quantity)
        {

            if(sous_menu == 1)
            {
                // Calculate the new quantity
                newQuantity = currentQuantity + quantity;
            }
            else if(sous_menu == 2)
            {
                // Calculate the new quantity
                newQuantity = currentQuantity - quantity;
            }

            // Update product quantity in the database
            QSqlQuery updateQuery;
            updateQuery.prepare("UPDATE products SET quantite = :quantite WHERE code = :code");
            updateQuery.bindValue(":quantite", newQuantity);
            updateQuery.bindValue(":code", productCode);

            if (updateQuery.exec())
            {
                qDebug() << "Product quantity updated successfully!";

                db->product_readDbandDisplayTable();

                // Prepare billing information to send to Arduino
                QString productUpdate = QString("%1,%2\n").arg(productCode, QString::number(newQuantity));

                // Send billing information to Arduino
                ard.write_to_arduino(productUpdate.toUtf8());
            }
            else
            {
                qDebug() << "Error updating product quantity:" << updateQuery.lastError().text();
            }
        }
        else
        {
            qDebug() << "Insufficient quantity in stock!";
        }
    }
    else
    {
        qDebug() << "Error fetching current product quantity:" << selectQuery.lastError().text();
    }
}




//###################################################################################################################
//###################################################################################################################
//###################################################################################################################
//###################################################################################################################


/// EMPLOYEE MANAGEMENT

void MainWindow::employee_populateMainFunctionComboBox()
{
    ui->employee_function->clear(); // Clear existing items in the combobox

    // Create a standard item model
    QStandardItemModel *model = new QStandardItemModel(this);

    // Add default item ("Choose description") without making it selectable
    QStandardItem *item = new QStandardItem("Choose Function");
    item->setSelectable(false);
    item->setEditable(false);
    model->appendRow(item);

    // Retrieve supplier pays from supplier_setupPays() and add them to the model
    QStringList function = {"Admin", "Client Manager", "Product Manager"};
    foreach (const QString &func, function) {
        QStandardItem *payItem = new QStandardItem(func);
        model->appendRow(payItem);
    }

    // Set the custom model as the combobox model
    ui->employee_function->setModel(model);
    ui->employee_function->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item
}



void MainWindow::employee_populateEditFunctionComboBox(const QString& regionFromDB)
{
    ui->edit_employee_function->clear(); // Clear existing items in the combobox

    // Create a standard item model
    QStandardItemModel *model = new QStandardItemModel(this);

    // Add default item ("Choose Region") without making it selectable
    QStandardItem *defaultItem = new QStandardItem("Choose Function");
    defaultItem->setSelectable(false);
    defaultItem->setEditable(false);
    model->appendRow(defaultItem);

    // Retrieve supplier pays from supplier_setupPays() and add them to the model
    QStringList function = {"Admin", "Client Manager", "Product Manager"};
    foreach (const QString &func, function) {
        QStandardItem *payItem = new QStandardItem(func);
        model->appendRow(payItem);
    }

    // Find the index of the regionFromDB in the pays list
    int index = function.indexOf(regionFromDB);

    // Set the custom model as the combobox model
    ui->edit_employee_function->setModel(model);

    // If regionFromDB is not "DEFAULT," set it as the view default item
    if (index != -1 && regionFromDB != "DEFAULT") {
        ui->edit_employee_function->view()->setCurrentIndex(model->index(index + 1, 0)); // +1 to account for the default item
    } else {
        ui->edit_employee_function->view()->setCurrentIndex(model->index(0, 0)); // Set default item as view item
    }
}




/// LOGIN

void MainWindow::on_login_password_eye_clicked()
{
    if (ui->password_login_inp->echoMode() == QLineEdit::Password)
    {
        ui->password_login_inp->setEchoMode(QLineEdit::Normal);
        ui->login_password_eye->setIcon(QIcon("://icons/show.ico")); // Replace with your open eye icon path
    }
    else
    {
        ui->password_login_inp->setEchoMode(QLineEdit::Password);
        ui->login_password_eye->setIcon(QIcon("://icons/hide.ico")); // Replace with your closed eye icon path
    }

}



void MainWindow::login()
{

    QList<QMap<QString, QString>> data = db -> searchData("EMPLOYEE", "email", ui->email_login_inp->text());

    for (const QMap<QString, QString>& dataMap : data) {
        qDebug() << "=== New Map ===";
        for (auto it = dataMap.constBegin(); it != dataMap.constEnd(); ++it) {
            qDebug() << it.key() << ": " << it.value();
        }
    }

    if(data.empty())
    {
        qDebug() << "Email not found !" ;
    }
    else{

        QString currentPwd = data[0]["pwd"];
        QString currentMail = data[0]["email"];
        QString post = data[0]["function"];

        if(currentPwd != ui->password_login_inp->text())
        {
            qDebug() << "Wrong Password !" ;
        }
        else{

            if(post == "Admin")
            {
                ui->login_btn_1->setDisabled(true);
                ui->login_btn_2->setDisabled(true);

                ui->stackedWidget_menu->setCurrentIndex(1);
                ui->stackedWidget_employee->setCurrentIndex(0);

                ui->employee_btn_1->setDisabled(false);
                ui->employee_btn_2->setDisabled(false);

                ui->supplier_btn_1->setDisabled(false);
                ui->supplier_btn_2->setDisabled(false);

                ui->product_btn_1->setDisabled(false);
                ui->product_btn_2->setDisabled(false);

                ui->client_btn_1->setDisabled(false);
                ui->client_btn_2->setDisabled(false);

                ui->delivery_btn_1->setDisabled(false);
                ui->delivery_btn_2->setDisabled(false);

                ui->reclamation_btn_1->setDisabled(false);
                ui->reclamation_btn_2->setDisabled(false);

                ui->email_login_inp->clear();
                ui->password_login_inp->clear();

            }
            else if(post == "Client Manager")
            {

                ui->login_btn_1->setDisabled(true);
                ui->login_btn_2->setDisabled(true);

                ui->stackedWidget_menu->setCurrentIndex(4);
                ui->stackedWidget_client->setCurrentIndex(0);

                ui->client_btn_1->setDisabled(false);
                ui->client_btn_2->setDisabled(false);

                ui->reclamation_btn_1->setDisabled(false);
                ui->reclamation_btn_2->setDisabled(false);

                //ui->client_btn_2->setFocus();

                ui->email_login_inp->clear();
                ui->password_login_inp->clear();

            }
            else if(post == "Product Manager")
            {
                ui->login_btn_1->setDisabled(true);
                ui->login_btn_2->setDisabled(true);

                ui->stackedWidget_menu->setCurrentIndex(3);
                ui->stackedWidget_product->setCurrentIndex(0);

                ui->product_btn_1->setDisabled(false);
                ui->product_btn_2->setDisabled(false);

                ui->supplier_btn_1->setDisabled(false);
                ui->supplier_btn_2->setDisabled(false);

                ui->email_login_inp->clear();
                ui->password_login_inp->clear();
            }

            ui->logout_btn->setDisabled(false);
        }
    }
}



void MainWindow::DisableAllButtons()
{
    ui->login_btn_1->setDisabled(false);
    ui->login_btn_2->setDisabled(false);

    ui->employee_btn_1->setDisabled(true);
    ui->employee_btn_2->setDisabled(true);

    ui->supplier_btn_1->setDisabled(true);
    ui->supplier_btn_2->setDisabled(true);

    ui->product_btn_1->setDisabled(true);
    ui->product_btn_2->setDisabled(true);

    ui->client_btn_1->setDisabled(true);
    ui->client_btn_2->setDisabled(true);

    ui->delivery_btn_1->setDisabled(true);
    ui->delivery_btn_2->setDisabled(true);

    ui->reclamation_btn_1->setDisabled(true);
    ui->reclamation_btn_2->setDisabled(true);

    ui->logout_btn->setDisabled(true);
}



void MainWindow::on_login_login_btn_clicked()
{
    login();
}



void MainWindow::on_logout_btn_clicked()
{
    DisableAllButtons();

    ui->login_btn_1->setDisabled(false);
    ui->login_btn_2->setDisabled(false);

    ui->stackedWidget_menu->setCurrentIndex(0);
}









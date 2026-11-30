#include "mainwidget.h"
#include "ui_mainwidget.h"

MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainWidget)
{
    ui->setupUi(this);

    pTab1SocketClient = new Tab1SocketClient(ui->pTab1);
    ui->pTab1->setLayout(pTab1SocketClient->layout());

    pTab2SensorChart = new Tab2SensorChart(ui->pTab2);
    ui->pTab2->setLayout(pTab2SensorChart->layout());

    pTab3SensorDatabase = new Tab3SensorDatabase(ui->pTab3);
    ui->pTab3->setLayout(pTab3SensorDatabase->layout());

    connect(pTab1SocketClient, SIGNAL(tab2RecvDataSig(QStringList)), pTab2SensorChart, SLOT(tab2RecvDataSlot(QStringList)));
    connect(pTab1SocketClient, SIGNAL(tab3RecvDataSig(QStringList)), pTab3SensorDatabase, SLOT(tab3RecvDataSlot(QStringList)));
}

MainWidget::~MainWidget()
{
    delete ui;
}

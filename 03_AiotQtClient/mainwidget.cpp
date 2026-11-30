#include "mainwidget.h"
#include "ui_mainwidget.h"

MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainWidget)
{
    ui->setupUi(this);

    pTab1DeviceControl = new Tab1DeviceControl(ui->pTab1);
    ui->pTab1->setLayout(pTab1DeviceControl->layout());

    pTab2SocketClient = new  Tab2SocketClient(ui->pTab2);
    ui->pTab2->setLayout(pTab2SocketClient->layout());

    pTab3ControlPannel = new Tab3ControlPannel(ui->pTab3);
    ui->pTab3->setLayout(pTab3ControlPannel->layout());

    pTab4SensorChart = new Tab4SensorChart(ui->pTab4);
    ui->pTab4->setLayout(pTab4SensorChart->layout());

    pTab5SensorDatabase = new Tab5SensorDatabase(ui->pTab5);
    ui->pTab5->setLayout(pTab5SensorDatabase->layout());

    pTab6WebCamera = new Tab6WebCamera(ui->pTab6);
    ui->pTab6->setLayout(pTab6WebCamera->layout());

    pTab7CamOpencv = new Tab7CamOpencv(ui->pTab7);
    ui->pTab7->setLayout(pTab7CamOpencv->layout());

    ui->pTabWidget->setCurrentIndex(6);

    connect(pTab2SocketClient, SIGNAL(ledWriteSig(int)), pTab1DeviceControl->getpDialLed(),SLOT(setValue(int)));
    connect(pTab1DeviceControl, SIGNAL(socketWriteDataSig(QString)),pTab2SocketClient->getpSocketClient(), SLOT(socketWriteDataSlot(QString)));
    connect(pTab3ControlPannel, SIGNAL(socketSendDataSig(QString)),pTab2SocketClient->getpSocketClient(), SLOT(socketWriteDataSlot(QString)));
    connect(pTab2SocketClient, SIGNAL(tab3RecvDataSig(QStringList)),pTab3ControlPannel, SLOT(tab3RecvDataSlot(QStringList)));
    connect(pTab2SocketClient, SIGNAL(tab4RecvDataSig(QStringList)),pTab4SensorChart, SLOT(tab4RecvDataSlot(QStringList)));
    connect(pTab2SocketClient, SIGNAL(tab5RecvDataSig(QStringList)),pTab5SensorDatabase, SLOT(tab5RecvDataSlot(QStringList)));
    connect(pTab2SocketClient, SIGNAL(tab6RecvDataSig(QStringList)),pTab6WebCamera, SLOT(tab6RecvDataSlot(QStringList)));
    connect(pTab7CamOpencv->getpWebCamThread(), SIGNAL(socketSendDataSig(QString)), pTab2SocketClient->getpSocketClient(), SLOT(socketWriteDataSlot(QString)));


}

MainWidget::~MainWidget()
{
    delete ui;
}

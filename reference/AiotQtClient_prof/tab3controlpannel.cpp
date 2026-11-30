#include "tab3controlpannel.h"
#include "ui_tab3controlpannel.h"

Tab3ControlPannel::Tab3ControlPannel(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Tab3ControlPannel)
{
    ui->setupUi(this);
    vpalettOn.setColor(ui->pPBLamp->backgroundRole(), QColor(255,0,0));   //Red
    vpalettOff.setColor(ui->pPBLamp->backgroundRole(), QColor(0,0,255));   //blue
    ui->pPBLamp->setPalette(vpalettOff);
    ui->pPBPlug->setPalette(vpalettOff);
}

Tab3ControlPannel::~Tab3ControlPannel()
{
    delete ui;
}

void Tab3ControlPannel::on_pPBLamp_clicked(bool checked)
{
    if(checked) {
        ui->pPBLamp->setChecked(false);
        emit socketSendDataSig("[HM_CON]LAMPON");

    } else {
        ui->pPBLamp->setChecked(true);
        emit socketSendDataSig("[HM_CON]LAMPOFF");
    }
}


void Tab3ControlPannel::on_pPBPlug_clicked(bool checked)
{
    if(checked) {
        ui->pPBPlug->setChecked(false);
        emit socketSendDataSig("[KSH_ARD]PLUGON");

    } else {
        ui->pPBPlug->setChecked(true);
        emit socketSendDataSig("[KSH_ARD]PLUGOFF");
    }
}
void Tab3ControlPannel::tab3RecvDataSlot(QStringList strList)
{
    if(strList[2] == "LAMPON") {
        ui->pPBLamp->setChecked(true);
        ui->pPBLamp->setPalette(vpalettOn);
    } else if(strList[2] == "LAMPOFF"){
        ui->pPBLamp->setChecked(false);
        ui->pPBLamp->setPalette(vpalettOff);
    }
    else if(strList[2] == "PLUGON") {
        ui->pPBPlug->setChecked(true);
        ui->pPBPlug->setPalette(vpalettOn);
    } else if(strList[2] == "PLUGOFF"){
        ui->pPBPlug->setChecked(false);
        ui->pPBPlug->setPalette(vpalettOff);
    }
}

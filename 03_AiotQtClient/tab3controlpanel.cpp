#include "tab3controlpanel.h"
#include "ui_tab3controlpanel.h"

Tab3ControlPanel::Tab3ControlPanel(QWidget *parent, Tab2SocketClient *pTab2SocketClient)
    : QWidget(parent)
    , ui(new Ui::Tab3ControlPanel)
    , pTab2SocketClient(pTab2SocketClient)
{
    ui->setupUi(this);
}

Tab3ControlPanel::~Tab3ControlPanel()
{
    delete ui;
}

void Tab3ControlPanel::on_pPBLamp_clicked(bool checked)
{
    if(checked){
        pTab2SocketClient->getpSocketClient()->socketWriteDataSlot("[HSR_LIN]LAMPON");
    }else{
        pTab2SocketClient->getpSocketClient()->socketWriteDataSlot("[HSR_LIN]LAMPOFF");
    }
}

void Tab3ControlPanel::on_pPBPlug_clicked(bool checked)
{
}

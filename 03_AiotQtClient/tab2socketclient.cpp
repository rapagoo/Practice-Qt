#include "tab2socketclient.h"
#include "ui_tab2socketclient.h"

Tab2SocketClient::Tab2SocketClient(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Tab2SocketClient)
{
    ui->setupUi(this);
    pSocketClient = new SocketClient(this);
    pKeyboard = new Keyboard();
    ui->pPBSend->setEnabled(false);
    connect(pSocketClient, SIGNAL(socketRecvDataSig(QString)), this, SLOT(updateRecvDataSlot(QString)));
}

Tab2SocketClient::~Tab2SocketClient()
{
    delete ui;
}

void Tab2SocketClient::on_pPBRecvDataClear_clicked()
{
    ui->pTERecvData->clear();
}
void Tab2SocketClient::on_pPBServerConnect_clicked(bool checked)
{
    bool bFlag;
    if(checked)
    {
        pSocketClient->connectToServerSlot(bFlag);
        if(bFlag)
        {
            ui->pPBServerConnect->setText("서버 해제");
            ui->pPBSend->setEnabled(true);
        }
    }
    else
    {
        pSocketClient->socketClosedServerSlot();
        ui->pPBServerConnect->setText("서버 연결");
        ui->pPBSend->setEnabled(false);
    }
}

void Tab2SocketClient::on_pPBSend_clicked()
{
    QString strRecvId = ui->pLERecvId->text();
    QString strSendData = ui->pLESendMsg->text();
    if(strRecvId.isEmpty())
        strSendData = "[ALLMSG]" + strSendData;
    else
        strSendData = "[" + strRecvId + "]" + strSendData;
    pSocketClient->socketWriteDataSlot(strSendData);
    ui->pLESendMsg->clear();
}

 void Tab2SocketClient::updateRecvDataSlot(QString strRecvData)
{
    strRecvData.chop(1);        //'\n' remove
    QTime vQTime = QTime::currentTime();
    QString strTime = vQTime.toString() + " " + strRecvData;
    ui->pTERecvData->append(strTime);

    //[KSH_QT]LED@0xff
    strRecvData.replace("[","@");
    strRecvData.replace("]","@");
    //@KSH_QT@LED@0xff
    QStringList strList = strRecvData.split("@");
    //strList[0] = ""
    //strList[1] = "KSH_QT"
    //strList[2] = "LED"
    //strList[3] = "0xff"
    if(strList[2].compare("LED") == 0)
    {
        bool bFlag;
        int ledNo = strList[3].toInt(&bFlag, 16);
        if(bFlag)
            emit ledWriteSig(ledNo);
    } else if(strList[2].indexOf("LAMP") != -1 || strList[2].indexOf("PLUG") != -1) {         //[KSH_QT]LAMPON
        emit tab3RecvDataSig(strList);
    } else if(strList[2].indexOf("SENSOR") != -1) {         //[KSH_QT]SENSOR@50@40@30
        emit tab4RecvDataSig(strList);
        emit tab5RecvDataSig(strList);
    } else if(strList[2].indexOf("SNAPSHOT") != -1) {
        emit tab6RecvDataSig(strList);
    }

}
void Tab2SocketClient::on_pLERecvId_selectionChanged()
{
    QLineEdit *pQLineEdit = (QLineEdit *)sender();
    pKeyboard->setLineEdit(pQLineEdit);
    pKeyboard->show();
}


void Tab2SocketClient::on_pLESendMsg_selectionChanged()
{
    QLineEdit *pQLineEdit = (QLineEdit *)sender();
    pKeyboard->setLineEdit(pQLineEdit);
    pKeyboard->show();
}

SocketClient *Tab2SocketClient::getpSocketClient()
{
    return pSocketClient;
}

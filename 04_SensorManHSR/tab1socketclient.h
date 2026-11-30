#ifndef TAB1SOCKETCLIENT_H
#define TAB1SOCKETCLIENT_H

#include <QWidget>
#include <socketclient.h>
#include <QTime>
#include <QTextEdit>
#include <QLineEdit>
#include <keyboard.h>

namespace Ui {
class Tab1SocketClient;
}

class Tab1SocketClient : public QWidget
{
    Q_OBJECT

public:
    explicit Tab1SocketClient(QWidget *parent = nullptr);
    ~Tab1SocketClient();
    SocketClient *getpSocketClient();

private slots:
    void on_pPBRecvDataClear_clicked();
    void on_pPBServerConnect_clicked(bool checked);
    void on_pPBSend_clicked();
    void updateRecvDataSlot(QString);

    void on_pLERecvId_selectionChanged();

    void on_pLESendMsg_selectionChanged();

private:
    Ui::Tab1SocketClient *ui;
    SocketClient *pSocketClient;
    Keyboard *pKeyboard;

signals:
    void ledWriteSig(int);
    void tab2RecvDataSig(QStringList);
    void tab3RecvDataSig(QStringList);
};

#endif // TAB1SOCKETCLIENT_H

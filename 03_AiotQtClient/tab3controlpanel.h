#ifndef TAB3CONTROLPANEL_H
#define TAB3CONTROLPANEL_H

#include <QWidget>
#include <tab2socketclient.h>

namespace Ui {
class Tab3ControlPanel;
}

class Tab3ControlPanel : public QWidget
{
    Q_OBJECT

public:
    explicit Tab3ControlPanel(QWidget *parent, Tab2SocketClient *pTab2SocketClient);
    ~Tab3ControlPanel();

private slots:
    void on_pPBLamp_clicked(bool checked);
    void on_pPBPlug_clicked(bool checked);

private:
    Ui::Tab3ControlPanel *ui;
    Tab2SocketClient *pTab2SocketClient;
};

#endif // TAB3CONTROLPANEL_H

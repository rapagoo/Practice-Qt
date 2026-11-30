#ifndef TAB1DEVICECONTROL_H
#define TAB1DEVICECONTROL_H

#include <QWidget>
#include <keyled.h>
#include <QTimer>
#include <QCheckBox>
#include <QButtonGroup>
#include <QDial>

namespace Ui {
class Tab1DeviceControl;
}

class Tab1DeviceControl : public QWidget
{
    Q_OBJECT

public:
    explicit Tab1DeviceControl(QWidget *parent = nullptr);
    ~Tab1DeviceControl();
    QDial *getpDialLed();
private slots:
    void on_pPBTimerStart_clicked(bool checked);
    void updateDialValueSlot();
    void on_pCBTimerValue_currentTextChanged(const QString &arg1);
    void on_pPBQuit_clicked();
    void updateCheckBoxSlot(int);
    void updateCheckBoxMouseSlot(int);

    void on_pPBLedClear_clicked();

    void on_pPBKeyClear_clicked();

private:
    Ui::Tab1DeviceControl *ui;
    KeyLed *pKeyLed;
    QTimer *pQTimer;
    QButtonGroup *pQButtonGroup;
    QCheckBox *pQCheckBox[8];
    int keyCount;
    unsigned char lcdData;

signals:
    void socketWriteDataSig(QString);

};
#endif // TAB1DEVICECONTROL_H

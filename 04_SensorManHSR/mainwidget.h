#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>
#include <tab1socketclient.h>
#include <tab2sensorchart.h>
#include <tab3sensordatabase.h>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWidget;
}
QT_END_NAMESPACE

class MainWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MainWidget(QWidget *parent = nullptr);
    ~MainWidget() override;

private:
    Ui::MainWidget *ui;
    Tab1SocketClient *pTab1SocketClient;
    Tab2SensorChart *pTab2SensorChart;
    Tab3SensorDatabase *pTab3SensorDatabase;
};
#endif // MAINWIDGET_H

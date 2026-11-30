#ifndef TAB2SENSORCHART_H
#define TAB2SENSORCHART_H

#include <QWidget>
#include <QDate>
#include <QTime>
#include <QDebug>
#if QT_VERSION >= QT_VERSION_CHECK(6,0,0)
    #include <QChartView>
    #include <QLineSeries>
    #include <QDateTimeAxis>
    #include <QValueAxis>
#else
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QDateTimeAxis>
#include <QtCharts/QValueAxis>
QT_CHARTS_USE_NAMESPACE
#endif

namespace Ui {
class Tab2SensorChart;
}

class Tab2SensorChart : public QWidget
{
    Q_OBJECT

public:
    explicit Tab2SensorChart(QWidget *parent = nullptr);
    ~Tab2SensorChart();
    void updateLastDateTime(bool);
private:
    Ui::Tab2SensorChart *ui;
    QChart *pQChart;
    QLineSeries *pIlluLine;
    QLineSeries *pTempLine;
    QLineSeries *pHumiLine;
    QChartView *pQChartView;
    QDateTimeAxis *pQDateTimeAxis;
    QDateTime firstDateTime;
    QDateTime lastDateTime;

public slots:
    void tab2RecvDataSlot(QStringList);
private slots:
    void on_pPBChartClear_clicked();
};

#endif // TAB2SENSORCHART_H

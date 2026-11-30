#ifndef TAB3SENSORDATABASE_H
#define TAB3SENSORDATABASE_H

#include <QWidget>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QWidget>
#include <QDateTime>
#include <QDateTimeAxis>
#include <QValueAxis>
#include <QDate>
#include <QTime>
#include <QDebug>
#if QT_VERSION >= QT_VERSION_CHECK(6,0,0)
    #include <QChartView>
    #include <QLineSeries>
    #include <QDateTimeAxis>
    #include <QValueAxis>
#else
    #include <QtCharts/QChartView>
    #include <QtCharts/QChart>
    #include <QtCharts/QLineSeries>
    #include <QtCharts/QDateTimeAxis>
    #include <QtCharts/QValueAxis>
    QT_CHARTS_USE_NAMESPACE
#endif
/*
#include <QChartView>
#include <QLineSeries>
#include <QDateTimeAxis>
#include <QDate>
#include <QTime>
#include <QDebug>
*/

namespace Ui {
class Tab3SensorDatabase;
}

class Tab3SensorDatabase : public QWidget
{
    Q_OBJECT

public:
    explicit Tab3SensorDatabase(QWidget *parent = nullptr);
    ~Tab3SensorDatabase();
    void updateLastDateTimeSql(bool);

private:
    Ui::Tab3SensorDatabase *ui;
    QSqlDatabase qSqlDatabase;

    QLineSeries *illuLine;
    QLineSeries *tempLine;
    QLineSeries *humiLine;
    QChart *pQChart;
    QChartView *pQChartView;
    QDateTimeAxis *pQDateTimeAxis;
    QDateTime   firstDateTime;
    QDateTime   lastDateTime;

private slots:
    void tab3RecvDataSlot(QStringList strList);
    void on_pPBDbSearch_clicked();
    void on_pPBDbDelete_clicked();

};

#endif // TAB3SENSORDATABASE_H

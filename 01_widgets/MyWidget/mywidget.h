#ifndef __WIDGET_H__
#define __WIDGET_H__
#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QLabel>

class MyWidget : public QWidget {
	Q_OBJECT
public:
	MyWidget(QWidget* parent = nullptr);
	~MyWidget();
private:
	QLabel *pQLabel;
	QPushButton *pQPushButton;

private slots:
//	void myQuit();
	void myQuit(bool);

signals:
	void mySignal();
};

#endif

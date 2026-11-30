#include "mywidget.h"
MyWidget::MyWidget(QWidget* parent) : QWidget(parent)
{
	resize(500, 300);
	move(200, 200);

	pQLabel = new QLabel("Hello Qt", this);
	pQLabel->resize(100, 200);
	pQLabel->show();

	pQPushButton = new QPushButton("button", this);
	pQPushButton->move(0, 150);
	pQPushButton->setCheckable(true);
	pQPushButton->show();
//	connect(pQPushButton, SIGNAL(clicked()), qApp, SLOT(quit()));
//	connect(pQPushButton, SIGNAL(clicked()), this, SLOT(myQuit()));
	connect(pQPushButton, SIGNAL(toggled(bool)), this, SLOT(myQuit(bool)));
	connect(this, SIGNAL(mySignal()), qApp, SLOT(quit()));
}
void MyWidget::myQuit(bool bCheck)
{
	if (bCheck)
		pQLabel->setText("button ON");
	else
		pQLabel->setText("button OFF");

	qDebug() << "myQuit() called";
	//qApp->quit();
	//emit mySignal();
}
MyWidget::~MyWidget()
{

}

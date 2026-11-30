#include <QApplication>
#include "mywidget.h"
int main(int argc, char* argv[])
{
	QApplication app(argc, argv);

	MyWidget* pMyWidget = new MyWidget();
	pMyWidget->show();

//	QObject::connect(pQPushButton, SIGNAL(clicked()), &app, SLOT(quit()));
	return app.exec();
}

#include <QApplication>
#include <QLabel>
#include <QPushButton>
int main(int argc, char* argv[])
{
	QApplication app(argc, argv);
/*
	QLabel *pQLabel = new QLabel("Hello Qt", 0);
	pQLabel->resize(500,100);
	pQLabel->move(500,500);
	pQLabel->show();
*/
	
	QPushButton* pQPushButton = new QPushButton("button", 0);
	pQPushButton->move(200, 100);
	pQPushButton->show();

	QObject::connect(pQPushButton, SIGNAL(clicked()), &app, SLOT(quit()));
	return app.exec();
}

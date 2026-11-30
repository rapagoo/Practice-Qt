#include "mywidget.h"
#include "ui_mywidget.h"

MyWidget::MyWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MyWidget)
{
    ui->setupUi(this);
    QVBoxLayout *cams[4] = { ui->cam0, ui->cam1, ui->cam2, ui->cam3 };
    for (int i = 0; i < 4; i++) {
        pQWebEngineView[i] = new QWebEngineView(this);
        pQWebEngineView[i]->load(QUrl("http://10.10.16.90:8080/?action=stream"));
        cams[i]->addWidget(pQWebEngineView[i]);
    }
}

MyWidget::~MyWidget()
{
    delete ui;
}

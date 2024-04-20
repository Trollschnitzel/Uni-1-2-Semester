#include "zugticket_gibmalnenzug.h"
#include "ui_zugticket_gibmalnenzug.h"

Zugticket_gibmalnenzug::Zugticket_gibmalnenzug(QWidget *parent, TrainTicket* trainticket) :
    QDialog(parent),
    trainticket(trainticket),
    ui(new Ui::Zugticket_gibmalnenzug)
{
    ui->setupUi(this);
    ui->IDzug->setText(QString::fromStdString(trainticket->get_id()));
    ui->Preiszug->setValue(trainticket->get_price());
    ui->vonzug->setDate(QDate::fromString(QString::fromStdString(trainticket->get_fdate()), "dd.MM.yyyy"));
    ui->vonzug->setTime(QTime::fromString(QString::fromStdString(trainticket->get_dpTime()),("HH:mm")));
    ui->biszug->setDate(QDate::fromString(QString::fromStdString(trainticket->get_tdate()), "dd.MM.yyyy"));
    ui->biszug->setTime(QTime::fromString(QString::fromStdString(trainticket->getArrivalTime()),("HH:mm")));
    ui->zwstationen->addItem(new QListWidgetItem(QString::fromStdString(trainticket->connectingStations_as_strings())));
    ui->abfahrt->setText(QString::fromStdString(trainticket->get_fDestination()));
    ui->ankunft->setText(QString::fromStdString(trainticket->get_tDestination()));
}

Zugticket_gibmalnenzug::~Zugticket_gibmalnenzug()
{
    delete ui;
}

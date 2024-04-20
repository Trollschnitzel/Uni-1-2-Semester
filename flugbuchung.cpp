#include "flugbuchung.h"
#include "ui_flugbuchung.h"

Flugbuchung::Flugbuchung(QWidget *parent, FlightBooking* flightbooking) :
    QDialog(parent),
    flightbooking(flightbooking),
    ui(new Ui::Flugbuchung)
{
    ui->setupUi(this);
    ui->IDflug->setText(QString::fromStdString(flightbooking->get_id()));
    ui->Preisflug->setValue(flightbooking->get_price());
    ui->Vonflug->setDate(QDate::fromString(QString::fromStdString(flightbooking->get_fdate()), "dd.MM.yyyy"));
    ui->Bisflug->setDate(QDate::fromString(QString::fromStdString(flightbooking->get_tdate()), "dd.MM.yyyy"));
    ui->Airline->setText(QString::fromStdString(flightbooking->getAirline()));
    ui->Startort->setText(QString::fromStdString(flightbooking->getFromDestination()));
    ui->Landeort->setText(QString::fromStdString(flightbooking->getToDestination()));
}

Flugbuchung::~Flugbuchung()
{
    delete ui;
}

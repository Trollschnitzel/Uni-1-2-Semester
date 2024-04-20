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
    ui->Vonflug->setDate(QDate::fromString(QString::fromStdString(flightbooking->get_fdate()), "yyyyMMdd"));
    ui->Bisflug->setDate(QDate::fromString(QString::fromStdString(flightbooking->get_tdate()), "yyyyMMdd"));
    ui->Airline->setText(QString::fromStdString(flightbooking->getAirline()));
    ui->Startort->setText(QString::fromStdString(flightbooking->getFromDestination()));
    ui->Landeort->setText(QString::fromStdString(flightbooking->getToDestination()));
    ui->Buchungsklasse->setText(QString::fromStdString(get_buchungsklasse(flightbooking->getBookingClass())));

}

Flugbuchung::~Flugbuchung()
{
    delete ui;
}


std::string Flugbuchung::get_buchungsklasse(std::string klasse)
{
    if(klasse == "Y"){
        return " Economy ";
    }
    else if(klasse == "W"){
        return " Premium Economy ";
    }
    else if(klasse == "J"){
        return " Business ";
    }
    else if(klasse == "F"){
        return " First ";
    }
    return 0;
}

void Flugbuchung::on_Preisflug_valueChanged(double arg1)
{
    flightbooking->setPrice(arg1);
}


void Flugbuchung::on_Bisflug_dateChanged(const QDate &date)
{
    flightbooking->setToDate(date.toString("yyyyMMdd").toStdString());
}


void Flugbuchung::on_Airline_textChanged(const QString &arg1)
{
    flightbooking->setAirline(arg1.toStdString());
}


void Flugbuchung::on_Startort_textChanged(const QString &arg1)
{
    flightbooking->setFromDestination(arg1.toStdString());
}


void Flugbuchung::on_Landeort_textChanged(const QString &arg1)
{
    flightbooking->setToDestination(arg1.toStdString());
}


void Flugbuchung::on_Buchungsklasse_textChanged(const QString &arg1)
{
    flightbooking->setBookingClass(arg1.toStdString());
}


void Flugbuchung::on_Vonflug_dateChanged(const QDate &date)
{
    flightbooking->setFromDate(date.toString("yyyyMMdd").toStdString());
}


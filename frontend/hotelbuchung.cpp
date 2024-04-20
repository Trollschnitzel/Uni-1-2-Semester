#include "hotelbuchung.h"
#include "ui_hotelbuchung.h"



Hotelbuchung::Hotelbuchung(QWidget *parent, HotelBooking* hotelbooking) :
    QDialog(parent),
    hotelbooking(hotelbooking),
    ui(new Ui::Hotelbuchung)
{
    ui->setupUi(this);
    ui->IDhotel->setText(QString::fromStdString(hotelbooking->get_id()));
    ui->Preishotel->setValue(hotelbooking->get_price());
    ui->Vonhotel->setDate(QDate::fromString(QString::fromStdString(hotelbooking->get_fdate()), "yyyyMMdd"));
    ui->Bishotel->setDate(QDate::fromString(QString::fromStdString(hotelbooking->get_tdate()), "yyyyMMdd"));
    ui->Hotel->setText(QString::fromStdString(hotelbooking->getHotel()));
    ui->Stadt->setText(QString::fromStdString(hotelbooking->getTown()));
    ui->roomtype->setText(QString::fromStdString(roomtype(hotelbooking->getRoomType())));
}

Hotelbuchung::~Hotelbuchung()
{
    delete ui;
}

std::string Hotelbuchung::roomtype(std::string type)
{
    if(type == "EZ"){
        return "Einzelzimmer";
    }
    else if(type == "DZ"){
        return "Doppelzimmer";
    }
    else if(type == "SU"){
        return "Suite";
    }
    else if(type == "AP"){
        return "Appartment";
    }
    return 0;
}

void Hotelbuchung::on_Preishotel_valueChanged(double arg1)
{
    hotelbooking->setPrice(arg1);
}


void Hotelbuchung::on_Bishotel_dateChanged(const QDate &date)
{
    hotelbooking->setToDate(date.toString("yyyyMMdd").toStdString());
}


void Hotelbuchung::on_Hotel_textChanged(const QString &arg1)
{
    hotelbooking->setHotel(arg1.toStdString());
}


void Hotelbuchung::on_Stadt_textChanged(const QString &arg1)
{
    hotelbooking->setTown(arg1.toStdString());
}


void Hotelbuchung::on_roomtype_textChanged(const QString &arg1)
{
    hotelbooking->setRoomType(arg1.toStdString());
}


void Hotelbuchung::on_Vonhotel_dateChanged(const QDate &date)
{
    hotelbooking->setFromDate(date.toString("yyyyMMdd").toStdString());
}


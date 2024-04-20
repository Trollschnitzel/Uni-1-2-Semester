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
    ui->Vonhotel->setDate(QDate::fromString(QString::fromStdString(hotelbooking->get_fdate()), "dd.MM.yyyy"));
    ui->Bishotel->setDate(QDate::fromString(QString::fromStdString(hotelbooking->get_tdate()), "dd.MM.yyyy"));
    ui->Hotel->setText(QString::fromStdString(hotelbooking->getHotel()));
    ui->Stadt->setText(QString::fromStdString(hotelbooking->getTown()));
}

Hotelbuchung::~Hotelbuchung()
{
    delete ui;
}

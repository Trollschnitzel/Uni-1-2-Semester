#include "autoreservierung.h"
#include "ui_autoreservierung.h"

Autoreservierung::Autoreservierung(QWidget *parent, RentalCarReservation* carbooking) :
    QDialog(parent),
    carbooking(carbooking),
    ui(new Ui::Autoreservierung)
{
    ui->setupUi(this);
    ui->ID->setText(QString::fromStdString(carbooking->get_id()));
    ui->Preisbox->setValue(carbooking->get_price());
    ui->Von->setDate(QDate::fromString(QString::fromStdString(carbooking->get_fdate()), "yyyyMMdd"));
    ui->Bis->setDate(QDate::fromString(QString::fromStdString(carbooking->get_tdate()), "yyyyMMdd"));
    ui->Firma->setText(QString::fromStdString(carbooking->getCompany()));
    ui->Abholen->setText(QString::fromStdString(carbooking->getPickupLocation()));
    ui->Abgeben->setText(QString::fromStdString(carbooking->getReturnLocation()));
    ui->vehicletype->setText(QString::fromStdString(carbooking->getVehicleClass()));
}

Autoreservierung::~Autoreservierung()
{
    delete ui;
}

void Autoreservierung::on_Preisbox_valueChanged(double arg1)
{
    carbooking->setPrice(arg1);
}

void Autoreservierung::on_Bis_dateChanged(const QDate &date)
{
    carbooking->setToDate(date.toString("yyyyMMdd").toStdString());
}


void Autoreservierung::on_Abholen_textChanged(const QString &arg1)
{
    carbooking->setPickupLocation(arg1.toStdString());
}


void Autoreservierung::on_Abgeben_textChanged(const QString &arg1)
{
    carbooking->setReturnLocation(arg1.toStdString());
}


void Autoreservierung::on_Firma_textChanged(const QString &arg1)
{
    carbooking->setCompany(arg1.toStdString());
}


void Autoreservierung::on_Von_dateChanged(const QDate &date)
{
    carbooking->setToDate(date.toString("yyyyMMdd").toStdString());
}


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
    ui->Von->setDate(QDate::fromString(QString::fromStdString(carbooking->get_fdate()), "dd.MM.yyyy"));
    ui->Bis->setDate(QDate::fromString(QString::fromStdString(carbooking->get_tdate()), "dd.MM.yyyy"));
    ui->Firma->setText(QString::fromStdString(carbooking->getCompany()));
    ui->Abholen->setText(QString::fromStdString(carbooking->getPickupLocation()));
    ui->Abgeben->setText(QString::fromStdString(carbooking->getReturnLocation()));
}

Autoreservierung::~Autoreservierung()
{
    delete ui;
}

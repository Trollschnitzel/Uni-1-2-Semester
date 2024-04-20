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
    ui->vonzug->setDate(QDate::fromString(QString::fromStdString(trainticket->get_fdate()), "yyyyMMdd"));
    ui->vonzug->setTime(QTime::fromString(QString::fromStdString(trainticket->get_dpTime()),("HH:mm")));
    ui->biszug->setDate(QDate::fromString(QString::fromStdString(trainticket->get_tdate()), "yyyyMMdd"));
    ui->biszug->setTime(QTime::fromString(QString::fromStdString(trainticket->getArrivalTime()),("HH:mm")));
    ui->zwstationen->addItem(new QListWidgetItem(QString::fromStdString(trainticket->connectingStations_as_strings())));
    ui->abfahrt->setText(QString::fromStdString(trainticket->get_fDestination()));
    ui->ankunft->setText(QString::fromStdString(trainticket->get_tDestination()));
}

Zugticket_gibmalnenzug::~Zugticket_gibmalnenzug()
{
    delete ui;
}

std::string Zugticket_gibmalnenzug::tickettype(std::string ticket)
{
    if(ticket == "SSP1"){
        return "Supersparpreis 1. Klasse";
    }
    else if(ticket == "SSP2"){
        return "Supersparpreis 2. Klasse";
    }
    else if(ticket == "SP1"){
        return "Sparpreis 1. Klasse";
    }
    else if(ticket == "SP2"){
        return "Sparpreis 2. Klasse";
    }
    else if(ticket == "FP1"){
        return "Flexpreis 1. Klasse";
    }
    else if(ticket == "FP2"){
        return "Flexpreis 2. Klasse";
    }
}

void Zugticket_gibmalnenzug::on_Preiszug_valueChanged(double arg1)
{
    trainticket->setPrice(arg1);
}


void Zugticket_gibmalnenzug::on_biszug_dateTimeChanged(const QDateTime &dateTime)
{
    trainticket->setToDate(dateTime.toString("yyyyMMdd").toStdString());
    trainticket->setArrivalTime(dateTime.toString("HH:mm").toStdString());
}


void Zugticket_gibmalnenzug::on_vonzug_dateTimeChanged(const QDateTime &dateTime)
{
    trainticket->setFromDate(dateTime.toString("yyyyMMdd").toStdString());
    trainticket->setDepartureTime(dateTime.toString("HH:mm").toStdString());
}


void Zugticket_gibmalnenzug::on_abfahrt_textChanged(const QString &arg1)
{
    trainticket->setFromDestination(arg1.toStdString());
}


void Zugticket_gibmalnenzug::on_ankunft_textChanged(const QString &arg1)
{
    trainticket->setToDestination(arg1.toStdString());
}


void Zugticket_gibmalnenzug::on_tickettype_textChanged(const QString &arg1)
{
    trainticket->setTicketType(arg1.toStdString());
}


void Zugticket_gibmalnenzug::on_zwstationen_itemChanged(QListWidgetItem *item)
{
    std::vector<std::string> newConnectingStations;
    for(QListWidgetItem* listitem : ui->zwstationen->findItems("*", Qt::MatchWildcard)){
        newConnectingStations.push_back(listitem->text().toStdString());

    }
    trainticket->setConnectingStations(newConnectingStations);

}


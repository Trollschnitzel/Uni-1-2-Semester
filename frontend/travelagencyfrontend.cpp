#include "travelagencyfrontend.h"
#include "ui_travelagencyfrontend.h"
#include "../backend/flightbooking.h"
#include "../backend/hotelbooking.h"
#include "../backend/trainticket.h"
#include "../backend/rentalcarreservation.h"
#include "../backend/customer.h"
#include "../backend/travel.h"
#include "../backend/travelagency.h"
#include "myqtablewidgetitem.h"
#include "QVector"
#include <iostream>
#include <QFileDialog>
#include <QInputDialog>
#include <QFile>
#include <QMessageBox>
#include "zugticket_gibmalnenzug.h"
#include "hotelbuchung.h"
#include "flugbuchung.h"
#include "autoreservierung.h"

TravelAgencyFrontend::TravelAgencyFrontend(TravelAgency *TravelAgencyPointer, QWidget *parent )
    : QMainWindow(parent),
     ui(new Ui::TravelAgencyFrontend),
    TravelAgencyPointer(TravelAgencyPointer)

{
    ui->setupUi(this);
}

TravelAgencyFrontend::~TravelAgencyFrontend()
{
    delete ui;
}
void TravelAgencyFrontend::readfromfile(std::string filename){
    try{
        TravelAgencyPointer->readfile(filename);

        QMessageBox msgSuccessBox;
        QString ausgabe = QString::fromStdString(TravelAgencyPointer->readBookings());
        msgSuccessBox.setWindowTitle("Datei erfolgreich eingelesen!");
        msgSuccessBox.setText(ausgabe);
        msgSuccessBox.exec();
    }
    catch(...){
        QMessageBox Fehlermeldung;
        Fehlermeldung.setWindowTitle("Fehler beim einlesen der Buchungen!");
        Fehlermeldung.setText("Leeres oder ungültiges Feld gefunden! \n\n"
                              "Das Einlesen der Buchungen wurde in der betroffenen Zeile gestoppt. "
                              "Die vorangehen Buchung wurden erfolgreich angelegt!");
        Fehlermeldung.setStandardButtons(QMessageBox::Retry | QMessageBox::Discard | QMessageBox::Cancel);
        Fehlermeldung.setDefaultButton(QMessageBox::Discard);
        Fehlermeldung.setDetailedText("Wenn Sie die Datei korrigiert haben, wählen Sie 'Retry'."
                                      " Wählen Sie 'Discard', um alle Buchungen zu löschen und 'Cancel',"
                                      " um die vorhandenen Buchungen stehenzulassen und diesen Dialog zu verlassen");
        int ret = Fehlermeldung.exec();
        switch (ret) {
        case QMessageBox::Retry:
            readfromfile(filename);
            break;
        case QMessageBox::Discard:
            TravelAgencyPointer->deleteAllBookings();
            QMessageBox::information(this, "Buchungen verworfen", "Die Buchungen wurden verworfen.");

            // Don't Save was clicked
            break;
        case QMessageBox::Cancel:
            // Cancel was clicked
            break;
        default:
            // should never be reached
            break;

        }
    }
}

void TravelAgencyFrontend::on_actionEinlesen_Ctrl_I_triggered()
{
   QFile File = QFileDialog::getOpenFileName(this, tr("Open Image"), "/home", tr("Image Files (*.json*)"));
   if (!File.exists()){ return;}
   QString filename(File.fileName());
   readfromfile(filename.toStdString());
}



void TravelAgencyFrontend::on_BuchungsListe_itemDoubleClicked(QListWidgetItem *item)
{
    QString text = item->text();
    const QString ID = text.mid(9, 38);

    for(Booking* booking : TravelAgencyPointer->get_bookings())
    {
       if(ID.toStdString() != booking->get_id()){
           continue;
       }

       if(FlightBooking* flightbooking = dynamic_cast<FlightBooking*>(booking)){ //wenn falsch is gibts nullptr zurück;Pointer automatisch als bool umgewandelt
           Flugbuchung flugUI(this, flightbooking);
           flugUI.exec();
       }
       else if(HotelBooking* hotelbooking = dynamic_cast<HotelBooking*>(booking)){
           Hotelbuchung hotelUI(this, hotelbooking);
           hotelUI.exec();
       }
       else if(RentalCarReservation* carbooking = dynamic_cast<RentalCarReservation*>(booking)){
           Autoreservierung autoUI(this, carbooking);
           autoUI.exec();
       }
       else if(TrainTicket* trainticket = dynamic_cast<TrainTicket*>(booking)){
           Zugticket_gibmalnenzug zugUI(this, trainticket);
           zugUI.exec();
       }

       break;
    }
}


void TravelAgencyFrontend::on_actionSuchen_triggered()
{
    long customerId = QInputDialog::getInt(this,"Kund*innen suchen", "ID");
    Customer* customer = TravelAgencyPointer->findCustomer(customerId);
    if(customer){
        ui->ID->setText(QString::number(customer->getcustomerId()));
        ui->forname->setText(QString::fromStdString(customer->getFirstName()));
        ui->lastname->setText(QString::fromStdString(customer->getLastName()));

        std::vector<Travel*> travelList = customer->getTravelList();
        ui->travels->setRowCount(travelList.size());
        ui->travels->setColumnCount(3);
        QStringList columnHeaders;
        columnHeaders << "Reise-ID" << "Beginn der Reise" << "Ende der Reise";
        ui->travels->setHorizontalHeaderLabels(columnHeaders);
        ui->travels->verticalHeader()->setVisible(false);

        for(size_t i = 0; i < travelList.size(); i++)
        {
            ui->travels->setItem(i, 0, new QTableWidgetItem(QString::number(travelList[i]->getTid())));
            ui->travels->setItem(i, 1, new QTableWidgetItem(travelList[i]->getStartDate().toString()));
            ui->travels->setItem(i, 2, new QTableWidgetItem(travelList[i]->getEndDate().toString()));
        }
       /*for(Travel* travel : TravelAgencyPointer->getAllTravels()){
            if(customerId == travel->getCid()){

            QTableWidgetItem* item = new QTableWidgetItem(QString::number(travel->getTid()));

            ui->travels->setItem(0, 0, item);
            }
        }*/
    }
}

QIcon TravelAgencyFrontend::giveIcons(Booking* booking){
        if(FlightBooking* flightbooking = dynamic_cast<FlightBooking*>(booking)){
            return QIcon(":/iconions/plane.png");
        }
        else if(HotelBooking* hotelbooking = dynamic_cast<HotelBooking*>(booking)){
            return QIcon(":/iconions/hotel.png");
        }
        else if(RentalCarReservation* carbooking = dynamic_cast<RentalCarReservation*>(booking)){
            return QIcon(":/iconions/car.png");
        }
        else if(TrainTicket* trainticket = dynamic_cast<TrainTicket*>(booking)){
            return QIcon(":/iconions/train.png");
        }
    return QIcon();
}


void TravelAgencyFrontend::on_travels_cellDoubleClicked(int row, int column)
{
    QTableWidgetItem* item = ui->travels->item(row, 0);
    long id = item->text().toInt();
    ui->travelID->setText(QString::number(id));
    Travel* travel = TravelAgencyPointer->findTravel(id);

    std::vector<Booking*> tbookings =  travel->getTravelBookings();
    ui->bookings->setRowCount(tbookings.size());
    ui->bookings->setColumnCount(4);
    QStringList columnHeaders;
    columnHeaders << "Buchungstyp" << "Start" << "Ende" << "Preis";
    ui->bookings->setHorizontalHeaderLabels(columnHeaders);
    ui->bookings->verticalHeader()->setVisible(false);

    for(size_t i = 0; i < tbookings.size(); i++)
    {
        ui->bookings->setItem(i, 0, new MyQTableWidgetItem(tbookings[i], giveIcons(tbookings[i]),""));
        ui->bookings->setItem(i, 1, new MyQTableWidgetItem(tbookings[i], QDate::fromString(QString::fromStdString(tbookings[i]->get_fdate()),"yyyyMMdd").toString()));
        ui->bookings->setItem(i, 2, new MyQTableWidgetItem(tbookings[i], QDate::fromString(QString::fromStdString(tbookings[i]->get_tdate()),"yyyyMMdd").toString()));
        ui->bookings->setItem(i, 3, new MyQTableWidgetItem(tbookings[i], QString::number(tbookings[i]->get_price())));
    }

}


void TravelAgencyFrontend::on_bookings_cellDoubleClicked(int row, int column)
{
    if(MyQTableWidgetItem* item = dynamic_cast<MyQTableWidgetItem*>(ui->bookings->item(row, column)))
    {
        if(Booking* booking = item->getBooking()){

            if(FlightBooking* flightbooking = dynamic_cast<FlightBooking*>(booking)){ //wenn falsch is gibts nullptr zurück;Pointer automatisch als bool umgewandelt
                Flugbuchung flugUI(this, flightbooking);
                flugUI.exec();
            }
            else if(HotelBooking* hotelbooking = dynamic_cast<HotelBooking*>(booking)){
                Hotelbuchung hotelUI(this, hotelbooking);
                hotelUI.exec();
            }
            else if(RentalCarReservation* carbooking = dynamic_cast<RentalCarReservation*>(booking)){
                Autoreservierung autoUI(this, carbooking);
                autoUI.exec();
            }
            else if(TrainTicket* trainticket = dynamic_cast<TrainTicket*>(booking)){
                Zugticket_gibmalnenzug zugUI(this, trainticket);
                zugUI.exec();
            }

        }
    }
}



void TravelAgencyFrontend::on_actionSpeichern_triggered()
{
    QUrl fileUrl = QFileDialog::getSaveFileUrl(this, "Speichere Buchung", QUrl(), tr("Files (*json)"));
    if(fileUrl.isEmpty()) { return; }

    try
    {
        TravelAgencyPointer->saveJSONFile(fileUrl);
    }
    catch(const std::runtime_error& e)
    {
        QMessageBox::critical(this, "Could not save file", "Die datei konnte nicht gespeichert werden: " + QString::fromStdString(e.what()));
    }
}


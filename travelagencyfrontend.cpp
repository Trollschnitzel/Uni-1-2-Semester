#include "travelagencyfrontend.h"
#include "ui_travelagencyfrontend.h"
#include "../backend/flightbooking.h"
#include "../backend/hotelbooking.h"
#include "../backend/trainticket.h"
#include "../backend/rentalcarreservation.h"
#include <iostream>
#include <QFileDialog>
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
        QString ausgabe = QString::fromStdString(TravelAgencyPointer->allBookings());
        msgSuccessBox.setWindowTitle("Datei erfolgreich eingelesen!");
        msgSuccessBox.setText(ausgabe);
        msgSuccessBox.exec();

        for(Booking* booking : TravelAgencyPointer->get_bookings()){
            ui->BuchungsListe->addItem(QString::fromStdString(booking->showDetails()));
        }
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


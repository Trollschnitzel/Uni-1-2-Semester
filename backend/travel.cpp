#include "travel.h"
#include "backend/booking.h"
#include <stdexcept>

Travel::Travel(long id, long cID, std::vector<Booking*> tB) :
    id{id}, customerId{cID}, travelBookings{tB}
{
    if(id < 1){
        throw std::runtime_error("ID ist nicht vorhanden!");
    }
    if(cID < 1){
        throw std::runtime_error("Customer-ID ist nicht vorhanden!");
    }
    for(Booking* booking : travelBookings){
        if(booking == nullptr)
            throw std::runtime_error("Reisebuchung sollen nicht leer sein!");
    }
}

void Travel::setTravelBookings(const std::vector<Booking *> &newTravelBookings)
{
    travelBookings = newTravelBookings;
}

QDate Travel::getStartDate() const
{
    QDate result = QDate::fromString(QString::fromStdString(travelBookings.at(0)->get_fdate()),"yyyyMMdd");

    for(size_t i = 1; i < travelBookings.size();i++){
        QDate compareDate = QDate::fromString(QString::fromStdString(travelBookings.at(i)->get_fdate()),"yyyyMMdd");
        if(compareDate < result){
            result = compareDate;
        }
    }
    return result;
}

QDate Travel::getEndDate() const
{
    QDate result = QDate::fromString(QString::fromStdString(travelBookings.at(0)->get_tdate()),"yyyyMMdd");

    for(size_t i = 1; i < travelBookings.size();i++){
        QDate compareDate = QDate::fromString(QString::fromStdString(travelBookings.at(i)->get_tdate()),"yyyyMMdd");
        if(compareDate < result){
            result = compareDate;
        }
    }
    return result;
}

std::vector<Booking *> Travel::getTravelBookings() const
{
    return travelBookings;
}



void Travel::addBooking(Booking* booking){
    travelBookings.push_back(booking);
}

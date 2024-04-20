#include "booking.h"

#include <exception>
#include <stdexcept>

Booking::Booking( std::string id,double pr,long tID, std::string fd,std::string td)
    : id{id}, price{pr}, travelID{tID}, fromDate{fd}, toDate{td}
{
    if(id.empty()){
        throw std::runtime_error("Die ID darf nicht leer sein!");
    }
    if(price < 0.){
        throw std::runtime_error("Der Preis darf nicht leer sein!");
    }
    if(fromDate.empty()){
        throw std::runtime_error("Das Startdatum darf nicht leer sein!");
    }
    if(toDate.empty()){
        throw std::runtime_error("Das Enddatum darf nicht leer sein!");
    }
    if(tID < 1){
        throw std::runtime_error("TravelID ist nicht vorhanden!");
    }
}
Booking::~Booking(){}

std::string Booking::get_id(){
    return id;
}

double Booking::get_price(){
    return price;
}

long Booking::getTravelID()
{
    return travelID;
}

void Booking::setPrice(double newPrice)
{
    price = newPrice;
}

void Booking::setToDate(const std::string &newToDate)
{
    toDate = newToDate;
}

void Booking::setFromDate(const std::string &newFromDate)
{
    fromDate = newFromDate;
}

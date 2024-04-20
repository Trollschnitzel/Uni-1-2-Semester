#include "booking.h"

#include <exception>
#include <stdexcept>

Booking::Booking( std::string id,double pr, std::string fd,std::string td)
    : id{id}, price{pr}, fromDate{fd}, toDate{td}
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
}
Booking::~Booking(){}

std::string Booking::get_id(){
    return id;
}

double Booking::get_price(){
    return price;
}

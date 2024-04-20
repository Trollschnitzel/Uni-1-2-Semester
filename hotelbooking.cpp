#include "hotelbooking.h"
#include <exception>
#include <stdexcept>
#include "supportfunc.h"

HotelBooking::HotelBooking(std::string id, double pr, std::string fd,std::string td, std::string h, std::string t):
    Booking{id, pr, fd, td}, hotel{h}, town{t}
{
    if(hotel.empty()){
        throw std::runtime_error("Hotel darf nicht leer sein!");
    }
    if(town.empty()){
        throw std::runtime_error("Stadt darf nicht leer sein!");
    }
}
HotelBooking::~HotelBooking(){}


std::string HotelBooking::showDetails(){
    return "Buchung: " + id + " Hotelbuchung im " + hotel + " in " + town + " vom "
           + formatDate(fromDate) +" bis zum " + formatDate(toDate) + " Preis: " + limitnumberofdecimalplaces(price);
}

std::string HotelBooking::getHotel() const
{
    return hotel;
}

std::string HotelBooking::getTown() const
{
    return town;
}

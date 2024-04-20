#include "hotelbooking.h"
#include <exception>
#include <stdexcept>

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
    return "Hotelreservierung im " + hotel + " in " + town + " vom "
           + fromDate +" bis zum " + toDate + " Preis: " + std::to_string(price);
}

//Hotelreservierung im Residence 1898 in Warschau vom 02.06.2021 bis zum 03.06.2021.
//Preis: 256.02 Euro

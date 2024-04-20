#include "hotelbooking.h"
#include <exception>
#include <stdexcept>
#include "supportfunc.h"

HotelBooking::HotelBooking(std::string id, double pr,long tID, std::string fd,std::string td,  std::string h, std::string t, std::string rT):
    Booking{id, pr, tID, fd, td}, hotel{h}, town{t}, roomType{rT}
{
    if(hotel.empty()){
        throw std::runtime_error("Hotel darf nicht leer sein!");
    }
    if(town.empty()){
        throw std::runtime_error("Stadt darf nicht leer sein!");
    }
    if(roomType.empty()){
        throw std::runtime_error("Raumtyp darf nicht leer sein!");
    }
}
HotelBooking::~HotelBooking(){}


std::string HotelBooking::showDetails(){
    return "Buchung: " + id + " Hotelbuchung im " + hotel + " mit " + roomType + " in " + town + " vom "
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

std::string HotelBooking::getRoomType() const
{
    return roomType;
}

void HotelBooking::setHotel(const std::string &newHotel)
{
    hotel = newHotel;
}

void HotelBooking::setTown(const std::string &newTown)
{
    town = newTown;
}

void HotelBooking::setRoomType(const std::string &newRoomType)
{
    roomType = newRoomType;
}

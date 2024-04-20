#include "flightbooking.h"
#include "supportfunc.h"
#include <exception>
#include <stdexcept>

FlightBooking::FlightBooking
    (std::string id, double pr,long tID, std::string fd,std::string td, std::string fmD, std::string toD, std::string al, std::string bClass) :
    Booking{id, pr, tID, fd, td }, fromDestination{fmD}, toDestination{toD}, airline{al}, bookingClass{bClass}
{
    if(3 != fmD.size()){
        throw std::runtime_error(" Der Flughafenkürzel ist zu lang!");
    }
    if(3 != toD.size()){
        throw std::runtime_error("Zielort darf nicht leer sein!");
    }
    if(airline.empty()){
        throw std::runtime_error("Airline darf nicht leer sein!");
    }
    if(bookingClass.empty()){
        throw std::runtime_error("Buchungsklasse darf nicht leer sein!");
    }
}
FlightBooking::~FlightBooking(){}
std::string FlightBooking::showDetails(){
    return "Buchung: " + id + " von " + fromDestination + " nach " + toDestination + " mit " + airline
           + " am " + formatDate(fromDate) + " bis " + formatDate(toDate) + " Preis: " + limitnumberofdecimalplaces(price);
}


std::string FlightBooking::getFromDestination() const
{
    return fromDestination;
}

std::string FlightBooking::getToDestination() const
{
    return toDestination;
}

std::string FlightBooking::getAirline() const
{
    return airline;
}

std::string FlightBooking::getBookingClass() const
{
    return bookingClass;
}

void FlightBooking::setFromDestination(const std::string &newFromDestination)
{
    fromDestination = newFromDestination;
}

void FlightBooking::setToDestination(const std::string &newToDestination)
{
    toDestination = newToDestination;
}

void FlightBooking::setAirline(const std::string &newAirline)
{
    airline = newAirline;
}

void FlightBooking::setBookingClass(const std::string &newBookingClass)
{
    bookingClass = newBookingClass;
}

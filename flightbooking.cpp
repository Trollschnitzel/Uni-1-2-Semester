#include "flightbooking.h"
#include <exception>
#include <stdexcept>

FlightBooking::FlightBooking
(std::string id, double pr, std::string fd,std::string td, std::string fmD, std::string toD, std::string al) :
    Booking{id, pr, fd, td}, fromDestination{fmD}, toDestination{toD}, airline{al}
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
}
FlightBooking::~FlightBooking(){}
std::string FlightBooking::showDetails(){
    return "Buchung: " + id + " von " + fromDestination + " nach " + toDestination + " mit " + airline
           + " am " + fromDate + " Preis: " + std::to_string(price);
}

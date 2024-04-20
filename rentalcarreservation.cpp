#include "rentalcarreservation.h"
#include <exception>
#include <stdexcept>

RentalCarReservation::RentalCarReservation
(std::string id, double pr, std::string fd,std::string td, std::string pL, std::string rL, std::string c):
    Booking{id, pr, fd, td}, pickupLocation{pL}, returnLocation{rL}, company{c}
{
    if(pickupLocation.empty()){
        throw std::runtime_error("Abholort darf nicht leer sein!");
    }
    if(returnLocation.empty()){
        throw std::runtime_error("Rückgabeort darf nicht leer sein!");
    }
    if(company.empty()){
        throw std::runtime_error("Firma darf nicht leer sein!");
    }
}
RentalCarReservation::~RentalCarReservation(){}

std::string RentalCarReservation::showDetails(){

    return "Mietwagenreservierung mit " + company + ". Abholung am " + fromDate + " in " + pickupLocation +
           ". Rückgabe am " + toDate + " in " + returnLocation + ". Preis: " + std::to_string(price);
}

// Mietwagenreservierung mit Europcar. Abholung am 13.03.2021 in Hamburg Flughafen.
//Rückgabe am 21.03.2021 in Aarhus Flughafen. Preis: 765.11 Euro

#include "rentalcarreservation.h"
#include <exception>
#include <stdexcept>
#include "supportfunc.h"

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

    return "Buchung: " + id + "Mietwagenreservierung mit " + company + ", Abholung am " + formatDate(fromDate) + " in " + pickupLocation +
           ". Rückgabe am " + formatDate(toDate) + " in " + returnLocation + ". Preis: " + limitnumberofdecimalplaces(price);
}

std::string RentalCarReservation::getPickupLocation() const
{
    return pickupLocation;
}

std::string RentalCarReservation::getReturnLocation() const
{
    return returnLocation;
}

std::string RentalCarReservation::getCompany() const
{
    return company;
}

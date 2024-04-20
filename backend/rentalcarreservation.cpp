#include "rentalcarreservation.h"
#include <exception>
#include <stdexcept>
#include "supportfunc.h"

RentalCarReservation::RentalCarReservation
    (std::string id, double pr, long tID, std::string fd, std::string td, std::string pL, std::string rL, std::string c, std::string vC):
    Booking{id, pr,tID, fd, td}, pickupLocation{pL}, returnLocation{rL}, company{c}, vehicleClass{vC}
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
    if(vehicleClass.empty()){
        throw std::runtime_error("Autoart darf nicht leer sein!");
    }
}
RentalCarReservation::~RentalCarReservation(){}

std::string RentalCarReservation::showDetails(){

    return "Buchung: " + id + "Mietwagenreservierung mit " + company + ", Abholung am " + formatDate(fromDate) + " in " + pickupLocation +
           ". Rückgabe am " + formatDate(toDate) + " in " + returnLocation + "Auto Art: " + vehicleClass + ". Preis: " + limitnumberofdecimalplaces(price);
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

std::string RentalCarReservation::getVehicleClass() const
{
    return vehicleClass;
}

void RentalCarReservation::setPickupLocation(const std::string &newPickupLocation)
{
    pickupLocation = newPickupLocation;
}

void RentalCarReservation::setReturnLocation(const std::string &newReturnLocation)
{
    returnLocation = newReturnLocation;
}

void RentalCarReservation::setCompany(const std::string &newCompany)
{
    company = newCompany;
}

void RentalCarReservation::setVehicleClass(const std::string &newVehicleClass)
{
    vehicleClass = newVehicleClass;
}

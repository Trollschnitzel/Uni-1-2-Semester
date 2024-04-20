#ifndef RENTALCARRESERVATION_H
#define RENTALCARRESERVATION_H
#include "booking.h"


class RentalCarReservation : public Booking {
public:
    RentalCarReservation(std::string id, double pr,long tID,
                         std::string fd,std::string td, std::string pL, std::string rL, std::string c, std::string vC);
    ~RentalCarReservation();
    std::string showDetails();


    std::string getPickupLocation() const;

    std::string getReturnLocation() const;

    std::string getCompany() const;

    std::string getVehicleClass() const;

    void setPickupLocation(const std::string &newPickupLocation);

    void setReturnLocation(const std::string &newReturnLocation);

    void setCompany(const std::string &newCompany);

    void setVehicleClass(const std::string &newVehicleClass);

private:
    std::string pickupLocation;
    std::string returnLocation;
    std::string company;
    std::string vehicleClass;

};

#endif // RENTALCARRESERVATION_H

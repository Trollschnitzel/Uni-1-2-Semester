#ifndef RENTALCARRESERVATION_H
#define RENTALCARRESERVATION_H
#include "booking.h"


class RentalCarReservation : public Booking {
public:
    RentalCarReservation(std::string id, double pr,
                         std::string fd,std::string td, std::string pL, std::string rL, std::string c);
    ~RentalCarReservation();
    std::string showDetails();


    std::string getPickupLocation() const;

    std::string getReturnLocation() const;

    std::string getCompany() const;

private:
    std::string pickupLocation;
    std::string returnLocation;
    std::string company;

};

#endif // RENTALCARRESERVATION_H

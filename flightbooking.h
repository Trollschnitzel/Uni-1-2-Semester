#ifndef FLIGHTBOOKING_H
#define FLIGHTBOOKING_H
#include "booking.h"

class FlightBooking : public Booking
{
public:
    FlightBooking();
    FlightBooking(std::string id, double pr, std::string fd,std::string td, std::string fmD, std::string toD, std::string al);
    ~FlightBooking();
    std::string showDetails();
    std::string getFromDestination() const;

    std::string getToDestination() const;

    std::string getAirline() const;

private:
    std::string fromDestination;
    std::string toDestination;
    std::string airline;
};

#endif // FLIGHTBOOKING_H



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
private:
    std::string fromDestination;
    std::string toDestination;
    std::string airline;
};

#endif // FLIGHTBOOKING_H

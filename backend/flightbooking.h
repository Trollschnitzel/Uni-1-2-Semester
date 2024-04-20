#ifndef FLIGHTBOOKING_H
#define FLIGHTBOOKING_H
#include "booking.h"

class FlightBooking : public Booking
{
public:
    FlightBooking();
    FlightBooking(std::string id, double pr,long tID, std::string fd,std::string td, std::string fmD, std::string toD,
                  std::string al, std::string bClass);
    ~FlightBooking();
    std::string showDetails();
    std::string getFromDestination() const;

    std::string getToDestination() const;

    std::string getAirline() const;



    std::string getBookingClass() const;

    void setFromDestination(const std::string &newFromDestination);

    void setToDestination(const std::string &newToDestination);

    void setAirline(const std::string &newAirline);

    void setBookingClass(const std::string &newBookingClass);

private:
    std::string fromDestination;
    std::string toDestination;
    std::string airline;
    std::string bookingClass;
};

#endif // FLIGHTBOOKING_H



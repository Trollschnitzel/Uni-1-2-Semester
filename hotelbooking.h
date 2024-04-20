#ifndef HOTELBOOKING_H
#define HOTELBOOKING_H
#include "booking.h"

class HotelBooking : public Booking
{
public:
    HotelBooking();
    HotelBooking(std::string id, double pr, std::string fd,std::string td, std::string h, std::string t);
    ~HotelBooking();
    std::string showDetails();
    std::string getHotel() const;

    std::string getTown() const;

private:
    std::string hotel;
    std::string town;
};

#endif // HOTELBOOKING_H

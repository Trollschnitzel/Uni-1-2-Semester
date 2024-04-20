#ifndef HOTELBOOKING_H
#define HOTELBOOKING_H
#include "booking.h"

class HotelBooking : public Booking
{
public:
    HotelBooking();
    HotelBooking(std::string id, double pr, long tID, std::string fd, std::string td, std::string h, std::string t, std::string rT);
    ~HotelBooking();
    std::string showDetails();
    std::string getHotel() const;

    std::string getTown() const;

    std::string getRoomType() const;

    void setHotel(const std::string &newHotel);

    void setTown(const std::string &newTown);

    void setRoomType(const std::string &newRoomType);

private:
    std::string hotel;
    std::string town;
    std::string roomType;
};

#endif // HOTELBOOKING_H

#ifndef TRAVELAGENCY_H
#define TRAVELAGENCY_H
#include <vector>
#include "json.hpp"


class Booking;

class TravelAgency
{
public:
    TravelAgency();
    ~TravelAgency();
    void readfile(std::string fileName);
    std::string allBookings();
    std::vector<Booking*> get_bookings(){
        return bookings;
    }
    void deleteAllBookings();

private:
    std::vector<Booking*> bookings;
    bool clonedId(const std::string&id);
    std::string fileName;
};

#endif // TRAVELAGENCY_H

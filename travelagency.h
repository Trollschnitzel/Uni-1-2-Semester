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
    void readfile();
    void readBinaryFile();

private:
    std::vector<Booking*> bookings;
    bool clonedId(const std::string&id);
};

#endif // TRAVELAGENCY_H

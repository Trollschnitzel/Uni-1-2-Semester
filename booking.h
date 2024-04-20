#ifndef BOOKING_H
#define BOOKING_H
#include <string>


class Booking
{
public:
    Booking();
    Booking(std::string id,double pr, std::string fd,std::string td);
    virtual ~Booking();
    virtual std::string showDetails() = 0; //const wenn man nichts verändern will (außer löschen und pointer woadners hinzeigen lassen)
    std::string get_id();
    double get_price();
    std::string get_fdate(){
        return fromDate;
    }
    std::string get_tdate(){
        return toDate;
    }
protected:
    std::string id{};
    double price{};
    std::string fromDate{};
    std::string toDate{};
};

#endif // BOOKING_H

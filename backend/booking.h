#ifndef BOOKING_H
#define BOOKING_H
#include <string>


class Booking
{
public:
    Booking();
    Booking(std::string id,double pr, long tID, std::string fd,std::string td);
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
    long getTravelID();

    void setPrice(double newPrice);

    void setToDate(const std::string &newToDate);

    void setFromDate(const std::string &newFromDate);

protected:
    std::string id{};
    double price{};
    std::string fromDate{};
    std::string toDate{};
    long travelID{};
};

#endif // BOOKING_H

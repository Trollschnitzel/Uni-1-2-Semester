#ifndef TRAVEL_H
#define TRAVEL_H
#include <vector>
#include <string>
#include <QDate>
#include <QString>



class Booking;

class Travel
{
public:
    Travel();
    Travel(long id, long cID, std::vector<Booking*> tB = {});
    ~Travel();
    void addBooking(Booking* booking);
    long getTid(){return id;}
    long getCid(){return customerId;}
    std::string getTravelID(){return std::to_string(id);}

    void setTravelBookings(const std::vector<Booking *> &newTravelBookings);

    QDate getStartDate() const;
    QDate getEndDate() const;

    std::vector<Booking *> getTravelBookings() const;

private:
    long id;
    long customerId;
    std::vector<Booking*> travelBookings;

};

#endif // TRAVEL_H

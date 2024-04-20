#ifndef TRAINTICKET_H
#define TRAINTICKET_H
#include <vector>
#include "booking.h"

class TrainTicket : public Booking
{
public:
    TrainTicket(std::string id, double pr, std::string fd,std::string td,std::string fDes,
                std::string tDes, std::string dT, std::string aT, std::vector<std::string> cS);
    ~TrainTicket();
    std::string showDetails();
    std::string connectingStations_as_strings()const;
    std::string get_fDestination()const{return fromDestination;}
    std::string get_tDestination()const{return toDestination;}
    std::string get_dpTime()const{return departureTime;}

    std::string getArrivalTime() const;

private:
    std::string fromDestination;
    std::string toDestination;
    std::string departureTime;
    std::string arrivalTime;
    std::vector<std::string> connectingStations;
};

#endif // TRAINTICKET_H

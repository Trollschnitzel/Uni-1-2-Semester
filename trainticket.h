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
private:
    std::string fromDestination;
    std::string toDestination;
    std::string departureTime;
    std::string arrivalTime;
    std::vector<std::string> connectingStations;
};

#endif // TRAINTICKET_H

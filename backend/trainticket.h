#ifndef TRAINTICKET_H
#define TRAINTICKET_H
#include <vector>
#include "booking.h"

class TrainTicket : public Booking
{
public:
    TrainTicket(std::string id, double pr, long tID, std::string fd, std::string td, std::string fDes,
                std::string tDes, std::string dT, std::string aT, std::string ticketType, std::vector<std::string> cS);
    ~TrainTicket();
    std::string showDetails();
    std::string connectingStations_as_strings()const;
    std::string get_fDestination()const{return fromDestination;}
    std::string get_tDestination()const{return toDestination;}
    std::string get_dpTime()const{return departureTime;}

    std::string getArrivalTime() const;

    std::string getTicketType() const;

    void setFromDestination(const std::string &newFromDestination);

    void setToDestination(const std::string &newToDestination);

    void setDepartureTime(const std::string &newDepartureTime);

    void setArrivalTime(const std::string &newArrivalTime);

    void setTicketType(const std::string &newTicketType);

    void setConnectingStations(const std::vector<std::string> &newConnectingStations);

    std::vector<std::string> getConnectingStations() const;

private:
    std::string fromDestination;
    std::string toDestination;
    std::string departureTime;
    std::string arrivalTime;
    std::string ticketType;
    std::vector<std::string> connectingStations;
};

#endif // TRAINTICKET_H

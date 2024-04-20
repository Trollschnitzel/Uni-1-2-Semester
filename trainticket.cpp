#include "trainticket.h"
#include "supportfunc.h"
#include <exception>
#include <stdexcept>

TrainTicket::TrainTicket(std::string id, double pr, std::string fd,std::string td, std::string fDes,
                         std::string tDes, std::string dT, std::string aT, std::vector<std::string> cS):
    Booking{id,pr,fd,td}, fromDestination{fDes}, toDestination{tDes}, departureTime{dT}, arrivalTime{aT}, connectingStations{cS}
{
    if(fromDestination.empty()){
        throw std::runtime_error("Startstation darf nicht leer sein!");
    }
    if(toDestination.empty()){
        throw std::runtime_error("Zielstation darf nicht leer sein!");
    }
    if(departureTime.empty()){
        throw std::runtime_error("Abfahrtszeit darf nicht leer sein!");
    }
    if(arrivalTime.empty()){
        throw std::runtime_error("Ankunftszeit darf nicht leer sein!");
    }
    for(const std::string& i : connectingStations){
        if(i.empty()){
            throw std::runtime_error("Verbundene Stationen darf nicht leer sein!");
        }
    }
}

TrainTicket::~TrainTicket(){}

std::string TrainTicket::connectingStations_as_strings()const{
    std::string stations{};
    for(const std::string &connectingStation: connectingStations){
        stations += connectingStation + ", ";
    }
    return stations;
}

std::string TrainTicket::getArrivalTime() const
{
    return arrivalTime;
}

std::string TrainTicket::showDetails(){

    return "Buchung: " + id +" Ist ein Zugticket von " + fromDestination + " nach " + toDestination + " am " + formatDate(fromDate) +
           " um " + departureTime + " über " + connectingStations_as_strings() + " Ankunft um " + arrivalTime + " bis zum " + formatDate(toDate) + ". Preis: " + limitnumberofdecimalplaces(price);
}

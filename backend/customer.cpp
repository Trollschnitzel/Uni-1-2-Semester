#include "customer.h"
#include "travel.h"
#include <stdexcept>


Customer::Customer(long id, std::string& lName, std::string& fName, std::vector<Travel*> tList)
    : id{id}, lastName{lName}, firstName{fName}, travelList{tList}{
    if(id < 1){
        throw std::runtime_error("ID ist nicht vorhanden!");
    }
    if(lastName.empty()){
        throw std::runtime_error("Nachname darf nicht leer sein!");
    }
    if(firstName.empty()){
        throw std::runtime_error("Vorname darf nicht leer sein!");
    }
    for(Travel* travel: travelList){
        if(travel == nullptr){
            throw std::runtime_error("Reisen dürfen nicht leer sein!");
        }
    }
}

Customer::~Customer(){}


void Customer::addTravel(Travel* travel)
{
    for(Travel* existingtravel : travelList){
        if(existingtravel->getTid() == travel->getTid()){
            return;
        }
    }
   travelList.push_back(travel);
}

void Customer::setTravelList(const std::vector<Travel *> &newTravelList)
{
    travelList = newTravelList;
}

std::string Customer::getLastName() const
{
    return lastName;
}

std::string Customer::getFirstName() const
{
    return firstName;
}

std::vector<Travel *> Customer::getTravelList() const
{
    return travelList;
}

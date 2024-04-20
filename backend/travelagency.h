#ifndef TRAVELAGENCY_H
#define TRAVELAGENCY_H
#include <vector>
#include "json.hpp"
#include <QUrl>


class Booking;
class Travel;
class Customer;

class TravelAgency
{
public:
    TravelAgency();

    ~TravelAgency();

    void readfile(std::string fileName);

    std::string readBookings();

    Booking* findBooking(std::string id);

    Travel* findTravel(long id);

    Customer* findCustomer(long id);

    std::vector<Booking*> get_bookings(){
        return allBookings;
    }
    void deleteAllBookings();

    std::vector<Customer *> getAllCustomers() const;

    std::vector<Travel *> getAllTravels() const;

    void saveJSONFile(const QUrl& fileUrl);


private:
    std::vector<Booking*> allBookings;

    std::vector<Customer*> allCustomers;

    std::vector<Travel*> allTravels;

    bool clonedId(const std::string&id);

    std::string fileName;  
};

#endif // TRAVELAGENCY_H

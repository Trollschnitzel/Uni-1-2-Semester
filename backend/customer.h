#ifndef CUSTOMER_H
#define CUSTOMER_H
#include <vector>
#include <string>

class Travel;

class Customer
{
public:
    Customer(long id, std::string& lName, std::string& fName, std::vector<Travel*> tList = {});

    ~Customer();

    void addTravel(Travel* travel);

    long getcustomerId(){return id;}

    void setTravelList(const std::vector<Travel*> &newTravelList);

    std::string getLastName() const;

    std::string getFirstName() const;

    std::vector<Travel*> getTravelList() const;

private:
    long id;
    std::string lastName;
    std::string firstName;
    std::vector<Travel*> travelList;
};

#endif // CUSTOMER_H

#include "travelagency.h"
#include "flightbooking.h"
#include "hotelbooking.h"
#include "trainticket.h"
#include "rentalcarreservation.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QFile>
#include <QJsonObject>
#include "supportfunc.h"
#include "travel.h"
#include "customer.h"
#include <fstream>
#include <iostream>
#include <exception>
#include <string>


TravelAgency::TravelAgency(){}

TravelAgency::~TravelAgency(){

    for(Booking* booking: allBookings){
        if(booking != nullptr){
            delete booking;
        }
    }
}

void TravelAgency::readfile(std::string fileName){

    std::ifstream inputFilestream;

    inputFilestream.open(fileName, std::ifstream::in);

    if (!inputFilestream.is_open()){
        throw std::runtime_error{ "Datei konnte nicht geoeffnet werden"};
    }

    nlohmann::json bookings_json(nlohmann::json::parse(inputFilestream));

    for(const nlohmann::json& bookingEntry: bookings_json)
    {
        std::string id{bookingEntry.at("id")};
        long travelId{bookingEntry.at("travelId")};
        Booking* booking{findBooking(id)};
        if(!booking)
        {
            double price{bookingEntry.at("price")};
            if(bookingEntry.at("type") == "Flight"){
                booking = new FlightBooking{bookingEntry.at("id"), price, travelId ,bookingEntry.at("fromDate")
                    , bookingEntry.at("toDate"), bookingEntry.at("fromDest"), bookingEntry.at("toDest"), bookingEntry.at("airline"), bookingEntry.at("bookingClass"),};

            }
            else if(bookingEntry.at("type") == "RentalCar"){
                booking = new RentalCarReservation{bookingEntry.at("id"), price, travelId, bookingEntry.at("fromDate"), bookingEntry.at("toDate"), bookingEntry.at("pickupLocation")
                                                   , bookingEntry.at("returnLocation"), bookingEntry.at("company"), bookingEntry.at("vehicleClass")};
            }
            else if(bookingEntry.at("type") == "Hotel"){
                //std::cout << bookingEntry << std::endl;
                booking = new HotelBooking{bookingEntry.at("id"), price , travelId, bookingEntry.at("fromDate"), bookingEntry.at("toDate"), bookingEntry.at("hotel")
                                           , bookingEntry.at("town"), bookingEntry.at("roomType")};
            }
            else if(bookingEntry.at("type") == "Train"){
                nlohmann::json connectedStationsjson(bookingEntry.at("connectingStations"));
                std::vector<std::string> connectedStations;
                for(const std::string& connectedStation : connectedStationsjson)
                {
                    connectedStations.push_back(connectedStation);
                }
                booking = new TrainTicket{bookingEntry.at("id"),price,travelId, bookingEntry.at("fromDate"), bookingEntry.at("toDate"), bookingEntry.at("fromStation")
                                          , bookingEntry.at("toStation"), bookingEntry.at("departureTime"), bookingEntry.at("arrivalTime") ,bookingEntry.at("ticketType"), connectedStations};

            }

            allBookings.push_back(booking);
        }
        //Travel - Objekt
        long customerid{bookingEntry.at("customerId")};

        Travel* newTravel{findTravel(travelId)};
        if(!newTravel)
        {
            newTravel = new Travel{travelId, customerid};
            allTravels.push_back(newTravel);
        }
        newTravel->addBooking(booking);
        //Customer - Objekt
        std::string lastName{bookingEntry.at("customerLastname")};

        std::string firstName{bookingEntry.at("customerFirstname")};

        Customer* newCustomer{findCustomer(customerid)};
        if(!newCustomer)
        {
            newCustomer = new Customer{customerid, lastName, firstName};
            allCustomers.push_back(newCustomer);
        }

        newCustomer->addTravel(newTravel);
    }
    inputFilestream.close();
}


std::string TravelAgency::readBookings(){
    int flightbookings{}, hotelbookings{}, rentalcarreservations{}, traintickets{}, travels{}, customers{}, travelcounter1{}, bookingscounter17{};
    double fullprice{};
    for(Booking* booking : allBookings){
        double price{booking->get_price()};
        if(FlightBooking* flightbooking = dynamic_cast<FlightBooking*>(booking)){
        flightbookings++;
        fullprice += price;
        }
        else if(HotelBooking* hotelbooking = dynamic_cast<HotelBooking*>(booking)){
        hotelbookings++;
        fullprice += price;
        }
        else if(RentalCarReservation* carbooking = dynamic_cast<RentalCarReservation*>(booking)){
        rentalcarreservations++;
        fullprice += price;
        }
        else if(TrainTicket* trainticket = dynamic_cast<TrainTicket*>(booking)){
        traintickets++;
        fullprice += price;
        }
    }
    for(Travel* travel : allTravels){
         travels++;
    }
    for(Customer* customer : allCustomers){
        customers++;

    }
    for(Booking* booking : allBookings){
        if(booking->getTravelID() == 17){
            bookingscounter17++;
        }
    }
    for(Travel* travel : allTravels){
        if(travel->getCid() == 1){
            travelcounter1++;
        }
    }
    return + "Es wurden Flugreservierungen " + std::to_string(flightbookings) + "," + std::to_string(hotelbookings) + " Hotelbuchungen, " + std::to_string(rentalcarreservations) + " Mietwagenreservierungen und "
           + std::to_string(traintickets) + " Zugtickets im Gesamtwert von: " + limitnumberofdecimalplaces(fullprice) + " eingelesen. Es wurden " + std::to_string(travels) + " Reisen und " + std::to_string(customers) +
           " Kunden angelegt. Der Kunde mit der ID 1 hat " + std::to_string(travelcounter1) + " Reisen gebucht. Zur Reise mit der ID 17 gehören " + std::to_string(bookingscounter17) + " Buchungen";

}

void TravelAgency::saveJSONFile(const QUrl &fileUrl)
{
    QString filePath = fileUrl.toLocalFile();
    if(".json" != filePath.last(5))
    {
        filePath += ".json";
    }

    QFile newFile(filePath);
    newFile.open(QIODeviceBase::WriteOnly);
    if(!newFile.isOpen())
    {
        throw std::runtime_error{"Could not open or create file: " + newFile.fileName().toStdString()};
    }

    try
    {
        QJsonDocument jsonDocument;
        QJsonArray jsonArrayBookings;

        size_t index = 0;
        for(Booking* booking : allBookings)
        {
            if(!booking) { throw std::runtime_error{"Null booking at index: " + std::to_string(index)}; }
            QJsonObject jsonObjectBooking;

            long travelID = booking->getTravelID();
            Travel* travel = findTravel(travelID);
            if(!travel) { throw std::runtime_error{"Could not find travel with ID: " + std::to_string(travelID)}; }

            jsonObjectBooking["travelId"] = static_cast<int>(travelID);

            long customerID = travel->getCid();
            Customer* customer = findCustomer(customerID);
            if(!customer) { throw std::runtime_error{"Could not find customer with ID: " + std::to_string(customerID)}; }

            jsonObjectBooking["customerId"] = static_cast<int>(customerID);
            jsonObjectBooking["customerLastname"] = QString::fromStdString(customer->getLastName());
            jsonObjectBooking["customerFirstname"] = QString::fromStdString(customer->getFirstName());


            jsonObjectBooking["id"] =QString::fromStdString( booking->get_id());
            jsonObjectBooking["fromDate"] = QString::fromStdString(booking->get_fdate());
            jsonObjectBooking["toDate"] = QString::fromStdString(booking->get_tdate());
            jsonObjectBooking["price"] = booking->get_price();

            if(FlightBooking* flightBooking = dynamic_cast<FlightBooking*>(booking))
            {
                jsonObjectBooking["fromDest"] =QString::fromStdString( flightBooking->getFromDestination());
                jsonObjectBooking["toDest"] =QString::fromStdString( flightBooking->getToDestination());
                jsonObjectBooking["airline"] = QString::fromStdString(flightBooking->getAirline());
                jsonObjectBooking["bookingClass"] = QString::fromStdString(flightBooking->getBookingClass());

                jsonObjectBooking["type"] = "Flight";
            }
            else if(HotelBooking* hotelBooking = dynamic_cast<HotelBooking*>(booking))
            {
                jsonObjectBooking["hotel"] =QString::fromStdString( hotelBooking->getHotel());
                jsonObjectBooking["town"] = QString::fromStdString(hotelBooking->getTown());
                jsonObjectBooking["roomType"] =QString::fromStdString( hotelBooking->getRoomType());

                jsonObjectBooking["type"] = "Hotel";
            }
            else if(RentalCarReservation* rentalCarReservation = dynamic_cast<RentalCarReservation*>(booking))
            {
                jsonObjectBooking["pickupLocation"] = QString::fromStdString(rentalCarReservation->getPickupLocation());
                jsonObjectBooking["returnLocation"] = QString::fromStdString(rentalCarReservation->getReturnLocation());
                jsonObjectBooking["company"] = QString::fromStdString(rentalCarReservation->getCompany());
                jsonObjectBooking["vehicleClass"] = QString::fromStdString(rentalCarReservation->getVehicleClass());

                jsonObjectBooking["type"] = "RentalCar";
            }
            else if(TrainTicket* trainTicket = dynamic_cast<TrainTicket*>(booking))
            {
                jsonObjectBooking["fromStation"] =QString::fromStdString( trainTicket->get_fDestination());
                jsonObjectBooking["toStation"] = QString::fromStdString(trainTicket->get_tDestination());
                jsonObjectBooking["departureTime"] = QString::fromStdString(trainTicket->get_dpTime());
                jsonObjectBooking["arrivalTime"] = QString::fromStdString(trainTicket->getArrivalTime());
                jsonObjectBooking["ticketType"] = QString::fromStdString(trainTicket->getTicketType());

                QJsonArray jsonConnectingStations;
                for(const std::string& connectingStation : trainTicket->getConnectingStations())
                {
                    jsonConnectingStations.push_back(QString::fromStdString(connectingStation));
                }

                jsonObjectBooking["connectingStations"] = jsonConnectingStations;

                jsonObjectBooking["type"] = "Train";
            }

            jsonArrayBookings.push_back(jsonObjectBooking);

            index++;
        }

        jsonDocument.setArray(jsonArrayBookings);
        newFile.write(jsonDocument.toJson());
        newFile.close();
    }
    catch (const std::runtime_error& e)
    {
        newFile.close();
        throw e;
    }
}

Booking* TravelAgency::findBooking(std::string id){
    for(Booking* booking : allBookings){
        if(id == booking->get_id()){
            return booking;
        }
    }
    return nullptr;
}

Travel* TravelAgency::findTravel(long id){
    for(Travel* travel : allTravels){
        if(id == travel->getTid()){
            return travel;
        }
    }
    return nullptr;
}

Customer* TravelAgency::findCustomer(long id){
    for(Customer* customer : allCustomers){
        if(id == customer->getcustomerId()){
            return customer;
        }
    }
    return nullptr;
}

void TravelAgency::deleteAllBookings(){
    for(Booking* booking : allBookings){
        delete booking;
    }
    allBookings.clear();
}

std::vector<Customer *> TravelAgency::getAllCustomers() const
{
    return allCustomers;
}

std::vector<Travel *> TravelAgency::getAllTravels() const
{
    return allTravels;
}



bool TravelAgency::clonedId(const std::string&id ){
        for(Booking* booking : allBookings){
            if(booking != nullptr && id == booking->get_id()){
                return true;
            }
        }
        return false;
    }

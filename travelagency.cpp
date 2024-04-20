#include "travelagency.h"
#include "flightbooking.h"
#include "hotelbooking.h"
#include "trainticket.h"
#include "rentalcarreservation.h"
#include "supportfunc.h"
#include <fstream>
#include <iostream>
#include <exception>
#include <string>


TravelAgency::TravelAgency(){}

TravelAgency::~TravelAgency(){

    for(Booking* booking: bookings){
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
        Booking* booking{nullptr};
        std::string id{bookingEntry.at("id")};
        if(clonedId(id) == true){
            continue;
        }
        double price{bookingEntry.at("price")};
        if(bookingEntry.at("type") == "Flight"){
            booking = new FlightBooking{bookingEntry.at("id"), price, bookingEntry.at("fromDate")
                                               , bookingEntry.at("toDate"), bookingEntry.at("fromDest"), bookingEntry.at("toDest"), bookingEntry.at("airline")};

        }
        else if(bookingEntry.at("type") == "RentalCar"){
            booking = new RentalCarReservation{bookingEntry.at("id"), price, bookingEntry.at("fromDate"), bookingEntry.at("toDate"), bookingEntry.at("pickupLocation")
                                                      , bookingEntry.at("returnLocation"), bookingEntry.at("company")};
        }
        else if(bookingEntry.at("type") == "Hotel"){
            //std::cout << bookingEntry << std::endl;
            booking = new HotelBooking{bookingEntry.at("id"), price , bookingEntry.at("fromDate"), bookingEntry.at("toDate"), bookingEntry.at("hotel")
                                              , bookingEntry.at("town")};
        }
        else if(bookingEntry.at("type") == "Train"){
            //std::cout << bookingEntry << std::endl;
            booking = new TrainTicket{bookingEntry.at("id"),price, bookingEntry.at("fromDate"), bookingEntry.at("toDate"), bookingEntry.at("fromStation")
                                             , bookingEntry.at("toStation"), bookingEntry.at("departureTime"), bookingEntry.at("arrivalTime"), bookingEntry.at("connectingStations")};
            std::cout << booking->showDetails() << std::endl;
             //speichert die elemente im Booking* vector
        }
        bookings.push_back(booking);
    }
    inputFilestream.close();
}


std::string TravelAgency::allBookings(){
    int flightbookings{}, hotelbookings{}, rentalcarreservations{}, traintickets{};
    double fullpricef{}, fullpriceh{}, fullpricer{}, fullpricet{};
    for(Booking* booking : bookings){
        double price{booking->get_price()};
        if(FlightBooking* flightbooking = dynamic_cast<FlightBooking*>(booking)){
        flightbookings++;
        fullpricef += price;
        }
        else if(HotelBooking* hotelbooking = dynamic_cast<HotelBooking*>(booking)){
        hotelbookings++;
        fullpriceh += price;
        }
        else if(RentalCarReservation* carbooking = dynamic_cast<RentalCarReservation*>(booking)){
        rentalcarreservations++;
        fullpricer += price;
        }
        else if(TrainTicket* trainticket = dynamic_cast<TrainTicket*>(booking)){
        traintickets++;
        fullpricet += price;
        }
    }
    return + "Es wurden " + std::to_string(flightbookings) + " Flugbuchung im Wert von " + limitnumberofdecimalplaces(fullpricef) +
           " Euro getätigt, " + std::to_string(hotelbookings) + " Hotelbuchungen im Wert von " + limitnumberofdecimalplaces(fullpriceh) +
           " Euro, " + std::to_string(rentalcarreservations) + " Autoreservierung im Wert von " + limitnumberofdecimalplaces(fullpricer) +
           "Euro und " + std::to_string(traintickets) + " Zugtickets im Wert von " + limitnumberofdecimalplaces(fullpricet) + " Euro gebucht";
}

void TravelAgency::deleteAllBookings(){
    for(Booking* booking : bookings){
        delete booking;
    }
    bookings.clear();
}



bool TravelAgency::clonedId(const std::string&id ){
    for(Booking* booking : bookings){
        if(booking != nullptr && id == booking->get_id()){
            return true;
        }
    }
    return false;
}


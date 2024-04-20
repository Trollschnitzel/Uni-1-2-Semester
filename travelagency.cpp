#include "travelagency.h"
#include "flightbooking.h"
#include "hotelbooking.h"
#include "trainticket.h"
#include "rentalcarreservation.h"
#include "subfunction.h"
#include <fstream>
#include <iostream>
#include <exception>


TravelAgency::TravelAgency(){}

TravelAgency::~TravelAgency(){

    for(Booking* booking: bookings){
        if(booking != nullptr){
            delete booking;
        }
    }
}

void TravelAgency::readfile()try{

    std::ifstream inputFilestream;

    inputFilestream.open("bookings.json", std::ifstream::in);

    if (!inputFilestream.is_open())
        std::cerr << "Datei konnte nicht geoeffnet werden" << std::endl;

    nlohmann::json bookings_json(nlohmann::json::parse(inputFilestream));

    int aflight{},  atrain{}, ahotel{}, acar{};

    double fullpriceflight{}, fullpricetrain{}, fullpricehotel{}, fullpricecar{} ;


    for(const nlohmann::json& bookingEntry: bookings_json)
    {
        std::string id{bookingEntry.at("id")};
        if(bookingEntry.at("type") == "Flight"){
            double price{bookingEntry.at("price")};

            Booking* booking{new FlightBooking{bookingEntry.at("id"), price, bookingEntry.at("fromDate")
                                               , bookingEntry.at("toDate"), bookingEntry.at("fromDest"), bookingEntry.at("toDest"), bookingEntry.at("airline") }};

            std::cout << booking->showDetails() << std::endl;
            if(clonedId(id) == true){
                continue;
            }
            bookings.push_back(booking);
            aflight++;
            fullpriceflight += price;

        }
        else if(bookingEntry.at("type") == "RentalCar"){
            double price{bookingEntry.at("price")};
            Booking* booking{new RentalCarReservation{bookingEntry.at("id"), price, bookingEntry.at("fromDate"), bookingEntry.at("toDate"), bookingEntry.at("pickupLocation")
                                                      , bookingEntry.at("returnLocation"), bookingEntry.at("company")}};
            std::cout << booking->showDetails() << std::endl;
            if(clonedId(id) == true){
                continue;
            }
            bookings.push_back(booking);
            fullpricecar += price;
            acar++;
        }
        else if(bookingEntry.at("type") == "Hotel"){
            double price{bookingEntry.at("price")};
            //std::cout << bookingEntry << std::endl;
            Booking* booking{new HotelBooking{bookingEntry.at("id"), price , bookingEntry.at("fromDate"), bookingEntry.at("toDate"), bookingEntry.at("hotel")
                                                      , bookingEntry.at("town")}};
            std::cout << booking->showDetails() << std::endl;
            if(clonedId(id) == true){
                continue;
            }
            bookings.push_back(booking);
            fullpricehotel += price;
            ahotel++;
        }
        else if(bookingEntry.at("type") == "Train"){
            double price{bookingEntry.at("price")};
            //std::cout << bookingEntry << std::endl;
            Booking* booking{new TrainTicket{bookingEntry.at("id"),price, bookingEntry.at("fromDate"), bookingEntry.at("toDate"), bookingEntry.at("fromStation")
                                              , bookingEntry.at("toStation"), bookingEntry.at("departureTime"), bookingEntry.at("arrivalTime"), bookingEntry.at("connectingStations")}};
            std::cout << booking->showDetails() << std::endl;
            if(clonedId(id) == true){
                continue;
            }
            bookings.push_back(booking); //speichert die elemente im Booking* vector
            fullpricetrain += price;
            atrain++;
        }

    }
    std::cout << aflight << " Flugbuchungen wurden durchgefuehrt im Wert von " << fullpriceflight << " Euro" << std::endl;
    std::cout << acar<< " Mietwagenbuchungen wurden durchgefuehrt im Wert von " << fullpricecar << " Euro" << std::endl;
    std::cout << ahotel << " Hotelbuchungen wurden durchgefuehrt im Wert von " << fullpricehotel << " Euro" << std::endl;
    std::cout << atrain << " Zugbuchungen wurden durchgefuehrt im Wert von " << fullpricetrain << " Euro" << std::endl;

    inputFilestream.close();
}
catch(const std::exception& e){
    std::cout << e.what();
}
catch(...){
    std::cout << "Unbekannter Fehler" << std::endl;
}

void TravelAgency::readBinaryFile()try{

    std::ifstream inputFile;
    char type;
    std::string id{}, pickuploc{}, hotel{}, town{}, endstation{}, arrivaltime{}, departuretime{}, startdate{},startstation{},stationdestination{}, enddate{}, flightdestination{}, flightstart{}, airline{}, rentalcarcompany{}, returnloc{};
    double price;

    int aflight{},  atrain{}, ahotel{}, acar{};

    double fullpriceflight{}, fullpricetrain{}, fullpricehotel{}, fullpricecar{};




    inputFile.open("bookingsBinary.bin", std::ifstream::binary | std::ifstream::in);
    if (!inputFile.is_open()){
        std::cerr << "Datei konnte nicht geoeffnet werden" << std::endl;
             exit(-1);

        }
    while(!inputFile.eof())  {
            inputFile.read(reinterpret_cast<char*>(&type),sizeof (char));

            id.resize(38);
            inputFile.read((char *)&id[0], id.size());


            inputFile.read(reinterpret_cast<char*>(&price),sizeof (double));


            startdate.resize(8);
            inputFile.read((char *)&startdate[0], startdate.size());

            enddate.resize(8);
            inputFile.read((char *)&enddate[0], enddate.size());


            if(type == 'F'){

            flightstart.resize(3);
            inputFile.read((char *)&flightstart[0], flightstart.size());

            flightdestination.resize(3);
            inputFile.read((char *)&flightdestination[0], flightdestination.size());

            airline.resize(15);
            inputFile.read((char *)&airline[0], airline.size());
            removetrailingwhitespace(airline);

            Booking* booking{new FlightBooking{id, price, startdate, enddate, flightstart, flightdestination, airline}};
            std::cout << booking->showDetails() << std::endl;
            if(clonedId(id) == true){
                continue;
            }
            bookings.push_back(booking);
            aflight++;
            fullpriceflight += price;
            }

            else if(type == 'R'){

                pickuploc.resize(15);
                inputFile.read((char *)&pickuploc[0], pickuploc.size());
                removetrailingwhitespace(pickuploc);

                returnloc.resize(15);
                inputFile.read((char *)&returnloc[0], returnloc.size());
                removetrailingwhitespace(returnloc);

                rentalcarcompany.resize(15);
                inputFile.read((char *)&rentalcarcompany[0], rentalcarcompany.size());
                removetrailingwhitespace(rentalcarcompany);

                Booking* booking{new RentalCarReservation{id, price, startdate, enddate,pickuploc, returnloc, rentalcarcompany}};
                std::cout << booking->showDetails() << std::endl;
                if(clonedId(id) == true){
                continue;
                }
                bookings.push_back(booking);
                fullpricecar += price;
                acar++;

            }

            else if(type == 'H'){
                hotel.resize(15);
                inputFile.read((char *)&hotel[0], hotel.size());
                removetrailingwhitespace(hotel);

                town.resize(15);
                inputFile.read((char *)&town[0], town.size());
                removetrailingwhitespace(town);

                Booking* booking{new HotelBooking{id, price, startdate, enddate, hotel, town}};
                std::cout << booking->showDetails() << std::endl;
                if(clonedId(id) == true){
                continue;
                }
                bookings.push_back(booking);
                fullpricehotel += price;
                ahotel++;
            }
            else if(type == 'T'){

                startstation.resize(15);
                inputFile.read((char *)&startstation[0], startstation.size());
                removetrailingwhitespace(startstation);

                endstation.resize(15);
                inputFile.read((char *)&endstation[0], endstation.size());
                removetrailingwhitespace(endstation);

                stationdestination.resize(15);
                inputFile.read((char *)&stationdestination[0], stationdestination.size());
                removetrailingwhitespace(stationdestination);

                arrivaltime.resize(15);
                inputFile.read((char *)&arrivaltime[0], arrivaltime.size());
                removetrailingwhitespace(arrivaltime);

                departuretime.resize(15);
                inputFile.read((char *)&departuretime[0], departuretime.size());
                removetrailingwhitespace(departuretime);

                int connectingstationlength{};
                std::vector<std::string> connectingstations{};

                inputFile.read(reinterpret_cast<char*>(&connectingstationlength),sizeof (int));
                for(int i = 0;i < connectingstationlength;i++){
                    std::string station{};
                    station.resize(15);
                    inputFile.read((char *)&station[0], station.size());
                    removetrailingwhitespace(station);
                    connectingstations.push_back(station);
                }
                Booking* booking{new TrainTicket{id, price, startdate, enddate,
                                                 startstation, endstation, departuretime, arrivaltime, connectingstations}};
                std::cout << booking->showDetails() << std::endl;
                if(clonedId(id) == true){
                    continue;
                }
                bookings.push_back(booking);
                fullpricetrain += price;
                atrain++;

        }

    }
    std::cout << aflight << " Flugbuchungen wurden durchgefuehrt im Wert von " << fullpriceflight << " Euro" << std::endl;
    std::cout << acar<< " Mietwagenbuchungen wurden durchgefuehrt im Wert von " << fullpricecar << " Euro" << std::endl;
    std::cout << ahotel << " Hotelbuchungen wurden durchgefuehrt im Wert von " << fullpricehotel << " Euro" << std::endl;
    std::cout << atrain << " Zugbuchungen wurden durchgefuehrt im Wert von " << fullpricetrain << " Euro" << std::endl;
    inputFile.close();
}
catch(const std::exception& e){
     std::cout << e.what();
}

catch(...){
     std::cout << "Unbekannter Fehler!" << std::endl;
}

bool TravelAgency::clonedId(const std::string&id ){
     for(Booking* booking : bookings){
        if(booking != nullptr && id == booking->get_id()){
                return true;
        }
     }
     return false;
}

// immer wieder mal cout verwenden um input zu checken -- hilft für verständnis und fehler reduktion

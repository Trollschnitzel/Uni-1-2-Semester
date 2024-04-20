#include <iostream>
#include "travelagency.h"



int main()try
{
    TravelAgency travelagency{};

    std::cout << "Moechtest du die Binaerdatei(waehle b) oder die Jsondatei(waehle j) auslesen lassen? Waehle Q/q zum beenden " << std::endl;

    while(true){
        std::string eingabe{};
        std::cin  >> eingabe;
        if(eingabe == "Q" || eingabe == "q"){
            std::cout << "Das Programm wird beendet!" << std::endl;
            break;
        }
        else if(eingabe == "b" || eingabe == "B"){
            std::cout << "Die Binaerdatei wird ausgegeben! " << std::endl;
            travelagency.readBinaryFile();
            std::cout << "Möchtest du ebenfalls den Gesamtumsatz der Buchung oder die Binaerdatei auslesen?(Q = stop, b = Binaerdatei, ja(j), "
                         "nein(n) für Gesamtumsatz " << std::endl;

        }
        else if(eingabe == "j" || eingabe == "J"){
            std::cout << "Die Jsondatei wird ausgegeben! " << std::endl;
            travelagency.readfile();
            std::cout << "Moechtest du ebenfalls den Gesamtumsatz der Buchung oder die Jsondatei auslesen?(Q = stop, j = Jsondatei, ja(j), "
                         "nein(n) für Gesamtumsatz " << std::endl;
        }



    }
}
catch(...){
    std::cout << "Unbekannter Fehler!" << std::endl;
}



//(std::string id, double pr, std::string fd,std::string td, std::string fDes,
//std::string tDes, std::string dT, std::string aT, std::vector<std::string> cS

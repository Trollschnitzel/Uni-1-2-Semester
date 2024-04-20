#include "frontend/travelagencyfrontend.h"
#include <iostream>
#include "backend/travelagency.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    TravelAgency travelAgency{};
    TravelAgencyFrontend w(&travelAgency);
    w.show();

    return a.exec();
}


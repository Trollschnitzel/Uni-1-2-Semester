#include "supportfunc.h"
#include <cmath>
#include <iomanip>

std::string limitnumberofdecimalplaces(double price)
{
    std::stringstream stream{};

    stream << std::fixed << std::setprecision(2) << price;
    // Stream in String konvertieren
    return stream.str();
}

std::string formatDate(std::string &name)
{                  // an Position 6 2 Character
    name = name.substr(6, 2) + "." + name.substr(4, 2)
           + "." + name.substr(0, 4);
    return name;
}

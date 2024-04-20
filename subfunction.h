#ifndef SUBFUNCTION_H
#define SUBFUNCTION_H
#include <string>
void removetrailingwhitespace(std::string &string){

    while(!string.empty()){
        unsigned long long lastindex{string.size()-1};
        char c{string.at(lastindex)};

        if(c == ' '){
            string.erase(lastindex, 1); // 1 dahinter anzahl an zeichen, die man löschen will!!

        }
        else{
            break;
            }
    }
}

std::string maxtowzeros(double price){
    std::stringstream stream{};

    stream << std::fixed << std::setprecision(2) << price;

    return stream.str();
}




#endif // SUBFUNCTION_H



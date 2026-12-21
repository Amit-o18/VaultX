#include "../include/Utils.h"
#include <cctype>

std::string toLower(std::string text){
    for(char& c : text){
        c = std::tolower(static_cast<unsigned char>(c));    }
        return text;
}
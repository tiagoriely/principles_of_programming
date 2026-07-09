#include <iostream>
#include "substring.h"

using namespace std;

int substring_position(const char* string1, const char* string2) {

    int position = 0;

    if (*string1 == *string2)
        return position;
    
    while (*string2 != '\0') {
        
        if (is_prefix(string1, string2))
            return position;
        string2++;
        position++;
    }

    return -1;

}


bool is_prefix(const char* string1, const char* string2) {
    
    if (*string1 == '\0')
        return true;
    
    if (*string2 == '\0')
        return false;

    if  (*string1 == *string2) {
        return is_prefix(string1 + 1, string2 + 1);
    }
    
    return false;
}



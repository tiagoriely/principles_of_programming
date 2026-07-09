#include <iostream>
#include "substring.h"

using namespace std;

int substring_position(const char* string1, const char* string2) {
    
    /*int position = 0;
    while (*string2 != '\0') {

        if (!is_prefix(string1,string2)) 
            return position;
        
        position++;
        string2++;
    }
    cout << " ";
    return position;*/
   


    int position = 0;
    while (*string2 != '\0') {

        if (is_prefix(string1,string2))
            cout << " ";
            cout << *string2 << " ";
            return position;
        position++;
        string2++;
    }
    cout << " ";
    return -1;
}

bool is_prefix (const char* string1, const char* string2) {

    if (*string1 == '\0')
        return true;
    
    /*correction: If string2 is empty yu cannot have a prefix
     *if (*string2 == '\0')
     *  return false;
     */
    

    /*correction: If string2 is empty yu cannot have a prefix
     *if (*string2 == '\0')
     *  return false;
     */
    
    while (*string2 != '\0') {
        
        if (*string2 == *string1) {
            cout << *string2;
            is_prefix(string1 + 1, string2 + 1);
            return true;
        }
        string2++;
    }
    return false;
}

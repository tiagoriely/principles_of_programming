#include <iostream>
#include "substring.h"

using namespace std;

int substring_position(char* string_sub, char* string) {

    
    while (*string_sub != '\0') {
            cout << *string_sub;
            string_sub++;
    }

    cout << "     ";

    while (*string != '\0') {
        cout << *string;
        string++;
    }

    cout << endl;

    return 1;


}

bool is_prefix (char character, char next_character) {

    return false;
}

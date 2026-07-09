#include <iostream>
#include <fstream>
#include <cctype>

using namespace std;

#include "multitap.h"

/* Function: produces the multitap encoding of a single input multitap (ignoring case) 
 * and which also 
 *
 * Param:
 *          ch:       the multitap to be encoded.
 *          multitap: is an output parameter that should contain the multitap-encoded 
 *                    string corresponding to the multitap
 * 
 * Return: returns the number of keystrokes required to encode the input multitap
 * 
 *          char multitap[20];
            int size;
            size = encode_multitap(’5’, multitap);
 * 
 *      multitap: *5
 *      size: 2
 */

int encode_character(const char ch, char* multitap) {

    // need to add a case for wrong punction input
    
    // ensuring multitap is empty
    multitap[0] = '\0';

    // setting point to use strncat
    const char *ch_ptr;
    ch_ptr = &ch;

    if (isdigit(ch)) {
        strcpy(multitap, "*");
        strncat(multitap, &ch, 1);
        //multitap[strlen(multitap) + 1] = '\0';
    }

    else if (isupper(ch)) {
        strcpy(multitap, "#");
        char lowerCH = (char)(tolower(ch));
        convertToMultitap(lowerCH, multitap);
    }
    else {
        convertToMultitap(ch, multitap);
    }

    int count = 0;
    while (multitap[count] != '\0') {

        count++;
    }

    return count;
}

/* Internal helper function: used to convert certain characters into multitap */
void convertToMultitap(const char ch, char* multitap) {
    
    switch (ch) {
        
        //lower case alphabet
        case 'a':
            strcat(multitap, "2");
            break;
        case 'b':
            strcat(multitap, "22");
            break;
        case 'c':
            strcat(multitap, "222");
            break;
        case 'd':
            strcat(multitap, "3");
            break;
        case 'e':
            strcat(multitap, "33");
            break;
        case 'f':
            strcat(multitap, "333");
            break;
        case 'g':
            strcat(multitap, "4");
            break;
        case 'h':
            strcat(multitap, "44");
            break;
        case 'i':
            strcat(multitap, "444");
            break;
        case 'j':
            strcat(multitap, "5");
            break;
        case 'k':
            strcat(multitap, "55");
            break;
        case 'l':
            strcat(multitap, "555");
            break;
        case 'm':
            strcat(multitap, "6");
            break;
        case 'n':
            strcat(multitap, "66");
            break;
        case 'o':
            strcat(multitap, "666");
            break;
        case 'p':
            strcat(multitap, "7");
            break;
        case 'q':
            strcat(multitap, "77");
            break;
        case 'r':
            strcat(multitap, "777");
            break;
        case 's':
            strcat(multitap, "7777");
            break;
        case 't':
            strcat(multitap, "8");
            break;
        case 'u':
            strcat(multitap, "88");
            break;
        case 'v':
            strcat(multitap, "888");
            break;
        case 'w':
            strcat(multitap, "9");
            break;
        case 'x':
            strcat(multitap, "99");
            break;
        case 'y':
            strcat(multitap, "999");
            break;
        case 'z':
            strcat(multitap, "9999");
            break;

       //special cases
        case '.':
            strcpy(multitap, "1");
            break;
        case ',':
            strcpy(multitap, "11");
            break;
        case '!':
            strcpy(multitap, "111");
            break;
        case '?':
            strcpy(multitap, "1111");
            break;
        case ' ':
            strcpy(multitap, "0");
            break;
        default:
            break;
    }
}

/* Function: produces the multitap encoding of a plaintext input string
 * 
 * Param: 
 *          plaintext: is an input string containing the string to be encoded.
 *          multitap:  is an output parameter which should contain the corresponding 
 *                     multitap-encoded string
 */
void encode (const char* plaintext, char* multitap) {

    //if plaintext empty
    if (plaintext[0] == '\0') {
        cout << "Sorry not text inputted." << endl;
        return;
    }

    //ensuring multitap is empty
    multitap[0] = '\0';

    char singleMultitap[4];
    
    
    int i = 0; 
    while (plaintext[i] != '\0') {
       encode_character(plaintext[i], singleMultitap);

       
       // add a pause if the next letter require same multitap key
       if (singleMultitap[0] == multitap[strlen(multitap) - 1]){
         strcat(multitap, "|");
       }
       if (islower(plaintext[i]) && isupper(plaintext[i-1])){
         strcat(multitap, "#");
       }
       strcat(multitap, singleMultitap);
       i++;
    }
}

/* Function: takes a multitapencoded input stream and writes a decoded plaintext version to an output stream
 * 
 * Param: 
 *          input: is the input stream (e.g. cin or a file input stream
 *          output: the second parameter is the output stream (e.g. cout or a file output stream).
 *
 */

void decode(istream &input, ostream &output) {

    char buffer[500];

    // while (true) {
        
        while (!input.eof()) {
        // for (int i = 0; i < 500; i++) {
        //     buffer[i] = '\0';
        // }

            input.getline(buffer, 500);
            
            // int i = 0;
            // while (buffer[i] != '\0') { 
            // if (buffer[i] == '#')
            //     buffer[i] = '{';

            // i++;
            // }
        }
        
        
        output << buffer;

    // }
    
    
}

























// void decode(istream &input, ostream &output) {
//     char ch;
//     char current_sequence[5];  // Max sequence length is 4
//     int seq_length = 0;
//     bool uppercase_next = false;
    
//     while (input.get(ch)) {
//         if (ch == '\n' || ch == ' ' || ch == '\r') continue;  // Skip whitespace
        
//         if (ch == '#') {
//             uppercase_next = true;
//             continue;
//         }
        
//         if (ch == '|') {
//             // Handle pause - just skip it
//             continue;
//         }
        
//         if (ch == '*') {
//             // Handle digit - next character is the actual digit
//             if (input.get(ch)) {
//                 output << ch;
//             }
//             continue;
//         }
        
//         // Start or continue building a sequence
//         if (isdigit(ch)) {
//             current_sequence[seq_length++] = ch;
//             current_sequence[seq_length] = '\0';
//         }
        
//         // Check if we need to decode the current sequence
//         bool should_decode = false;
//         char next_ch;
//         if (input.peek() != EOF) {
//             next_ch = input.peek();
//             // Decode if next char is different digit or special character
//             if (!isdigit(next_ch) || (isdigit(next_ch) && next_ch != ch)) {
//                 should_decode = true;
//             }
//         } else {
//             should_decode = true;  // End of input
//         }
        
//         if (should_decode && seq_length > 0) {
//             char decoded = decode_sequence(current_sequence, seq_length);
//             if (decoded != '\0') {
//                 if (uppercase_next) {
//                     decoded = toupper(decoded);
//                     uppercase_next = false;
//                 }
//                 output << decoded;
//             }
//             seq_length = 0;
//             current_sequence[0] = '\0';
//         }
//     }
// }

// // Helper function to decode a sequence of digits to a character
// char decode_sequence(const char* seq, int length) {
//     if (strcmp(seq, "1") == 0) return '.';
//     if (strcmp(seq, "11") == 0) return ',';
//     if (strcmp(seq, "111") == 0) return '!';
//     if (strcmp(seq, "1111") == 0) return '?';
//     if (strcmp(seq, "0") == 0) return ' ';
    
//     // Handle letters
//     if (seq[0] == '2') {
//         if (length == 1) return 'a';
//         if (length == 2) return 'b';
//         if (length == 3) return 'c';
//     }
//     if (seq[0] == '3') {
//         if (length == 1) return 'd';
//         if (length == 2) return 'e';
//         if (length == 3) return 'f';
//     }
//     if (seq[0] == '4') {
//         if (length == 1) return 'g';
//         if (length == 2) return 'h';
//         if (length == 3) return 'i';
//     }
//     if (seq[0] == '5') {
//         if (length == 1) return 'j';
//         if (length == 2) return 'k';
//         if (length == 3) return 'l';
//     }
//     if (seq[0] == '6') {
//         if (length == 1) return 'm';
//         if (length == 2) return 'n';
//         if (length == 3) return 'o';
//     }
//     if (seq[0] == '7') {
//         if (length == 1) return 'p';
//         if (length == 2) return 'q';
//         if (length == 3) return 'r';
//         if (length == 4) return 's';
//     }
//     if (seq[0] == '8') {
//         if (length == 1) return 't';
//         if (length == 2) return 'u';
//         if (length == 3) return 'v';
//     }
//     if (seq[0] == '9') {
//         if (length == 1) return 'w';
//         if (length == 2) return 'x';
//         if (length == 3) return 'y';
//         if (length == 4) return 'z';
//     }
//     return '\0';  // Invalid sequence
// }

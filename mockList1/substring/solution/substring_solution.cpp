#include "substring.h"

// substring_position returns the position of the first occurrence of str1 in str2
int substring_position(const char* str1, const char* str2) {
    // Handle the edge case where str1 is an empty string
    if (*str1 == '\0') {
        return 0; // An empty string is always a prefix at position 0
    }

    const char* p2 = str2;
    int position = 0;

    while (*p2 != '\0') { // Iterate through str2
        if (is_prefix(str1, p2)) { // Check if str1 is a prefix starting from current position in str2
            return position;
        }
        p2++; // Move to the next character in str2
        position++;
    }

    return -1; // No match found
}


// is_prefix checks if str1 is a prefix of str2
bool is_prefix(const char* str1, const char* str2) {
    if (*str1 == '\0') { // If str1 is empty, it is a prefix of any string
        return true;
    }
    if (*str2 == '\0') { // If str2 ends but str1 still has characters, it's not a prefix
        return false;
    }
    if (*str1 != *str2) { // If characters differ, it's not a prefix
        return false;
    }
    return is_prefix(str1 + 1, str2 + 1); // Check the next characters
}

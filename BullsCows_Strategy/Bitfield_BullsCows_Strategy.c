#include "Bitfield_BullsCows_Strategy.h"

int bitfield_count_bulls(const int guess[], const int secret[], const int size) {   
    unsigned int bulls = 0;

    for(int i = 0; i < size; i++) {
        if(guess[i] == secret[i]) { bulls++; }
    }

    return (int)bulls;
}

int bitfield_count_cows(const int guess[], const int secret[], const int size) {
    bool isDigit_verified[size];
    
    unsigned int cows = 0;

    for(int i = 0; i < size; i++) { isDigit_verified[i] = false; }

    for(int i = 0; i < size; i++) {
        if(guess[i] == secret[i]) { 
            isDigit_verified[i] = true;
            continue; 
        }
    
        for(int j = 0; j < size; j++) {
            if(guess[i] == secret[j] && !isDigit_verified[j]) { 
                isDigit_verified[j] = true; 
                cows++; 
                break;
            }
        }
    }

    return (int)cows;
}
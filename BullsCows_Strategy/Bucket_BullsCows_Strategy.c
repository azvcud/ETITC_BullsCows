#include "Bucket_BullsCows_Strategy.h"

int bucket_count_bulls(const int guess[], const int secret[], const int size) {   
    unsigned int bulls = 0;

    for(int i = 0; i < size; i++) {
        if(guess[i] == secret[i]) { bulls++; }
    }

    return (int)bulls;
}

int bucket_count_cows(const int guess[], const int secret[], const int size) {
    int bucket[ALPHABET_SIZE] = {0};
    int cows = 0;
    int sum_bucket = 0;
    unsigned int bulls = 0;

    for(int i = 0; i < size; i++) {
        if(guess[i] == secret[i]) { bulls++; }
        else {
            bucket[secret[i]]++;
            bucket[guess[i]]--;
        }
    }

    for(int i = 0; i < ALPHABET_SIZE; i++) {
        if(bucket[i] > 0) { sum_bucket += bucket[i]; }
    }

    cows = size - (int)bulls - sum_bucket;

    return cows;
}
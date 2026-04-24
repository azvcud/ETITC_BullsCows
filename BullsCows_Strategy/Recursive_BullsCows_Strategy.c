#include "Recursive_BullsCows_Strategy.h"

int recursive_count_bulls(const int guess[], const int secret[], const int size) {
    if(size == 0) { return 0; }

    return ((guess[0] == secret[0]) ? 1 : 0) + recursive_count_bulls(guess + 1, secret + 1, size - 1);
}

/*
The recursion is an equivalent of the equation: cows = size - bulls - sum_bucket
*/
int recursive_count_cows(const int guess[], const int secret[], const int size, int bucket[]) {
    if(size == 0) {
        int sum_bucket = 0;
        
        for(int i = 0; i < ALPHABET_SIZE; i++) {
            if(bucket[i] > 0) { sum_bucket += bucket[i]; }
        }

        return -sum_bucket;
    }

    if(guess[size - 1] == secret[size - 1]) {
        return recursive_count_cows(guess, secret, size - 1, bucket); //1 size - 1 bull = 0
    } else {
        bucket[secret[size - 1]]++;
        bucket[guess[size - 1]]--;
        return 1 + recursive_count_cows(guess, secret, size - 1, bucket); //Count 1 size
    }
}

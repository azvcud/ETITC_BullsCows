#ifndef RECURSIVE_BULLSCOWS_STRATEGY_H
#define RECURSIVE_BULLSCOWS_STRATEGY_H

#define ALPHABET_SIZE 10

int recursive_count_bulls(const int guess[], const int secret[], const int size);
int recursive_count_cows(const int guess[], const int secret[], const int size, int bucket[]);

#endif
#ifndef BITFIELD_BULLSCOWS_STRATEGY_H
#define BITFIELD_BULLSCOWS_STRATEGY_H

#include <stdbool.h>

int bitfield_count_bulls(const int guess[], const int secret[], const int size);
int bitfield_count_cows(const int guess[], const int secret[], const int size);

#endif
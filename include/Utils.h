#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <limits>
#include <thread>
#include <chrono>

using namespace std;

// Input validation
template <typename T>
T getValidInput(string prompt, T minVal, T maxVal);

// Sleep utility
void sleep_ms(int ms);



#endif
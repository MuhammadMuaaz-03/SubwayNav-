
#ifndef STATIONS_H
#define STATIONS_H

#include <iostream>
#include <string>
using namespace std;

#define MAX_STATIONS 30

struct Edge
{
    int destination;
    double distance;
    double travelTime;
    int mode;  // 1 = Metro, 2 = Walking
    Edge* next;
};

struct Station
{
    int id;
    string name;
    bool isOpen;
    string closureReason;
    Edge* head;
};

#endif

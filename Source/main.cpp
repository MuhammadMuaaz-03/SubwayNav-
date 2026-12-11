
#include <iostream>
#include "../Include/stations.h"

using namespace std;

int main()
{
    Station testStation;

    testStation.id = 1;
    testStation.name = "Central";
    testStation.isOpen = true;
    testStation.head = nullptr;

    cout << "================================\n";
    cout << "       SUBWAYNAV SYSTEM\n";
    cout << "================================\n";

    cout << "Station ID: " << testStation.id << endl;
    cout << "Station Name: " << testStation.name << endl;
    cout << "Station Status: ";

    if (testStation.isOpen)
        cout << "Open";
    else
        cout << "Closed";

    cout << endl;

    return 0;
}

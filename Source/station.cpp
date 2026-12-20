
#include <iostream>
#include "../Include/graph.h"

using namespace std;

// Find station using ID
int Graph::findStationIndex(int id)
{
    for (int i = 0; i < stationCount; i++)
    {
        if (stations[i].id == id)
            return i;
    }

    return -1;
}

// Add new station
void Graph::addStation(int id, string name)
{
    if (stationCount >= MAX_STATIONS)
    {
        cout << "Maximum station limit reached!\n";
        return;
    }

    if (findStationIndex(id) != -1)
    {
        cout << "Duplicate station ID!\n";
        return;
    }

    stations[stationCount].id = id;
    stations[stationCount].name = name;
    stations[stationCount].isOpen = true;
    stations[stationCount].closureReason = "";
    stations[stationCount].head = nullptr;

    stationCount++;
}

// Display all stations
void Graph::displayStations()
{
    cout << "\n========== STATIONS ==========\n";

    for (int i = 0; i < stationCount; i++)
    {
        cout << stations[i].id << ". "
             << stations[i].name << endl;
    }
}

// Get total station count
int Graph::getStationCount()
{
    return stationCount;
}

// Close station
void Graph::closeStation(int id, string reason)
{
    int index = findStationIndex(id);

    if (index == -1)
    {
        cout << "Station not found!\n";
        return;
    }

    if (!stations[index].isOpen)
    {
        cout << "Station is already closed!\n";
        return;
    }

    if (reason.empty())
    {
        cout << "Closure reason cannot be empty!\n";
        return;
    }

    stations[index].isOpen = false;
    stations[index].closureReason = reason;

    cout << stations[index].name
         << " has been closed successfully!\n";
}

// Reopen station
void Graph::openStation(int id)
{
    int index = findStationIndex(id);

    if (index == -1)
    {
        cout << "Station not found!\n";
        return;
    }

    if (stations[index].isOpen)
    {
        cout << "Station is already open!\n";
        return;
    }

    stations[index].isOpen = true;
    stations[index].closureReason = "";

    cout << stations[index].name
         << " has been reopened successfully!\n";
}

// Display station status
void Graph::displayStationStatus()
{
    cout << "\n========== STATION STATUS ==========\n";

    for (int i = 0; i < stationCount; i++)
    {
        cout << "\nID: " << stations[i].id;
        cout << "\nName: " << stations[i].name;

        if (stations[i].isOpen)
        {
            cout << "\nStatus: OPEN\n";
        }
        else
        {
            cout << "\nStatus: CLOSED";
            cout << "\nReason: "
                 << stations[i].closureReason << endl;
        }
    }
}

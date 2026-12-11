#include <iostream>
#include "../Include/graph.h"

using namespace std;

Graph::Graph()
{
    stationCount = 0;
}

// Find station using its ID
int Graph::findStationIndex(int id)
{
    for (int i = 0; i < stationCount; i++)
    {
        if (stations[i].id == id)
            return i;
    }

    return -1;
}

// Add a station
void Graph::addStation(int id, string name)
{
    if (stationCount >= MAX_STATIONS)
    {
        cout << "Station limit reached!\n";
        return;
    }

    if (findStationIndex(id) != -1)
    {
        cout << "Station ID already exists!\n";
        return;
    }

    stations[stationCount].id = id;
    stations[stationCount].name = name;
    stations[stationCount].isOpen = true;
    stations[stationCount].head = nullptr;

    stationCount++;
}

// Add one directed edge
void Graph::addEdge(int source, int destination,
                    double distance, double time, int mode)
{
    Edge* newEdge = new Edge;

    newEdge->destination = destination;
    newEdge->distance = distance;
    newEdge->travelTime = time;
    newEdge->mode = mode;

    newEdge->next = stations[source].head;
    stations[source].head = newEdge;
}

// Connect two stations
void Graph::addConnection(int from, int to,
                          double distance, double time, int mode)
{
    int source = findStationIndex(from);
    int destination = findStationIndex(to);

    if (source == -1 || destination == -1)
    {
        cout << "Station not found!\n";
        return;
    }

    if (from == to || distance <= 0 || time <= 0 ||
        (mode != 1 && mode != 2))
    {
        cout << "Invalid connection details!\n";
        return;
    }

    // Metro and walking connections are bidirectional
    addEdge(source, to, distance, time, mode);
    addEdge(destination, from, distance, time, mode);

    cout << "Connection added successfully!\n";
}

// Display all stations
void Graph::displayStations()
{
    cout << "\n===== METRO STATIONS =====\n";

    for (int i = 0; i < stationCount; i++)
    {
        cout << stations[i].id << " - "
             << stations[i].name << endl;
    }
}

// Display all connections
void Graph::displayConnections()
{
    cout << "\n===== METRO NETWORK =====\n";

    for (int i = 0; i < stationCount; i++)
    {
        cout << "\n" << stations[i].name << ":\n";

        Edge* temp = stations[i].head;

        while (temp != nullptr)
        {
            int index = findStationIndex(temp->destination);

            cout << " -> " << stations[index].name
                 << " | Distance: " << temp->distance << " km"
                 << " | Time: " << temp->travelTime << " min"
                 << " | Mode: ";

            if (temp->mode == 1)
                cout << "Metro";
            else
                cout << "Walking";

            cout << endl;

            temp = temp->next;
        }
    }
}

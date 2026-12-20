
#include <iostream>
#include <fstream>
#include <string>
#include "../Include/networkData.h"

using namespace std;

// Load stations from file
bool NetworkData::loadStations(Graph &metro, StationTree &tree)
{
    ifstream file("Data/stations.txt");

    if (!file.is_open())
    {
        cout << "Unable to open stations.txt!\n";
        return false;
    }

    int id;
    string name;

    while (file >> id)
    {
        getline(file, name);

        if (name.empty())
            continue;

        // Remove leading space
        if (name[0] == ' ')
            name.erase(0, 1);

        metro.addStation(id, name);
        tree.insertStation(id, name);
    }

    file.close();

    cout << "Stations loaded successfully!\n";

    return true;
}

// Load connections from file
bool NetworkData::loadConnections(Graph &metro)
{
    ifstream file("Data/connections.txt");

    if (!file.is_open())
    {
        cout << "Unable to open connections.txt!\n";
        return false;
    }

    int from, to, mode;
    double distance, time;

    while (file >> from >> to >> distance >> time >> mode)
    {
        metro.addConnection(
            from,
            to,
            distance,
            time,
            mode
        );
    }

    file.close();

    cout << "Connections loaded successfully!\n";

    return true;
}

// Load complete network
bool NetworkData::loadNetwork(Graph &metro, StationTree &tree)
{
    if (!loadStations(metro, tree))
        return false;

    if (!loadConnections(metro))
        return false;

    cout << "\nSubwayNav Network Loaded Successfully!\n";

    return true;
}


#ifndef GRAPH_H
#define GRAPH_H

#include "stations.h"

class Graph
{
private:
    Station stations[MAX_STATIONS];
    int stationCount;

    int findStationIndex(int id);

    void addEdge(int source, int destination,
                 double distance, double time, int mode);

public:
    Graph();
    ~Graph();

    void addStation(int id, string name);

    void addConnection(int from, int to,
                       double distance, double time, int mode);
    void shortestPath(int startID, int endID, bool includeWalking);
    void displayStations();
    void displayConnections();

    int getStationCount();

    void closeStation(int id, string reason);
    void openStation(int id);
    void displayStationStatus();

    bool isValidStationID(int id);
    int getValidStationID(string message);
};

#endif

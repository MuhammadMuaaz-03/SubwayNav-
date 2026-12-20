
#ifndef NETWORKDATA_H
#define NETWORKDATA_H

#include "graph.h"
#include "tree.h"

class NetworkData
{
public:
    bool loadStations(Graph &metro, StationTree &tree);

    bool loadConnections(Graph &metro);

    bool loadNetwork(Graph &metro, StationTree &tree);
};

#endif

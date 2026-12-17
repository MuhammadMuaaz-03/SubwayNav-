#include <iomanip>
#include "../Include/graph.h"

Graph::Graph()
{
    stationCount = 0;
}

Graph::~Graph()
{
    for (int i = 0; i < stationCount; i++)
    {
        Edge* current = stations[i].head;

        while (current != nullptr)
        {
            Edge* temp = current;
            current = current->next;
            delete temp;
        }
    }
}

int Graph::findStationIndex(int id)
{
    for (int i = 0; i < stationCount; i++)
    {
        if (stations[i].id == id)
            return i;
    }

    return -1;
}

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

void Graph::addConnection(int from, int to,
                          double distance, double time, int mode)
{
    int source = findStationIndex(from);
    int destination = findStationIndex(to);

    if (source == -1 || destination == -1 ||
        from == to || distance <= 0 || time <= 0 ||
        (mode != 1 && mode != 2))
    {
        cout << "Invalid connection!\n";
        return;
    }

    addEdge(source, to, distance, time, mode);
    addEdge(destination, from, distance, time, mode);

    cout << "Connection added: "
         << stations[source].name << " <-> "
         << stations[destination].name << endl;
}

void Graph::shortestPath(int startID, int endID, bool includeWalking)
{
    const double INF = 1e9;

    double distance[MAX_STATIONS];
    bool visited[MAX_STATIONS];
    int parent[MAX_STATIONS];

    int start = findStationIndex(startID);
    int destination = findStationIndex(endID);

    if (start == -1 || destination == -1)
    {
        cout << "Invalid station ID!\n";
        return;
    }

    if (!stations[start].isOpen || !stations[destination].isOpen)
    {
        cout << "Starting or destination station is closed!\n";
        return;
    }

    for (int i = 0; i < stationCount; i++)
    {
        distance[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }

    distance[start] = 0;

    // Dijkstra's algorithm
    for (int count = 0; count < stationCount; count++)
    {
        int current = -1;
        double minimum = INF;

        for (int i = 0; i < stationCount; i++)
        {
            if (!visited[i] && distance[i] < minimum)
            {
                minimum = distance[i];
                current = i;
            }
        }

        if (current == -1)
            break;

        visited[current] = true;

        if (current == destination)
            break;

        Edge* temp = stations[current].head;

        while (temp != nullptr)
        {
            int next = findStationIndex(temp->destination);

            if (next != -1 &&
                !visited[next] &&
                stations[next].isOpen &&
                (includeWalking || temp->mode == 1))
            {
                double newDistance = distance[current] + temp->distance;

                if (newDistance < distance[next])
                {
                    distance[next] = newDistance;
                    parent[next] = current;
                }
            }

            temp = temp->next;
        }
    }

    if (distance[destination] == INF)
    {
        cout << "\nNo route available between these stations.\n";
        return;
    }

    // Reconstruct the route using the parent array
    int path[MAX_STATIONS];
    int pathCount = 0;
    int current = destination;

    while (current != -1)
    {
        path[pathCount++] = current;
        current = parent[current];
    }

    // Reverse the route
    for (int i = 0; i < pathCount / 2; i++)
    {
        int temp = path[i];
        path[i] = path[pathCount - 1 - i];
        path[pathCount - 1 - i] = temp;
    }

    double totalDistance = 0;
    double totalTime = 0;

    cout << fixed << setprecision(2);
    cout << "\n========== SHORTEST ROUTE ==========\n";

    for (int i = 0; i < pathCount; i++)
    {
        cout << stations[path[i]].name;

        if (i < pathCount - 1)
        {
            cout << " -> ";

            Edge* temp = stations[path[i]].head;

            while (temp != nullptr)
            {
                if (temp->destination == stations[path[i + 1]].id)
                {
                    totalDistance += temp->distance;
                    totalTime += temp->travelTime;
                    break;
                }

                temp = temp->next;
            }
        }
    }

    cout << "\n\nTotal Distance: " << totalDistance << " km";
    cout << "\nEstimated Travel Time: " << totalTime << " minutes";
    cout << "\n====================================\n";
}

void Graph::displayStations()
{
    cout << "\n========== STATIONS ==========\n";

    for (int i = 0; i < stationCount; i++)
    {
        cout << stations[i].id << ". "
             << stations[i].name << endl;
    }
}


void Graph::displayConnections()
{
    cout << "\n========== METRO NETWORK ==========\n";

    for (int i = 0; i < stationCount; i++)
    {
        cout << "\n" << stations[i].name << ":\n";

        Edge* temp = stations[i].head;

        while (temp != nullptr)
        {
            int index = findStationIndex(temp->destination);

            cout << "  -> " << stations[index].name
                 << " | " << temp->distance << " km"
                 << " | " << temp->travelTime << " min"
                 << " | ";

            cout << (temp->mode == 1 ? "Metro" : "Walking");

            cout << endl;

            temp = temp->next;
        }
    }
}

int Graph::getStationCount()
{
    return stationCount;
}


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


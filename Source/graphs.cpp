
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

